#include "infrastructure/opendeezer/Client.h"

#include <fstream>
#include <system_error>

namespace dj::opendeezer
{
namespace
{
namespace fs = std::filesystem;

// Writes one download. Refuses previews and formats the decks cannot read before any byte
// reaches the disk.
class Receiver
{
  public:
    Receiver(const fs::path &target, Progress *report) : path(target), progress(report) {}

    auto accept(const Head &head, std::span<const char> chunk) -> bool
    {
        if (!started && !begin(head))
            return false;
        if (chunk.empty())
            return true;
        received += static_cast<std::int64_t>(chunk.size());
        if (received > Client::kMaxTrackBytes)
            return fail(Failure::tooLarge);
        file.write(chunk.data(), static_cast<std::streamsize>(chunk.size()));
        if (!file)
            return fail(Failure::storage);
        if (progress)
            progress->received = received;
        return true;
    }

    // Closes the file and reports why the transfer cannot be used, if so.
    auto finish(const Exchange &exchange, bool stopped) -> Failure
    {
        if (file.is_open())
        {
            file.close();
            if (!file && failure == Failure::none)
                failure = Failure::storage;
        }
        if (failure != Failure::none)
            return failure;
        if (stopped)
            return Failure::cancelled;
        if (!started || !exchange.complete || received == 0 ||
            (expected >= 0 && received != expected))
            return Failure::interrupted;
        return Failure::none;
    }

    Format format{Format::unknown};

  private:
    auto begin(const Head &head) -> bool
    {
        started = true;
        format = parseFormat(head.format);
        expected = head.length;
        if (head.preview)
            return fail(Failure::previewOnly);
        if (format != Format::mp3_128 && format != Format::mp3_320)
            return fail(Failure::unsupportedFormat);
        if (expected > Client::kMaxTrackBytes)
            return fail(Failure::tooLarge);
        file.open(path, std::ios::binary | std::ios::trunc);
        if (!file)
            return fail(Failure::storage);
        if (progress)
            progress->total = expected;
        return true;
    }

    auto fail(Failure reason) -> bool
    {
        failure = reason;
        return false;
    }

    fs::path path;
    Progress *progress;
    std::ofstream file;
    std::int64_t received{}, expected{-1};
    Failure failure{Failure::none};
    bool started{};
};

void discard(const fs::path &file)
{
    std::error_code error;
    fs::remove(file, error);
}
} // namespace

Client::Client(Connection connection, Transport &transport)
    : link(std::move(connection)), http(transport)
{
}

auto Client::ready() const -> Failure
{
    if (normalizeBaseUrl(link.baseUrl) != link.baseUrl)
        return Failure::invalidAddress;
    return validToken(link.token) ? Failure::none : Failure::tokenMissing;
}

auto Client::fetch(const std::string &path, std::stop_token stop, std::string &body) const
    -> Failure
{
    if (const auto issue = ready(); issue != Failure::none)
        return issue;
    auto exchange = http.get(link.baseUrl + path, link.token, stop);
    if (stop.stop_requested())
        return Failure::cancelled;
    const auto failure = classify(exchange.head.status, exchange.body);
    if (failure == Failure::none && !exchange.complete)
        return Failure::interrupted;
    body = std::move(exchange.body);
    return failure;
}

template <typename Value, typename Parse>
auto Client::read(const std::optional<std::string> &path, std::stop_token stop, Parse parse) const
    -> Result<Value>
{
    if (!path)
        return {Failure::unexpected, {}};
    std::string body;
    // A listing route that does not exist means an OpenDeezer build without this API.
    if (const auto failure = fetch(*path, stop, body); failure != Failure::none)
        return {failure == Failure::trackUnavailable ? Failure::unexpected : failure, {}};
    auto value = parse(body);
    if (!value)
        return {Failure::unexpected, {}};
    return {Failure::none, std::move(*value)};
}

auto Client::probe(std::stop_token stop) const -> Result<Profile>
{
    Result<Profile> result;
    std::string body;
    result.failure = fetch(sessionPath(), stop, body);
    if (!result.ok())
        return result;
    if (!parseSession(body, result.value))
        result.failure = Failure::unexpected;
    else if (!result.value.canBrowse || !result.value.canStream)
        result.failure = Failure::scopeMissing;
    if (!result.ok())
        return result;
    result.failure = fetch(accountPath(), stop, body);
    if (!result.ok())
        return result;
    if (!parseAccount(body, result.value))
        result.failure = Failure::unexpected;
    else if (!result.value.loggedIn && !result.value.loggingIn)
        result.failure = Failure::notLoggedIn;
    return result;
}

auto Client::search(std::string_view query, std::stop_token stop) const -> Result<SearchPage>
{
    return read<SearchPage>(searchPath(query), stop, parseSearch);
}

auto Client::playlists(std::stop_token stop) const -> Result<std::vector<Playlist>>
{
    return read<std::vector<Playlist>>(playlistsPath(), stop, parsePlaylists);
}

auto Client::playlistTracks(std::string_view id, std::stop_token stop) const
    -> Result<std::vector<Track>>
{
    return read<std::vector<Track>>(playlistPath(id), stop, parseTracks);
}

auto Client::likedTracks(std::stop_token stop) const -> Result<std::vector<Track>>
{
    return read<std::vector<Track>>(likedTracksPath(), stop, parseTracks);
}

auto Client::download(const Track &track, const TrackCache &cache, unsigned slot,
                      std::stop_token stop, Progress *progress) const
    -> Result<std::filesystem::path>
{
    const auto path = streamPath(track.id);
    if (!path)
        return {Failure::trackUnavailable, {}};
    if (const auto issue = ready(); issue != Failure::none)
        return {issue, {}};
    if (auto cached = cache.find(track))
        return {Failure::none, std::move(*cached)};
    const auto partial = cache.partial(track, slot);
    if (partial.empty())
        return {Failure::storage, {}};
    Receiver receiver{partial, progress};
    const auto exchange = http.get(link.baseUrl + *path, link.token, stop,
                                   [&receiver](const Head &head, std::span<const char> chunk)
                                   { return receiver.accept(head, chunk); });
    auto failure = classify(exchange.head.status, exchange.body);
    const auto transfer = receiver.finish(exchange, stop.stop_requested());
    if (failure == Failure::none)
        failure = transfer;
    else if (stop.stop_requested())
        failure = Failure::cancelled;
    if (failure != Failure::none)
    {
        discard(partial);
        return {failure, {}};
    }
    auto file = cache.commit(partial, track, receiver.format);
    if (!file)
    {
        discard(partial);
        return {Failure::storage, {}};
    }
    return {Failure::none, std::move(*file)};
}
} // namespace dj::opendeezer
