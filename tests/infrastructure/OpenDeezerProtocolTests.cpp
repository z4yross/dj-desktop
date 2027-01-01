#include "infrastructure/opendeezer/Json.h"
#include "infrastructure/opendeezer/Protocol.h"

#include <catch2/catch_test_macros.hpp>

#include <string>

namespace dj::opendeezer
{
namespace
{
// Numeric ids and invented names only. No catalogue data is stored in the repository.
constexpr auto kSearchReply = R"({
  "tracks": [
    {"id":"1001","name":"Primera \"pista\"","durationMs":224000,
     "artists":[{"id":"27","name":"Artista Uno"}],"artistLine":"Artista Uno, Artista Dos",
     "artistId":"27","albumName":"Disco \u00c1lbum","artworkUrl":"https://example.invalid/a",
     "explicit":false},
    {"id":"not a number","name":"Descartada"},
    {"id":"-77","name":"Subida propia","artists":[{"id":"1","name":"Yo"}],"durationMs":1.5e3}
  ],
  "albums": [], "artists": [],
  "playlists": [{"id":"908","name":"Sábado","owner":"kevin","trackCount":42,"artworkUrl":""}]
})";
} // namespace

TEST_CASE("OpenDeezer JSON reader accepts strict documents only", "[opendeezer][json]")
{
    const auto value = json::parse(R"({"a":[1,-2.5,3e2,true,null,"x\ud83c\udfb5\n"],"b":{}})");
    REQUIRE(value);
    const auto &items = value->list("a");
    REQUIRE(items.size() == 6);
    CHECK(items[0].number == 1.0);
    CHECK(items[1].number == -2.5);
    CHECK(items[2].number == 300.0);
    CHECK(items[3].boolean);
    CHECK(items[4].kind == json::Value::Kind::null);
    CHECK(items[5].string == "x\xF0\x9F\x8E\xB5\n");
    CHECK(value->find("b")->kind == json::Value::Kind::object);
    CHECK(value->text("missing").empty());
    CHECK_FALSE(value->count("a"));

    for (const auto *broken : {"", "{", "{\"a\":1,}", "[1 2]", "{\"a\":01}", "{\"a\":1} x",
                               "\"\\ud83c\"", "\"\\x\"", "{'a':1}", "[1.]", "nul", "\"open",
                               "{\"a\":\"\x01\"}", "\"\xC3\x28\"", "\"\xED\xA0\x80\""})
        CHECK_FALSE(json::parse(broken));
    CHECK(json::parse(std::string(json::kMaxDepth, '[') + std::string(json::kMaxDepth, ']')));
    CHECK_FALSE(
        json::parse(std::string(json::kMaxDepth + 1, '[') + std::string(json::kMaxDepth + 1, ']')));
    CHECK_FALSE(json::parse("\"" + std::string(json::kMaxBytes, 'a') + "\""));
}

TEST_CASE("OpenDeezer address accepts loopback hosts only", "[opendeezer][url]")
{
    CHECK(normalizeBaseUrl("") == std::string{kDefaultBaseUrl});
    CHECK(normalizeBaseUrl("  http://127.0.0.1:7655/ ") == "http://127.0.0.1:7655");
    CHECK(normalizeBaseUrl("http://localhost:49152") == "http://localhost:49152");
    CHECK(normalizeBaseUrl("http://[::1]:7655") == "http://[::1]:7655");
    CHECK(normalizeBaseUrl("http://127.0.0.1") == "http://127.0.0.1");
    for (const auto *refused :
         {"https://127.0.0.1:7655", "http://192.168.0.2:7655", "http://example.com",
          "http://127.0.0.1.example.com:7655", "http://localhost.example.com", "http://127.0.0.1:0",
          "http://127.0.0.1:65536", "http://127.0.0.1:7655/api", "http://user@127.0.0.1:7655",
          "http://127.0.0.1:76 55", "127.0.0.1:7655", "http://127.0.0.1:7655?x=1",
          "http://127.0.0.1:"})
        CHECK_FALSE(normalizeBaseUrl(refused));
}

TEST_CASE("OpenDeezer token and ids are checked before they reach a request", "[opendeezer][url]")
{
    CHECK(validToken("odt_" + std::string(43, 'A')));
    CHECK(validToken("odt_abc-DEF_123"));
    CHECK_FALSE(validToken(""));
    CHECK_FALSE(validToken("odt_"));
    CHECK_FALSE(validToken("abc_" + std::string(43, 'A')));
    CHECK_FALSE(validToken("odt_abc def ghi jkl"));
    CHECK_FALSE(validToken("odt_abcdefgh\r\nX-Other: 1"));
    CHECK_FALSE(validToken("odt_" + std::string(200, 'A')));

    CHECK(validId("3135556"));
    CHECK(validId("-77"));
    for (const auto *refused : {"", "-", "12a", "1/2", "..", "1 2", "1234567890123456789012345"})
        CHECK_FALSE(validId(refused));
}

TEST_CASE("OpenDeezer request paths are escaped", "[opendeezer][url]")
{
    CHECK(percentEncode("a b&c=d/é~") == "a%20b%26c%3Dd%2F%C3%A9~");
    CHECK(searchPath("  daft punk & más ") == "/api/search?q=daft%20punk%20%26%20m%C3%A1s");
    CHECK_FALSE(searchPath("   "));
    CHECK_FALSE(searchPath(std::string(501, 'a')));
    CHECK_FALSE(searchPath("\xFF\xFE"));
    CHECK(playlistPath("908") == "/api/playlist/908");
    CHECK_FALSE(playlistPath("908/../../settings"));
    CHECK(streamPath("1001") == "/api/stream/1001?q=mp3_320");
    CHECK_FALSE(streamPath("1001?q=flac"));
    CHECK(sessionPath() == "/api/session");
    CHECK(accountPath() == "/api/auth/status");
    CHECK(playlistsPath() == "/api/library/playlists");
    CHECK(likedTracksPath() == "/api/library/tracks");
}

