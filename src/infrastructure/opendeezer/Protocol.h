#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// Wire contract of the OpenDeezer local HTTP API. Routes, scopes and error codes live here so
// a change on the OpenDeezer side is a small edit in one place.
namespace dj::opendeezer
{
inline constexpr std::string_view kDefaultBaseUrl = "http://127.0.0.1:7655";

struct Connection
{
    std::string baseUrl{kDefaultBaseUrl};
    std::string token;
    bool operator==(const Connection &) const = default;
};

struct Track
{
    std::string id, title, artist, album;
    std::int64_t durationMs{};
    bool operator==(const Track &) const = default;
};

struct Playlist
{
    std::string id, name, owner;
    int trackCount{};
    bool operator==(const Playlist &) const = default;
};

struct SearchPage
{
    std::vector<Track> tracks;
    std::vector<Playlist> playlists;
};

// What the token may do and who is signed in, from /api/session and /api/auth/status.
struct Profile
{
    std::string label, account;
    bool canBrowse{}, canStream{}, loggedIn{}, loggingIn{};
};

enum class Format
{
    unknown,
    mp3_128,
    mp3_320,
    flac
};

enum class Failure
{
    none,
    invalidAddress,
    tokenMissing,
    unreachable,
    tokenRefused,
    scopeMissing,
    notLoggedIn,
    busy,
    trackUnavailable,
    previewOnly,
    unsupportedFormat,
    tooLarge,
    interrupted,
    storage,
    cancelled,
    unexpected
};

// Only loopback hosts are accepted: the token never leaves this computer.
[[nodiscard]] auto normalizeBaseUrl(std::string_view text) -> std::optional<std::string>;
[[nodiscard]] auto validToken(std::string_view token) -> bool;
[[nodiscard]] auto validId(std::string_view id) -> bool;
[[nodiscard]] auto percentEncode(std::string_view text) -> std::string;

[[nodiscard]] auto sessionPath() -> std::string;
[[nodiscard]] auto accountPath() -> std::string;
[[nodiscard]] auto searchPath(std::string_view query) -> std::optional<std::string>;
[[nodiscard]] auto playlistsPath() -> std::string;
[[nodiscard]] auto likedTracksPath() -> std::string;
[[nodiscard]] auto playlistPath(std::string_view id) -> std::optional<std::string>;
// Always asks for MP3: the decks do not read FLAC.
[[nodiscard]] auto streamPath(std::string_view trackId) -> std::optional<std::string>;

// Status 0 means that no HTTP reply arrived.
[[nodiscard]] auto classify(int status, std::string_view body) -> Failure;
[[nodiscard]] auto parseFormat(std::string_view header) -> Format;
[[nodiscard]] auto formatName(Format format) -> std::string_view;

[[nodiscard]] auto parseSearch(std::string_view body) -> std::optional<SearchPage>;
[[nodiscard]] auto parseTracks(std::string_view body) -> std::optional<std::vector<Track>>;
[[nodiscard]] auto parsePlaylists(std::string_view body) -> std::optional<std::vector<Playlist>>;
[[nodiscard]] auto parseSession(std::string_view body, Profile &profile) -> bool;
[[nodiscard]] auto parseAccount(std::string_view body, Profile &profile) -> bool;
} // namespace dj::opendeezer
