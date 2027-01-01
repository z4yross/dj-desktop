#pragma once
#include "infrastructure/opendeezer/Protocol.h"
#include "infrastructure/opendeezer/TrackCache.h"

#include <atomic>
#include <functional>
#include <span>
#include <stop_token>

namespace dj::opendeezer
{
// Head of an HTTP reply. Status 0 means that no reply arrived.
struct Head
{
    int status{};
    std::string format;
    bool preview{};
    std::int64_t length{-1};
};

struct Exchange
{
    Head head;
    // JSON replies and error bodies, bounded by json::kMaxBytes.
    std::string body;
    // False when the transfer stopped before the end of the reply.
    bool complete{};
};

// Port for the HTTP adapter. Implementations send "Authorization: Bearer <token>", follow no
// redirects and never log the token.
class Transport
{
  public:
    // Receives the head once with an empty chunk, then the body. Returning false aborts.
    using Sink = std::function<bool(const Head &, std::span<const char>)>;
    virtual ~Transport() = default;
    // With a sink, a 200 or 206 body goes to the sink instead of Exchange::body.
    virtual auto get(const std::string &url, const std::string &token, std::stop_token stop,
                     const Sink &sink = {}) -> Exchange = 0;
};

template <typename Value> struct Result
{
    Failure failure{Failure::none};
    Value value{};
    [[nodiscard]] auto ok() const -> bool { return failure == Failure::none; }
};

struct Progress
{
    std::atomic<std::int64_t> received{}, total{-1};
};

// Blocking calls for worker threads. One instance per worker.
class Client final
{
  public:
    static constexpr std::int64_t kMaxTrackBytes = 400LL * 1024 * 1024;
    Client(Connection connection, Transport &transport);

    [[nodiscard]] auto probe(std::stop_token stop) const -> Result<Profile>;
    [[nodiscard]] auto search(std::string_view query, std::stop_token stop) const
        -> Result<SearchPage>;
    [[nodiscard]] auto playlists(std::stop_token stop) const -> Result<std::vector<Playlist>>;
    [[nodiscard]] auto playlistTracks(std::string_view id, std::stop_token stop) const
        -> Result<std::vector<Track>>;
    [[nodiscard]] auto likedTracks(std::stop_token stop) const -> Result<std::vector<Track>>;
    // Returns the cached file when present. A 30 second preview is refused, never cached.
    [[nodiscard]] auto download(const Track &track, const TrackCache &cache, unsigned slot,
                                std::stop_token stop, Progress *progress = nullptr) const
        -> Result<std::filesystem::path>;

  private:
    [[nodiscard]] auto ready() const -> Failure;
    [[nodiscard]] auto fetch(const std::string &path, std::stop_token stop, std::string &body) const
        -> Failure;
    template <typename Value, typename Parse>
    [[nodiscard]] auto read(const std::optional<std::string> &path, std::stop_token stop,
                            Parse parse) const -> Result<Value>;
    Connection link;
    Transport &http;
};
} // namespace dj::opendeezer
