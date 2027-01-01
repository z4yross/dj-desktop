#include "infrastructure/opendeezer/Client.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace dj::opendeezer
{
namespace
{
namespace fs = std::filesystem;
const std::string kToken = "odt_" + std::string(43, 'k');
const std::string kBase{kDefaultBaseUrl};
const Track kTrack{"1001", "Título: uno/dos?", "Artista", "Disco", 200000};

struct Reply
{
    int status{200};
    std::string body;
    std::string format{"MP3_320"};
    bool preview{};
    std::int64_t length{-1};
    bool complete{true};
};

// Answers from a table. No socket is opened.
class ScriptedTransport final : public Transport
{
  public:
    std::map<std::string, Reply> replies;
    std::vector<std::string> requested, tokens;
    std::stop_source *stopAfterFirstChunk{};

    auto get(const std::string &url, const std::string &token, std::stop_token, const Sink &sink)
        -> Exchange override
    {
        requested.push_back(url);
        tokens.push_back(token);
        const auto found = replies.find(url);
        if (found == replies.end())
            return {};
        const auto &reply = found->second;
        Exchange exchange{{reply.status, reply.format, reply.preview, reply.length}, {}, false};
        if (!sink || reply.status != 200)
        {
            exchange.body = reply.body;
            exchange.complete = reply.complete;
            return exchange;
        }
        if (!sink(exchange.head, {}))
            return exchange;
        const auto half = reply.body.size() / 2;
        if (!sink(exchange.head, std::span{reply.body}.first(half)))
            return exchange;
        if (stopAfterFirstChunk)
        {
            stopAfterFirstChunk->request_stop();
            return exchange;
        }
        if (!sink(exchange.head, std::span{reply.body}.subspan(half)))
            return exchange;
        exchange.complete = reply.complete;
        return exchange;
    }
};

struct Workspace
{
    fs::path root;
    Workspace()
    {
        const auto unique = std::chrono::steady_clock::now().time_since_epoch().count();
        root = fs::temp_directory_path() / ("dj-opendeezer-" + std::to_string(unique));
        REQUIRE(fs::create_directory(root));
    }
    ~Workspace()
    {
        std::error_code error;
        fs::remove_all(root, error);
    }
    [[nodiscard]] auto names() const -> std::set<std::string>
    {
        std::set<std::string> result;
        for (const auto &entry : fs::directory_iterator(root))
        {
            const auto name = entry.path().filename().u8string();
            result.emplace(name.begin(), name.end());
        }
        return result;
    }
};

auto contents(const fs::path &file) -> std::string
{
    std::ifstream input(file, std::ios::binary);
    return {std::istreambuf_iterator<char>{input}, {}};
}

void write(const fs::path &file, std::size_t bytes)
{
    std::ofstream output(file, std::ios::binary);
    output << std::string(bytes, '\0');
}

struct Rig
{
    Workspace workspace;
    ScriptedTransport transport;
    TrackCache cache{workspace.root};
    Client client{{kBase, kToken}, transport};
    const std::string streamUrl = kBase + "/api/stream/1001?q=mp3_320";

    auto download(std::stop_token stop = {}, Progress *progress = nullptr)
    {
        return client.download(kTrack, cache, 0, stop, progress);
    }
};
} // namespace

TEST_CASE("OpenDeezer cache names files by track id and served format", "[opendeezer][cache]")
{
    CHECK(cacheFileName(kTrack, Format::mp3_320) ==
          "Artista - Título_ uno_dos_ [dz-1001 MP3_320].mp3");
    CHECK(cacheFileName(kTrack, Format::mp3_128) ==
          "Artista - Título_ uno_dos_ [dz-1001 MP3_128].mp3");
    CHECK(cacheFileName({"7", "", "", "", 0}, Format::mp3_320) == "Deezer [dz-7 MP3_320].mp3");
    CHECK(cacheFileName({"7", " ... ", "", "", 0}, Format::mp3_320) == "Deezer [dz-7 MP3_320].mp3");
    CHECK(cacheFileName({"7", std::string(300, 'a') + "é", "", "", 0}, Format::mp3_320) ==
          std::string(96, 'a') + " [dz-7 MP3_320].mp3");
    CHECK(cacheFileName({"7", std::string(95, 'a') + "éé", "", "", 0}, Format::mp3_320) ==
          std::string(95, 'a') + " [dz-7 MP3_320].mp3");
    CHECK(cacheFileName(kTrack, Format::flac).empty());
    CHECK(cacheFileName(kTrack, Format::unknown).empty());
    CHECK(cacheFileName({"../x", "a", "b", "", 0}, Format::mp3_320).empty());
}

TEST_CASE("OpenDeezer cache trims oldest files and clears only its own", "[opendeezer][cache]")
{
    Workspace workspace;
    const TrackCache cache{workspace.root, 350};
    const auto first = workspace.root / "a [dz-1 MP3_320].mp3";
    const auto second = workspace.root / "b [dz-2 MP3_320].mp3";
    const auto third = workspace.root / "c [dz-3 MP3_128].mp3";
    const auto foreign = workspace.root / "mine.mp3";
    const auto running = workspace.root / "dz-9-1.part";
    for (const auto &file : {first, second, third, foreign, running})
        write(file, 100);
    const auto now = fs::last_write_time(third);
    fs::last_write_time(first, now - std::chrono::hours{2});
    fs::last_write_time(second, now - std::chrono::hours{1});
    fs::last_write_time(running, now - std::chrono::hours{3});

    cache.trim(first);
    CHECK(workspace.names() == std::set<std::string>{"a [dz-1 MP3_320].mp3", "c [dz-3 MP3_128].mp3",
                                                     "dz-9-1.part", "mine.mp3"});
    CHECK(cache.find({"3", "c", "", "", 0}) == third);
    CHECK_FALSE(cache.find({"2", "b", "", "", 0}));

    cache.clear();
    CHECK(workspace.names() == std::set<std::string>{"mine.mp3"});
    CHECK(fs::exists(workspace.root));
}

TEST_CASE("OpenDeezer client refuses to send without a valid address and token", "[opendeezer]")
{
    ScriptedTransport transport;
    const std::stop_token stop;
    CHECK(Client{{kBase, ""}, transport}.probe(stop).failure == Failure::tokenMissing);
    CHECK(Client{{kBase, "secret"}, transport}.search("a", stop).failure == Failure::tokenMissing);
    CHECK(Client{{"http://example.com", kToken}, transport}.playlists(stop).failure ==
          Failure::invalidAddress);
    CHECK(Client{{"http://127.0.0.1:7655/", kToken}, transport}.likedTracks(stop).failure ==
          Failure::invalidAddress);
    CHECK(transport.requested.empty());
}

TEST_CASE("OpenDeezer probe reports each connection state", "[opendeezer]")
{
    Rig rig;
    const std::stop_token stop;
    CHECK(rig.client.probe(stop).failure == Failure::unreachable);

    auto &session = rig.transport.replies[kBase + "/api/session"];
    auto &account = rig.transport.replies[kBase + "/api/auth/status"];
    session = {401, R"({"error":"invalid_token"})"};
    CHECK(rig.client.probe(stop).failure == Failure::tokenRefused);
    session = {200, R"({"role":"integration","label":"DJ","scopes":["stream"]})"};
    CHECK(rig.client.probe(stop).failure == Failure::scopeMissing);
    session = {200, R"({"role":"integration","label":"DJ","scopes":["library","stream"]})"};
    account = {200, R"({"loggedIn":false,"loggingIn":false})"};
    CHECK(rig.client.probe(stop).failure == Failure::notLoggedIn);
    account = {200, R"({"loggedIn":true,"loggingIn":false,"account":{"name":"Kevin"}})"};
    const auto ready = rig.client.probe(stop);
    REQUIRE(ready.ok());
    CHECK(ready.value.label == "DJ");
    CHECK(ready.value.account == "Kevin");
    account = {200, "<html>"};
    CHECK(rig.client.probe(stop).failure == Failure::unexpected);
    for (const auto &token : rig.transport.tokens)
        CHECK(token == kToken);
}

TEST_CASE("OpenDeezer client reads search, playlists and their tracks", "[opendeezer]")
{
    Rig rig;
    const std::stop_token stop;
    rig.transport.replies[kBase + "/api/search?q=uno%20dos"] = {
        200, R"({"tracks":[{"id":"1","name":"Uno"}],"playlists":[{"id":"2","name":"Dos"}]})"};
    rig.transport.replies[kBase + "/api/library/playlists"] = {
        200, R"({"playlists":[{"id":"2","name":"Dos","trackCount":3}]})"};
    rig.transport.replies[kBase + "/api/playlist/2"] = {200,
                                                        R"({"tracks":[{"id":"1","name":"Uno"}]})"};
    rig.transport.replies[kBase + "/api/library/tracks"] = {401, R"({"error":"not logged in"})"};

    const auto page = rig.client.search(" uno dos ", stop);
    REQUIRE(page.ok());
    CHECK(page.value.tracks.size() == 1);
    CHECK(page.value.playlists.size() == 1);
    const auto lists = rig.client.playlists(stop);
    REQUIRE(lists.ok());
    CHECK(lists.value.front().trackCount == 3);
    const auto tracks = rig.client.playlistTracks("2", stop);
    REQUIRE(tracks.ok());
    CHECK(tracks.value.front().title == "Uno");
    CHECK(rig.client.likedTracks(stop).failure == Failure::notLoggedIn);
    CHECK(rig.client.playlistTracks("2/../x", stop).failure == Failure::unexpected);
    CHECK(rig.client.search("  ", stop).failure == Failure::unexpected);
    CHECK(rig.transport.requested.size() == 4);

    rig.transport.replies[kBase + "/api/library/playlists"].complete = false;
    CHECK(rig.client.playlists(stop).failure == Failure::interrupted);
    rig.transport.replies[kBase + "/api/library/playlists"] = {404, "404 page not found"};
    CHECK(rig.client.playlists(stop).failure == Failure::unexpected);
}

TEST_CASE("OpenDeezer download stores the whole file once per track and format", "[opendeezer]")
{
    Rig rig;
    const std::string audio(4096, 'm');
    rig.transport.replies[rig.streamUrl] = {200, audio, "MP3_128", false, 4096};
    Progress progress;

    const auto first = rig.download({}, &progress);
    REQUIRE(first.ok());
    CHECK(first.value.filename() ==
          fs::path{std::u8string{u8"Artista - Título_ uno_dos_ [dz-1001 MP3_128].mp3"}});
    CHECK(contents(first.value) == audio);
    CHECK(progress.received == 4096);
    CHECK(progress.total == 4096);
    CHECK(rig.workspace.names().size() == 1);

    const auto second = rig.download();
    REQUIRE(second.ok());
    CHECK(second.value == first.value);
    CHECK(rig.transport.requested.size() == 1);
}

TEST_CASE("OpenDeezer download never keeps a preview or an unreadable format", "[opendeezer]")
{
    Rig rig;
    auto &reply = rig.transport.replies[rig.streamUrl];
    reply = {200, std::string(512, 'p'), "MP3_128", true, 512};
    CHECK(rig.download().failure == Failure::previewOnly);
    reply = {200, std::string(512, 'f'), "FLAC", false, 512};
    CHECK(rig.download().failure == Failure::unsupportedFormat);
    reply = {200, std::string(512, 'u'), "", false, 512};
    CHECK(rig.download().failure == Failure::unsupportedFormat);
    reply = {200, "", "MP3_320", false, Client::kMaxTrackBytes + 1};
    CHECK(rig.download().failure == Failure::tooLarge);
    CHECK(rig.workspace.names().empty());
}

TEST_CASE("OpenDeezer download maps service errors and leaves no partial file", "[opendeezer]")
{
    Rig rig;
    CHECK(rig.download().failure == Failure::unreachable);
    auto &reply = rig.transport.replies[rig.streamUrl];
    reply = {401, R"({"error":"invalid_token"})"};
    CHECK(rig.download().failure == Failure::tokenRefused);
    reply = {401, R"({"error":"not logged in"})"};
    CHECK(rig.download().failure == Failure::notLoggedIn);
    reply = {403, R"({"error":"forbidden_scope"})"};
    CHECK(rig.download().failure == Failure::scopeMissing);
    reply = {502, R"({"error":"stream_unavailable"})"};
    CHECK(rig.download().failure == Failure::trackUnavailable);
    reply = {503, R"({"error":"too_many_streams"})"};
    CHECK(rig.download().failure == Failure::busy);
    reply = {429, R"({"error":"rate_limited"})"};
    CHECK(rig.download().failure == Failure::busy);
    reply = {200, std::string(512, 's'), "MP3_320", false, 1024};
    CHECK(rig.download().failure == Failure::interrupted);
    reply = {200, std::string(512, 's'), "MP3_320", false, -1, false};
    CHECK(rig.download().failure == Failure::interrupted);
    reply = {200, "", "MP3_320", false, 0};
    CHECK(rig.download().failure == Failure::interrupted);
    CHECK(rig.client.download({"x/y", "a", "b", "", 0}, rig.cache, 0, {}).failure ==
          Failure::trackUnavailable);
    CHECK(rig.workspace.names().empty());
}

TEST_CASE("OpenDeezer download stops on cancellation and removes its partial file", "[opendeezer]")
{
    Rig rig;
    rig.transport.replies[rig.streamUrl] = {200, std::string(2048, 'c'), "MP3_320", false, 2048};
    std::stop_source source;
    rig.transport.stopAfterFirstChunk = &source;
    CHECK(rig.download(source.get_token()).failure == Failure::cancelled);
    CHECK(rig.workspace.names().empty());
}

TEST_CASE("OpenDeezer download reports a cache folder that cannot be used", "[opendeezer]")
{
    Workspace workspace;
    const auto blocked = workspace.root / "file";
    write(blocked, 1);
    ScriptedTransport transport;
    const Client client{{kBase, kToken}, transport};
    CHECK(client.download(kTrack, TrackCache{blocked}, 0, {}).failure == Failure::storage);
    CHECK(transport.requested.empty());
}
} // namespace dj::opendeezer
