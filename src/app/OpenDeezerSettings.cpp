#include "app/OpenDeezerSettings.h"

#include "infrastructure/opendeezer/Json.h"

#include <filesystem>

namespace dj::app
{
namespace
{
constexpr int kVersion = 1;
constexpr juce::int64 kMaxBytes = 4096;

auto text(const std::string &value) -> juce::String
{
    return juce::String::fromUTF8(value.c_str());
}

auto valid(const opendeezer::Connection &connection) -> bool
{
    return opendeezer::normalizeBaseUrl(connection.baseUrl) == connection.baseUrl &&
           (connection.token.empty() || opendeezer::validToken(connection.token));
}

// Other local users must not read the token.
void restrictToOwner(const juce::File &target)
{
    std::error_code error;
    const auto path = target.getFullPathName().toStdString();
    std::filesystem::permissions(
        std::filesystem::path{std::u8string(path.begin(), path.end())},
        std::filesystem::perms::owner_read | std::filesystem::perms::owner_write, error);
}
} // namespace

auto OpenDeezerSettings::location() -> juce::File
{
#if DJ_ISOLATED_TESTS
    return {};
#else
    auto root = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
#if JUCE_MAC
    root = root.getChildFile("Application Support");
#endif
    return root.getChildFile("DJ Desktop/Settings/opendeezer-v1.json");
#endif
}

auto OpenDeezerSettings::load() const -> opendeezer::Connection
{
    if (file == juce::File{} || file.isSymbolicLink() || !file.existsAsFile() ||
        file.getSize() <= 0 || file.getSize() > kMaxBytes)
        return {};
    const auto data = opendeezer::json::parse(file.loadFileAsString().toStdString());
    if (!data || data->count("version") != static_cast<double>(kVersion))
        return {};
    opendeezer::Connection connection{data->text("baseUrl"), data->text("token")};
    return valid(connection) ? connection : opendeezer::Connection{};
}

auto OpenDeezerSettings::save(const opendeezer::Connection &connection) const -> bool
{
    if (!valid(connection))
        return false;
    if (file == juce::File{})
        return true;
    if (file.isSymbolicLink() || file.isDirectory() ||
        !file.getParentDirectory().createDirectory().wasOk())
        return false;
    // Both values passed valid(): neither contains a character that JSON must escape.
    const auto json = "{\"version\":" + juce::String{kVersion} + ",\"baseUrl\":\"" +
                      text(connection.baseUrl) + "\",\"token\":\"" + text(connection.token) +
                      "\"}\n";
    const juce::TemporaryFile temporary(file);
    const auto &staging = temporary.getFile();
    {
        juce::FileOutputStream stream(staging);
        if (!stream.openedOk() || !stream.write(json.toRawUTF8(), json.getNumBytesAsUTF8()))
            return false;
        stream.flush();
        if (stream.getStatus().failed())
            return false;
    }
    restrictToOwner(staging);
    return staging.replaceFileIn(file);
}
} // namespace dj::app
