#include "infrastructure/opendeezer/Protocol.h"

#include "infrastructure/opendeezer/Json.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace dj::opendeezer
{
namespace
{
constexpr std::size_t kMaxRows = 2000;
constexpr std::size_t kMaxTextBytes = 240;
constexpr std::size_t kMaxQueryBytes = 500;

auto trim(std::string_view text) -> std::string_view
{
    const auto blank = [](char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; };
    while (!text.empty() && blank(text.front()))
        text.remove_prefix(1);
    while (!text.empty() && blank(text.back()))
        text.remove_suffix(1);
    return text;
}

auto alphanumeric(char c) -> bool
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Cuts on a UTF-8 boundary and drops control characters from service-provided text.
auto displayText(std::string text) -> std::string
{
    std::erase_if(text, [](char c) { return static_cast<unsigned char>(c) < 0x20 || c == 0x7F; });
    if (text.size() > kMaxTextBytes)
    {
        auto end = kMaxTextBytes;
        while (end > 0 && (static_cast<unsigned char>(text[end]) & 0xC0) == 0x80)
            --end;
        text.resize(end);
    }
    return std::string{trim(text)};
}

auto validPort(std::string_view port) -> bool
{
    if (port.empty() || port.size() > 5 || port.front() == '0')
        return false;
    int value = 0;
    for (const auto c : port)
    {
        if (c < '0' || c > '9')
            return false;
        value = value * 10 + (c - '0');
    }
    return value <= 65535;
}

auto readTrack(const json::Value &item) -> std::optional<Track>
{
    Track track{item.text("id"), displayText(item.text("name")),
                displayText(item.text("artistLine")), displayText(item.text("albumName")), 0};
    if (!validId(track.id))
        return {};
    if (track.artist.empty())
        if (const auto &artists = item.list("artists"); !artists.empty())
            track.artist = displayText(artists.front().text("name"));
    const auto duration = item.count("durationMs").value_or(0.0);
    constexpr double kDayMs = 86'400'000.0;
    if (duration > 0.0 && duration <= kDayMs)
        track.durationMs = static_cast<std::int64_t>(std::llround(duration));
    return track;
}

auto readPlaylist(const json::Value &item) -> std::optional<Playlist>
{
    Playlist playlist{item.text("id"), displayText(item.text("name")),
                      displayText(item.text("owner")), 0};
    if (!validId(playlist.id))
        return {};
    const auto count = item.count("trackCount").value_or(0.0);
    if (count > 0.0 && count <= 1'000'000.0)
        playlist.trackCount = static_cast<int>(std::lround(count));
    return playlist;
}

template <typename Row, typename Read>
auto readRows(const json::Value &root, std::string_view name, Read read) -> std::vector<Row>
{
    std::vector<Row> rows;
    for (const auto &item : root.list(name))
    {
        if (rows.size() >= kMaxRows)
            break;
        if (auto row = read(item))
            rows.push_back(std::move(*row));
    }
    return rows;
}

auto document(std::string_view body) -> std::optional<json::Value>
{
    auto root = json::parse(body);
    if (!root || root->kind != json::Value::Kind::object)
        return {};
    return root;
}

auto errorCode(std::string_view body) -> std::string
{
    const auto root = document(body);
    return root ? root->text("error") : std::string{};
}
} // namespace

auto normalizeBaseUrl(std::string_view text) -> std::optional<std::string>
{
    auto url = trim(text);
    if (url.empty())
        return std::string{kDefaultBaseUrl};
    constexpr std::string_view kScheme = "http://";
    if (url.substr(0, kScheme.size()) != kScheme)
        return {};
    url.remove_prefix(kScheme.size());
    while (!url.empty() && url.back() == '/')
        url.remove_suffix(1);
    constexpr std::array<std::string_view, 3> kHosts{"127.0.0.1", "localhost", "[::1]"};
    for (const auto host : kHosts)
    {
        if (url.substr(0, host.size()) != host)
            continue;
        const auto rest = url.substr(host.size());
        if (rest.empty())
            return std::string{kScheme} + std::string{host};
        if (rest.front() == ':' && validPort(rest.substr(1)))
            return std::string{kScheme} + std::string{url};
    }
    return {};
}

auto validToken(std::string_view token) -> bool
{
    constexpr std::string_view kPrefix = "odt_";
    constexpr std::size_t kMinBytes = 12, kMaxBytes = 128;
    if (token.size() < kMinBytes || token.size() > kMaxBytes ||
        token.substr(0, kPrefix.size()) != kPrefix)
        return false;
    return std::ranges::all_of(token,
                               [](char c) { return alphanumeric(c) || c == '_' || c == '-'; });
}

auto validId(std::string_view id) -> bool
{
    // Tracks the user uploaded to Deezer have a negative id.
    if (!id.empty() && id.front() == '-')
        id.remove_prefix(1);
    constexpr std::size_t kMaxDigits = 24;
    return !id.empty() && id.size() <= kMaxDigits &&
           std::ranges::all_of(id, [](char c) { return c >= '0' && c <= '9'; });
}

auto percentEncode(std::string_view text) -> std::string
{
    constexpr std::string_view kHex = "0123456789ABCDEF";
    std::string out;
    out.reserve(text.size() * 3);
    for (const auto c : text)
    {
        if (alphanumeric(c) || c == '-' || c == '_' || c == '.' || c == '~')
        {
            out += c;
            continue;
        }
        const auto byte = static_cast<unsigned char>(c);
        out += '%';
        out += kHex[byte >> 4];
        out += kHex[byte & 0x0F];
    }
    return out;
}

auto sessionPath() -> std::string { return "/api/session"; }
auto accountPath() -> std::string { return "/api/auth/status"; }
auto playlistsPath() -> std::string { return "/api/library/playlists"; }
auto likedTracksPath() -> std::string { return "/api/library/tracks"; }

auto searchPath(std::string_view query) -> std::optional<std::string>
{
    const auto text = trim(query);
    if (text.empty() || text.size() > kMaxQueryBytes || !json::validUtf8(text))
        return {};
    return "/api/search?q=" + percentEncode(text);
}

auto playlistPath(std::string_view id) -> std::optional<std::string>
{
    if (!validId(id))
        return {};
    return "/api/playlist/" + std::string{id};
}

auto streamPath(std::string_view trackId) -> std::optional<std::string>
{
    if (!validId(trackId))
        return {};
    return "/api/stream/" + std::string{trackId} + "?q=mp3_320";
}

auto classify(int status, std::string_view body) -> Failure
{
    if (status == 0)
        return Failure::unreachable;
    if (status == 200 || status == 206)
        return Failure::none;
    const auto code = errorCode(body);
    switch (status)
    {
    case 401:
        return code == "not logged in" ? Failure::notLoggedIn : Failure::tokenRefused;
    case 403:
        return code == "forbidden_scope" ? Failure::scopeMissing : Failure::tokenRefused;
    case 404:
    case 502:
        return Failure::trackUnavailable;
    case 429:
    case 503:
        return Failure::busy;
    default:
        return Failure::unexpected;
    }
}

auto parseFormat(std::string_view header) -> Format
{
    const auto value = trim(header);
    if (value == "MP3_128")
        return Format::mp3_128;
    if (value == "MP3_320")
        return Format::mp3_320;
    return value == "FLAC" ? Format::flac : Format::unknown;
}

auto formatName(Format format) -> std::string_view
{
    switch (format)
    {
    case Format::mp3_128:
        return "MP3_128";
    case Format::mp3_320:
        return "MP3_320";
    case Format::flac:
        return "FLAC";
    case Format::unknown:
        break;
    }
    return "";
}

auto parseSearch(std::string_view body) -> std::optional<SearchPage>
{
    const auto root = document(body);
    if (!root)
        return {};
    return SearchPage{readRows<Track>(*root, "tracks", readTrack),
                      readRows<Playlist>(*root, "playlists", readPlaylist)};
}

auto parseTracks(std::string_view body) -> std::optional<std::vector<Track>>
{
    const auto root = document(body);
    if (!root || !root->find("tracks"))
        return {};
    return readRows<Track>(*root, "tracks", readTrack);
}

auto parsePlaylists(std::string_view body) -> std::optional<std::vector<Playlist>>
{
    const auto root = document(body);
    if (!root || !root->find("playlists"))
        return {};
    return readRows<Playlist>(*root, "playlists", readPlaylist);
}

auto parseSession(std::string_view body, Profile &profile) -> bool
{
    const auto root = document(body);
    if (!root || root->text("role") != "integration")
        return false;
    profile.label = displayText(root->text("label"));
    profile.canBrowse = profile.canStream = false;
    for (const auto &scope : root->list("scopes"))
    {
        // "library" is the read-only scope; "control" also opens search on older builds.
        if (scope.string == "library" || scope.string == "control")
            profile.canBrowse = true;
        if (scope.string == "stream")
            profile.canStream = true;
    }
    return true;
}

auto parseAccount(std::string_view body, Profile &profile) -> bool
{
    const auto root = document(body);
    if (!root || !root->find("loggedIn"))
        return false;
    profile.loggedIn = root->flag("loggedIn");
    profile.loggingIn = root->flag("loggingIn");
    if (const auto *account = root->find("account"))
        profile.account = displayText(account->text("name"));
    return true;
}
} // namespace dj::opendeezer
