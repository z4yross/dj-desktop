#include "infrastructure/opendeezer/TrackCache.h"

#include <algorithm>
#include <array>
#include <system_error>
#include <vector>

namespace dj::opendeezer
{
namespace
{
namespace fs = std::filesystem;
constexpr std::string_view kPartialSuffix = ".part";
constexpr std::string_view kAudioSuffix = ".mp3";
constexpr std::string_view kMarker = " [dz-";
constexpr std::size_t kMaxTitleBytes = 96;

auto toPath(const std::string &utf8) -> fs::path
{
    return fs::path{std::u8string(utf8.begin(), utf8.end())};
}

auto fromPath(const fs::path &path) -> std::string
{
    const auto text = path.u8string();
    return {text.begin(), text.end()};
}

// Keeps a readable name that is valid on Windows and macOS.
auto safeTitle(const Track &track) -> std::string
{
    auto text = track.artist.empty() ? track.title : track.artist + " - " + track.title;
    for (auto &c : text)
    {
        constexpr std::string_view kReserved = "<>:\"/\\|?*[]";
        if (static_cast<unsigned char>(c) < 0x20 || c == 0x7F ||
            kReserved.find(c) != std::string_view::npos)
            c = '_';
    }
    if (text.size() > kMaxTitleBytes)
    {
        auto end = kMaxTitleBytes;
        while (end > 0 && (static_cast<unsigned char>(text[end]) & 0xC0) == 0x80)
            --end;
        text.resize(end);
    }
    while (!text.empty() && (text.back() == ' ' || text.back() == '.'))
        text.pop_back();
    while (!text.empty() && text.front() == ' ')
        text.erase(text.begin());
    return text.empty() ? std::string{"Deezer"} : text;
}

auto tag(const Track &track, Format format) -> std::string
{
    return std::string{kMarker} + track.id + " " + std::string{formatName(format)} + "]" +
           std::string{kAudioSuffix};
}

auto hasSuffix(std::string_view text, std::string_view suffix) -> bool
{
    return text.size() >= suffix.size() && text.substr(text.size() - suffix.size()) == suffix;
}

// Only files this cache names: a finished track or a partial download.
auto ownFile(const fs::directory_entry &entry) -> bool
{
    std::error_code error;
    if (entry.is_symlink(error) || !entry.is_regular_file(error))
        return false;
    const auto name = fromPath(entry.path().filename());
    return hasSuffix(name, kPartialSuffix) ||
           (hasSuffix(name, kAudioSuffix) && name.find(kMarker) != std::string::npos);
}

struct Entry
{
    fs::path path;
    fs::file_time_type modified;
    std::uintmax_t bytes{};
};

auto entries(const fs::path &folder) -> std::vector<Entry>
{
    std::vector<Entry> found;
    std::error_code error;
    for (fs::directory_iterator it{folder, error}, end; !error && it != end; it.increment(error))
    {
        if (!ownFile(*it))
            continue;
        std::error_code ignored;
        found.push_back({it->path(), it->last_write_time(ignored), it->file_size(ignored)});
    }
    return found;
}
} // namespace

auto cacheFileName(const Track &track, Format format) -> std::string
{
    if (!validId(track.id) || (format != Format::mp3_128 && format != Format::mp3_320))
        return {};
    return safeTitle(track) + tag(track, format);
}

TrackCache::TrackCache(fs::path directory, std::uintmax_t capBytes)
    : folder(std::move(directory)), cap(capBytes)
{
}

auto TrackCache::find(const Track &track) const -> std::optional<fs::path>
{
    for (const auto format : std::array{Format::mp3_320, Format::mp3_128})
    {
        const auto name = cacheFileName(track, format);
        if (name.empty())
            return {};
        const auto file = folder / toPath(name);
        std::error_code error;
        if (fs::is_regular_file(fs::symlink_status(file, error)) && fs::file_size(file, error) > 0)
            return file;
    }
    return {};
}

auto TrackCache::partial(const Track &track, unsigned slot) const -> fs::path
{
    std::error_code error;
    fs::create_directories(folder, error);
    if (!validId(track.id) || !fs::is_directory(fs::symlink_status(folder, error)))
        return {};
    return folder /
           toPath("dz-" + track.id + "-" + std::to_string(slot) + std::string{kPartialSuffix});
}

auto TrackCache::commit(const fs::path &partialFile, const Track &track, Format format) const
    -> std::optional<fs::path>
{
    const auto name = cacheFileName(track, format);
    if (name.empty())
        return {};
    const auto target = folder / toPath(name);
    std::error_code error;
    fs::rename(partialFile, target, error);
    if (error)
        return {};
    trim(target);
    return target;
}

void TrackCache::trim(const fs::path &keep) const
{
    auto files = entries(folder);
    std::uintmax_t total{};
    for (const auto &file : files)
        total += file.bytes;
    std::ranges::sort(files, {}, &Entry::modified);
    for (const auto &file : files)
    {
        if (total <= cap)
            return;
        // A partial file belongs to a transfer that is still running.
        if (file.path == keep || hasSuffix(fromPath(file.path.filename()), kPartialSuffix))
            continue;
        std::error_code error;
        if (fs::remove(file.path, error))
            total -= std::min(total, file.bytes);
    }
}

void TrackCache::clear() const
{
    for (const auto &file : entries(folder))
    {
        std::error_code error;
        fs::remove(file.path, error);
    }
    std::error_code error;
    fs::remove(folder, error);
}
} // namespace dj::opendeezer
