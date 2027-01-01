#pragma once
#include "app/OpenDeezerJobs.h"
#include "app/OpenDeezerSettings.h"
#include "app/Session.h"
#include "infrastructure/opendeezer/Client.h"

#include <array>
#include <memory>

namespace dj::app
{
// Catalogue of a local OpenDeezer as a source of tracks for the decks. Message thread only:
// requests run on workers and update() applies their results. A finished download is loaded
// through Session::load like any local file.
class OpenDeezerSource final
{
  public:
    enum class Listing
    {
        none,
        search,
        playlists,
        playlist,
        liked
    };
    struct Page
    {
        Listing kind{Listing::none};
        juce::String title;
        std::vector<opendeezer::Track> tracks;
        std::vector<opendeezer::Playlist> playlists;
    };
    using Loaded = std::function<void(audio::Deck, const juce::File &, std::uint64_t)>;

    explicit OpenDeezerSource(Session &session);
    OpenDeezerSource(Session &session, OpenDeezerSettings settings,
                     std::unique_ptr<opendeezer::Transport> transport, const juce::File &cache);
    ~OpenDeezerSource();
    OpenDeezerSource(const OpenDeezerSource &) = delete;
    auto operator=(const OpenDeezerSource &) -> OpenDeezerSource & = delete;

    [[nodiscard]] auto connection() const -> const opendeezer::Connection & { return link; }
    // Saves the address and token, then checks them. Empty when accepted.
    auto connect(const juce::String &address, const juce::String &token) -> juce::String;
    void check();
    void search(const juce::String &text);
    void showPlaylists();
    void showPlaylist(const opendeezer::Playlist &playlist);
    void showLiked();
    // Downloads the track, or reuses its cached file, and loads it on a paused deck.
    auto load(audio::Deck deck, const opendeezer::Track &track) -> bool;
    void cancel(audio::Deck deck);
    // Applies finished work. True when the visible state changed.
    auto update() -> bool;

    [[nodiscard]] auto page() const -> const Page & { return listing; }
    // Changes whenever page() holds a different listing.
    [[nodiscard]] auto revision() const -> std::uint64_t { return listed; }
    [[nodiscard]] auto looking() const -> bool { return lookups.busy(); }
    [[nodiscard]] auto status() const -> juce::String;
    [[nodiscard]] auto downloading(audio::Deck deck) const -> bool;
    [[nodiscard]] auto transfer(audio::Deck deck) const -> juce::String;
    // Short notice for the cabin footer while a transfer runs or has just ended.
    [[nodiscard]] auto feedback() const -> juce::String;
    Loaded onLoaded;

  private:
    struct Lookup
    {
        opendeezer::Failure failure{opendeezer::Failure::none};
        std::optional<opendeezer::Profile> profile;
        std::optional<Page> page;
    };
    struct Download
    {
        opendeezer::Failure failure{opendeezer::Failure::none};
        std::filesystem::path file;
    };
    struct Slot
    {
        LatestJob<Download> job;
        std::shared_ptr<opendeezer::Progress> progress;
        juce::String name, message;
        double messageAt{};
    };
    using Query = std::function<Lookup(const opendeezer::Client &, std::stop_token)>;
    void submit(Query query);
    void finish(audio::Deck deck, const Download &done);
    void note(audio::Deck deck, const juce::String &message);
    [[nodiscard]] auto blocked(audio::Deck deck) const -> juce::String;

    Session &session;
    OpenDeezerSettings settings;
    std::unique_ptr<opendeezer::Transport> http;
    // Declared before the workers: the files go away after the last transfer has stopped.
    struct SessionCache
    {
        opendeezer::TrackCache files;
        ~SessionCache() { files.clear(); }
    } cache;
    opendeezer::Connection link;
    opendeezer::Failure issue{opendeezer::Failure::none};
    std::optional<opendeezer::Profile> profile;
    Page listing;
    std::uint64_t listed{};
    LatestJob<Lookup> lookups;
    std::array<Slot, audio::kDeckCount> slots;
};
} // namespace dj::app
