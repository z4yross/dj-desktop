#include "app/OpenDeezerSource.h"

#include "app/OpenDeezerHttp.h"
#include "app/OpenDeezerText.h"
#include "app/Text.h"

#include <algorithm>

namespace dj::app
{
namespace
{
using opendeezer::Failure;
constexpr double kNoticeMs = 6000.0;

auto text(const std::string &value) -> juce::String
{
    return juce::String::fromUTF8(value.c_str());
}

auto pathOf(const juce::File &file) -> std::filesystem::path
{
    const auto path = file.getFullPathName().toStdString();
    return std::u8string(path.begin(), path.end());
}

auto fileOf(const std::filesystem::path &path) -> juce::File
{
    const auto utf8 = path.u8string();
    const std::string bytes(utf8.begin(), utf8.end());
    return juce::File{juce::String::fromUTF8(bytes.c_str())};
}

auto defaultCache() -> juce::File
{
    return juce::File::getSpecialLocation(juce::File::tempDirectory)
        .getChildFile("DJ Desktop OpenDeezer");
}

auto prefix(audio::Deck deck) -> juce::String
{
    return deck == audio::Deck::a ? tr("Deezer → A · ") : tr("Deezer → B · ");
}

auto displayName(const opendeezer::Track &track) -> juce::String
{
    return track.artist.empty() ? text(track.title) : text(track.artist + " - " + track.title);
}
} // namespace

OpenDeezerSource::OpenDeezerSource(Session &target)
    : OpenDeezerSource(target, OpenDeezerSettings{OpenDeezerSettings::location()},
                       std::make_unique<OpenDeezerHttp>(), defaultCache())
{
}

OpenDeezerSource::OpenDeezerSource(Session &target, OpenDeezerSettings store,
                                   std::unique_ptr<opendeezer::Transport> transport,
                                   const juce::File &folder)
    : session(target), settings(std::move(store)), http(std::move(transport)),
      cache{opendeezer::TrackCache{pathOf(folder)}}, link(settings.load())
{
    // Files left by a session that did not close cleanly.
    cache.files.clear();
    check();
}

OpenDeezerSource::~OpenDeezerSource() = default;

auto OpenDeezerSource::connect(const juce::String &address, const juce::String &token)
    -> juce::String
{
    const auto base = opendeezer::normalizeBaseUrl(address.toStdString());
    if (!base)
        return openDeezerIssue(Failure::invalidAddress);
    const auto secret = token.trim().toStdString();
    if (!opendeezer::validToken(secret))
        return tr("El token no tiene el formato esperado. Empieza por odt_ y no lleva espacios.");
    link = {*base, secret};
    profile.reset();
    listing = {};
    ++listed;
    check();
    return settings.save(link) ? juce::String{}
                               : tr("Conexión activa. No se pudo guardar para la próxima vez.");
}

void OpenDeezerSource::submit(Query query)
{
    lookups.submit(
        [link = link, transport = http.get(), query = std::move(query)](std::stop_token stop) {
            return query(opendeezer::Client{link, *transport}, stop);
        });
}

void OpenDeezerSource::check()
{
    if (link.token.empty())
    {
        issue = Failure::tokenMissing;
        return;
    }
    issue = Failure::none;
    submit(
        [](const opendeezer::Client &client, std::stop_token stop)
        {
            auto result = client.probe(stop);
            return Lookup{result.failure, std::move(result.value), {}};
        });
}

void OpenDeezerSource::search(const juce::String &query)
{
    const auto words = query.trim();
    if (words.isEmpty())
        return;
    submit(
        [words](const opendeezer::Client &client, std::stop_token stop)
        {
            auto result = client.search(words.toStdString(), stop);
            return Lookup{result.failure,
                          {},
                          Page{Listing::search, words, std::move(result.value.tracks),
                               std::move(result.value.playlists)}};
        });
}

void OpenDeezerSource::showPlaylists()
{
    submit(
        [title = tr("Mis listas")](const opendeezer::Client &client, std::stop_token stop)
        {
            auto result = client.playlists(stop);
            return Lookup{
                result.failure, {}, Page{Listing::playlists, title, {}, std::move(result.value)}};
        });
}

void OpenDeezerSource::showPlaylist(const opendeezer::Playlist &playlist)
{
    submit(
        [id = playlist.id, name = text(playlist.name)](const opendeezer::Client &client,
                                                       std::stop_token stop)
        {
            auto result = client.playlistTracks(id, stop);
            return Lookup{
                result.failure, {}, Page{Listing::playlist, name, std::move(result.value), {}}};
        });
}

void OpenDeezerSource::showLiked()
{
    submit(
        [title = tr("Favoritas")](const opendeezer::Client &client, std::stop_token stop)
        {
            auto result = client.likedTracks(stop);
            return Lookup{
                result.failure, {}, Page{Listing::liked, title, std::move(result.value), {}}};
        });
}

auto OpenDeezerSource::blocked(audio::Deck deck) const -> juce::String
{
    // OpenDeezer's terms of use exclude recording its streams.
    if (session.recording().busy())
        return tr("Detén la grabación del máster para cargar pistas de OpenDeezer.");
    switch (session.browserLoadBlock(deck))
    {
    case BrowserLoadBlock::none:
        return {};
    case BrowserLoadBlock::playing:
        return tr("Pon el deck en pausa para cargar.");
    case BrowserLoadBlock::platterHeld:
        return tr("Suelta el plato para cargar.");
    case BrowserLoadBlock::sampleActive:
        return tr("Espera a que termine la muestra para cargar.");
    case BrowserLoadBlock::invalidDeck:
    case BrowserLoadBlock::pending:
        break;
    }
    return tr("Espera a que se aplique la orden anterior y vuelve a cargar.");
}

auto OpenDeezerSource::load(audio::Deck deck, const opendeezer::Track &track) -> bool
{
    const auto index = static_cast<std::size_t>(deck);
    if (index >= slots.size())
        return false;
    auto &slot = slots[index];
    if (const auto reason = blocked(deck); reason.isNotEmpty())
    {
        note(deck, reason);
        return false;
    }
    slot.name = displayName(track);
    slot.message.clear();
    slot.progress = std::make_shared<opendeezer::Progress>();
    slot.job.submit(
        [link = link, transport = http.get(), store = cache.files, track, progress = slot.progress,
         lane = static_cast<unsigned>(index)](std::stop_token stop)
        {
            auto result = opendeezer::Client{link, *transport}.download(track, store, lane, stop,
                                                                        progress.get());
            return Download{result.failure, std::move(result.value)};
        });
    return true;
}

void OpenDeezerSource::cancel(audio::Deck deck)
{
    const auto index = static_cast<std::size_t>(deck);
    if (index >= slots.size() || !slots[index].job.busy())
        return;
    slots[index].job.cancel();
    note(deck, openDeezerIssue(Failure::cancelled));
}

void OpenDeezerSource::note(audio::Deck deck, const juce::String &message)
{
    auto &slot = slots[static_cast<std::size_t>(deck)];
    slot.message = message;
    slot.messageAt = juce::Time::getMillisecondCounterHiRes();
}

void OpenDeezerSource::finish(audio::Deck deck, const Download &done)
{
    const auto &slot = slots[static_cast<std::size_t>(deck)];
    if (done.failure != Failure::none)
        return note(deck, openDeezerIssue(done.failure));
    // The deck may have started playing while the file arrived. The file stays cached.
    if (const auto reason = blocked(deck); reason.isNotEmpty())
        return note(deck, tr("Descarga lista. ") + reason);
    const auto file = fileOf(done.file);
    const auto generation = session.load(deck, file);
    if (generation == 0)
        return note(deck, tr("Carga no aceptada. Revisa el deck y vuelve a cargar."));
    if (onLoaded)
        onLoaded(deck, file, generation);
    note(deck, tr("Cargando ") + slot.name);
}

auto OpenDeezerSource::update() -> bool
{
    bool changed = false;
    if (auto done = lookups.take())
    {
        issue = done->failure;
        if (done->profile && issue == Failure::none)
            profile = std::move(done->profile);
        if (done->page && issue == Failure::none)
        {
            listing = std::move(*done->page);
            ++listed;
            // A listing only succeeds once OpenDeezer has its Deezer session.
            if (profile)
                profile->loggedIn = true;
        }
        changed = true;
    }
    for (const auto deck : {audio::Deck::a, audio::Deck::b})
    {
        if (auto done = slots[static_cast<std::size_t>(deck)].job.take())
        {
            finish(deck, *done);
            changed = true;
        }
    }
    return changed;
}

auto OpenDeezerSource::status() const -> juce::String
{
    if (issue != Failure::none)
        return openDeezerIssue(issue);
    if (!profile)
        return lookups.busy() ? tr("Comprobando la conexión…") : tr("Conectado a OpenDeezer.");
    if (profile->loggingIn && !profile->loggedIn)
        return tr("OpenDeezer está iniciando sesión. Inténtalo de nuevo en unos segundos.");
    return profile->account.empty() ? tr("Conectado a OpenDeezer.")
                                    : tr("Conectado a OpenDeezer · ") + text(profile->account);
}

auto OpenDeezerSource::downloading(audio::Deck deck) const -> bool
{
    const auto index = static_cast<std::size_t>(deck);
    return index < slots.size() && slots[index].job.busy();
}

auto OpenDeezerSource::transfer(audio::Deck deck) const -> juce::String
{
    const auto index = static_cast<std::size_t>(deck);
    if (index >= slots.size())
        return {};
    const auto &slot = slots[index];
    if (!slot.job.busy())
        return slot.message.isEmpty() ? juce::String{} : prefix(deck) + slot.message;
    const auto received = slot.progress ? slot.progress->received.load() : 0;
    const auto total = slot.progress ? slot.progress->total.load() : -1;
    auto line = prefix(deck) + tr("Descargando ") + slot.name;
    if (total > 0)
        line +=
            " · " + juce::String{std::clamp<std::int64_t>(received * 100 / total, 0, 100)} + " %";
    return line;
}

auto OpenDeezerSource::feedback() const -> juce::String
{
    const auto now = juce::Time::getMillisecondCounterHiRes();
    for (const auto deck : {audio::Deck::a, audio::Deck::b})
    {
        const auto &slot = slots[static_cast<std::size_t>(deck)];
        if (slot.job.busy() || (slot.message.isNotEmpty() && now - slot.messageAt < kNoticeMs))
            return transfer(deck);
    }
    return {};
}
} // namespace dj::app