TEST_CASE("OpenDeezer replies map to one failure each", "[opendeezer][errors]")
{
    CHECK(classify(0, "") == Failure::unreachable);
    CHECK(classify(200, "") == Failure::none);
    CHECK(classify(206, "") == Failure::none);
    CHECK(classify(401, R"({"error":"invalid_token"})") == Failure::tokenRefused);
    CHECK(classify(401, R"({"error":"not logged in"})") == Failure::notLoggedIn);
    CHECK(classify(401, "not json") == Failure::tokenRefused);
    CHECK(classify(403, R"({"error":"forbidden_scope"})") == Failure::scopeMissing);
    CHECK(classify(403, R"({"error":"forbidden"})") == Failure::tokenRefused);
    CHECK(classify(404, R"({"error":"no_such_track"})") == Failure::trackUnavailable);
    CHECK(classify(502, R"({"error":"stream_unavailable"})") == Failure::trackUnavailable);
    CHECK(classify(429, R"({"error":"rate_limited"})") == Failure::busy);
    CHECK(classify(503, R"({"error":"too_many_streams"})") == Failure::busy);
    CHECK(classify(400, R"({"error":"invalid trackId"})") == Failure::unexpected);
    CHECK(classify(500, R"({"error":"internal error"})") == Failure::unexpected);
    CHECK(classify(302, "") == Failure::unexpected);
}

TEST_CASE("OpenDeezer stream format header is read exactly", "[opendeezer][parse]")
{
    CHECK(parseFormat("MP3_320") == Format::mp3_320);
    CHECK(parseFormat(" MP3_128 ") == Format::mp3_128);
    CHECK(parseFormat("FLAC") == Format::flac);
    CHECK(parseFormat("mp3_320") == Format::unknown);
    CHECK(parseFormat("") == Format::unknown);
    CHECK(std::string{formatName(Format::mp3_320)} == "MP3_320");
    CHECK(formatName(Format::unknown).empty());
}

TEST_CASE("OpenDeezer search reply keeps valid tracks and playlists", "[opendeezer][parse]")
{
    const auto page = parseSearch(kSearchReply);
    REQUIRE(page);
    REQUIRE(page->tracks.size() == 2);
    CHECK(page->tracks[0] ==
          Track{"1001", "Primera \"pista\"", "Artista Uno, Artista Dos", "Disco Álbum", 224000});
    CHECK(page->tracks[1] == Track{"-77", "Subida propia", "Yo", "", 1500});
    REQUIRE(page->playlists.size() == 1);
    CHECK(page->playlists[0] == Playlist{"908", "Sábado", "kevin", 42});

    const auto tracks = parseTracks(kSearchReply);
    REQUIRE(tracks);
    CHECK(tracks->size() == 2);
    const auto playlists = parsePlaylists(kSearchReply);
    REQUIRE(playlists);
    CHECK(playlists->size() == 1);

    CHECK(parseSearch("{}")->tracks.empty());
    CHECK_FALSE(parseSearch("[]"));
    CHECK_FALSE(parseTracks("{}"));
    CHECK_FALSE(parsePlaylists(R"({"tracks":[]})"));
    CHECK_FALSE(parseTracks("{\"tracks\":"));
}

TEST_CASE("OpenDeezer text from the service is bounded and printable", "[opendeezer][parse]")
{
    const auto body = R"({"tracks":[{"id":"5","name":")" + std::string(400, 'x') + "\xC3\xA9" +
                      R"(","artistLine":"a\u0000b\tc","durationMs":-5}]})";
    const auto tracks = parseTracks(body);
    REQUIRE(tracks);
    REQUIRE(tracks->size() == 1);
    CHECK(tracks->front().title == std::string(240, 'x'));
    CHECK(tracks->front().artist == "abc");
    CHECK(tracks->front().durationMs == 0);
}

TEST_CASE("OpenDeezer session reply tells what the token may do", "[opendeezer][parse]")
{
    Profile profile;
    REQUIRE(parseSession(R"({"role":"integration","local":false,"tokenId":"9f2c",
        "label":"DJ Desktop","scopes":["library","stream"],"instanceId":"5c0e"})",
                         profile));
    CHECK(profile.label == "DJ Desktop");
    CHECK(profile.canBrowse);
    CHECK(profile.canStream);

    REQUIRE(parseSession(R"({"role":"integration","scopes":["control"]})", profile));
    CHECK(profile.canBrowse);
    CHECK_FALSE(profile.canStream);
    REQUIRE(parseSession(R"({"role":"integration","scopes":["stream"]})", profile));
    CHECK_FALSE(profile.canBrowse);
    CHECK(profile.canStream);
    CHECK_FALSE(parseSession(R"({"role":"host","local":true})", profile));
    CHECK_FALSE(parseSession("", profile));

    REQUIRE(parseAccount(R"({"loggedIn":true,"loggingIn":false,
        "account":{"userId":"1","name":"Kevin","premium":true},"loginError":""})",
                         profile));
    CHECK(profile.loggedIn);
    CHECK_FALSE(profile.loggingIn);
    CHECK(profile.account == "Kevin");
    REQUIRE(parseAccount(R"({"loggedIn":false,"loggingIn":true,"account":null})", profile));
    CHECK_FALSE(profile.loggedIn);
    CHECK(profile.loggingIn);
    CHECK_FALSE(parseAccount(R"({"account":{}})", profile));
}
} // namespace dj::opendeezer
