#pragma once
#include "infrastructure/opendeezer/Protocol.h"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

namespace dj::opendeezer
{
// "Artist - Title [dz-<id> <FORMAT>].mp3". The deck shows the file name, so it stays readable.
// Empty when the format cannot be decoded or the id is not valid.
[[nodiscard]] auto cacheFileName(const Track &track, Format format) -> std::string;

// Session cache of downloaded tracks, one file per track id and served format.
// Each instance owns its directory: clear() removes every cache file in it.
class TrackCache final
{
  public:
    static constexpr std::uintmax_t kDefaultCapBytes = 2ULL * 1024 * 1024 * 1024;
    explicit TrackCache(std::filesystem::path directory,
                        std::uintmax_t capBytes = kDefaultCapBytes);

    [[nodiscard]] auto directory() const -> const std::filesystem::path & { return folder; }
    [[nodiscard]] auto find(const Track &track) const -> std::optional<std::filesystem::path>;
    // Creates the directory. Empty when it cannot be used.
    [[nodiscard]] auto partial(const Track &track, unsigned slot) const -> std::filesystem::path;
    // Publishes a finished download and trims older files over the cap.
    [[nodiscard]] auto commit(const std::filesystem::path &partialFile, const Track &track,
                              Format format) const -> std::optional<std::filesystem::path>;
    void trim(const std::filesystem::path &keep) const;
    void clear() const;

  private:
    std::filesystem::path folder;
    std::uintmax_t cap;
};
} // namespace dj::opendeezer
