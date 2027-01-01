#include "features/library/TrackBrowser.h"

#include "app/OpenDeezerSource.h"
#include "app/Text.h"
#include "features/library/FolderScan.h"

#include <cmath>
#include <utility>

namespace dj::ui
{
namespace
{
constexpr auto kConfirmationMs = 600.0;

auto loadPrefix(audio::Deck deck) -> juce::String
{
    return deck == audio::Deck::a ? tr("Load 1 → A · ") : tr("Load 2 → B · ");
}

auto validTemporaryFile(const juce::File &file, const juce::File &folder) -> bool
{
    return file.existsAsFile() && !library::FolderScan::excluded(file) &&
           library::FolderScan::safeDirectory(folder);
}

auto blockMessage(app::BrowserLoadBlock block) -> juce::String
{
    using app::BrowserLoadBlock;
    switch (block)
    {
    case BrowserLoadBlock::none:
        return {};
    case BrowserLoadBlock::invalidDeck:
        return tr("Destino de carga no disponible.");
    case BrowserLoadBlock::platterHeld:
        return tr("Suelta el plato para cargar.");
    case BrowserLoadBlock::playing:
        return tr("Pon el deck en pausa para cargar.");
    case BrowserLoadBlock::sampleActive:
        return tr("Espera a que termine la muestra para cargar.");
    case BrowserLoadBlock::pending:
        return tr("Espera a que se aplique la orden anterior y pulsa Load de nuevo.");
    }
    return {};
}
} // namespace

auto TrackBrowser::loadSelectionIssue() const -> juce::String
{
    if (const auto issue = selectionIssue(); issue.isNotEmpty())
        return issue;
    if ((source.kind == Origin::temporary ? scanning : libraryModel.searching) || pendingRow >= 0 ||
        movingItem != 0 || query.text != search.getText().trim().toRawUTF8())
        return tr("Espera los resultados y pulsa Load de nuevo.");
    if (selectedDirectory() != juce::File{})
        return tr("Pulsa Browse para abrir la carpeta y elige una pista.");
    if (selectedTrack())
        return tr("Pista por revisar. Busca el archivo en su carpeta para cargarlo.");
    return tr("Elige una pista con Browse antes de cargar.");
}

auto TrackBrowser::loadFeedback() const -> juce::String
{
    const auto now = loadTime();
    if (loadConfirmation && matchingLoad(*loadConfirmation, selectedFile(), now))
        return loadPrefix(loadConfirmation->deck) + tr("Pulsa Load otra vez para reemplazar");
    constexpr double kFeedbackMs = 3500.0;
    if (now - loadMessageAt < kFeedbackMs)
        return loadMessage;
    return deezer ? deezer->feedback() : juce::String{};
}

auto TrackBrowser::loadTime() const -> double
{
    return loadClock ? loadClock() : juce::Time::getMillisecondCounterHiRes();
}

void TrackBrowser::cancelLoadConfirmation() { loadConfirmation.reset(); }

auto TrackBrowser::matchingLoad(const LoadConfirmation &prior, const juce::File &file,
                                double now) const -> bool
{
    const auto elapsed = now - prior.time;
    return elapsed >= 0 && elapsed <= kConfirmationMs && prior.file == file &&
           prior.source == source && prior.row == table.selectionKey() &&
           prior.generation == session.loadGeneration(prior.deck) &&
           prior.activity == session.activity(prior.deck);
}

void TrackBrowser::validateLoadConfirmation(const juce::File &file)
{
    if (loadConfirmation && (!matchingLoad(*loadConfirmation, file, loadTime()) ||
                             !session.canReplacePlaying(loadConfirmation->deck)))
        cancelLoadConfirmation();
}

auto TrackBrowser::confirmPlayingLoad(LoadConfirmation current, const LoadConfirmation *prior)
    -> bool
{
    const auto now = loadTime();
    const auto lag = now - current.time;
    if (!std::isfinite(lag) || current.time < 0 || lag < 0 || lag > kConfirmationMs ||
        (prior && current.time < prior->time))
        return false;
    if (prior && prior->input == current.input && prior->deck == current.deck &&
        matchingLoad(*prior, current.file, now))
        return true;
    loadConfirmation = std::move(current);
    return false;
}

void TrackBrowser::loadStatus(audio::Deck deck, const juce::String &message)
{
    loadMessage = loadPrefix(deck) + message;
    loadMessageAt = loadTime();
}

void TrackBrowser::load(audio::Deck deck) { loadSelected(deck, LoadInput::protectedLoad); }

void TrackBrowser::loadFromController(audio::Deck deck, std::optional<double> receivedMs)
{
    loadSelected(deck, LoadInput::controller, receivedMs);
}

void TrackBrowser::loadSelected(audio::Deck deck, LoadInput input, std::optional<double> receivedMs)
{
    const auto armed = std::exchange(loadConfirmation, std::nullopt);
    const auto index = static_cast<std::size_t>(deck);
    if (index < history.size() && history[index].replacingPlaying)
        return;
    feedbackDeck.reset();
    const auto show = [this, deck](const juce::String &message) { loadStatus(deck, message); };
    // Shift + Browse previews sources. Load can return to the highlighted
    // file when the current source is still previewed and the selection agrees.
    const auto prior = sourceSelection;
    const bool returning = sourceCursor && *sourceCursor == source && prior != juce::File{};
    if (returning)
        leaveSources();
    const auto file = selectedFile();
    if (file == juce::File{} || selectedProtected() || (returning && file != prior))
        return show(loadSelectionIssue());
    const auto block = session.browserLoadBlock(deck);
    const auto replacePlaying = input != LoadInput::protectedLoad &&
                                block == app::BrowserLoadBlock::playing &&
                                session.canReplacePlaying(deck);
    if (block != app::BrowserLoadBlock::none && !replacePlaying)
        return show(blockMessage(block));
    if (source.kind == Origin::temporary && !validTemporaryFile(file, file.getParentDirectory()))
    {
        openLocation(activeFolder, file, analysisFile != juce::File{});
        return show(tr("Archivo no disponible. Vuelve a elegir una pista."));
    }
    if (replacePlaying)
    {
        LoadConfirmation current{deck,
                                 input,
                                 file,
                                 source,
                                 table.selectionKey(),
                                 session.loadGeneration(deck),
                                 session.activity(deck),
                                 receivedMs.value_or(loadTime())};
        if (!confirmPlayingLoad(std::move(current), armed ? &*armed : nullptr))
        {
            loadMessage.clear();
            return;
        }
    }
    if (const auto generation = requestLoad(deck, file, selectedTrack(), replacePlaying))
    {
        feedbackDeck = deck;
        feedbackGeneration = generation;
        show(tr("Cargando ") + file.getFileName());
    }
    else
        show(tr("Carga no aceptada. Revisa el deck y vuelve a pulsar Load."));
}

void TrackBrowser::previous(audio::Deck deck)
{
    cancelLoadConfirmation();
    const auto index = static_cast<std::size_t>(deck);
    if (index < history.size())
        requestLoad(deck, history[index].prior);
}

auto TrackBrowser::requestLoad(audio::Deck deck, juce::File file, const library::Track *expected,
                               bool replacePlaying) -> std::uint64_t
{
    const auto index = static_cast<std::size_t>(deck);
    const auto *cached = folderTrack(file);
    if (index >= history.size() || file == juce::File{} ||
        (expected && expected->status == library::Status::protectedContent) ||
        (cached && cached->status == library::Status::protectedContent) ||
        (!replacePlaying && !session.canLoadFromBrowser(deck)))
        return 0;
    if (!expected || !expected->analysis)
    {
        if (cached && cached->status == library::Status::available && cached->analysis &&
            (!expected || library::sameSource(*cached, *expected)))
            expected = cached;
    }
    auto metadata = expected ? std::optional{*expected} : std::nullopt;
    const auto generation = replacePlaying ? session.replacePlaying(deck, file, std::move(metadata))
                                           : session.load(deck, file, std::move(metadata));
    if (generation)
    {
        noteManualLoad(deck, file, generation);
        history[index].catalogLoad = expected != nullptr && expected->id != 0;
        history[index].replacingPlaying = replacePlaying;
    }
    return generation;
}

void TrackBrowser::noteManualLoad(audio::Deck deck, const juce::File &file,
                                  std::uint64_t generation)
{
    const auto index = static_cast<std::size_t>(deck);
    if (index >= history.size() || generation == 0 || file == juce::File{})
        return;
    auto &target = history[index];
    target.pending = file;
    target.pendingGeneration = generation;
    target.canReplace = false;
    target.canConfirm = false;
    target.catalogLoad = false;
    target.replacingPlaying = false;
    updateFooter();
}

auto TrackBrowser::finishPendingLoad(audio::Deck id, const app::ViewState &view, bool confirmed)
    -> bool
{
    const auto i = static_cast<std::size_t>(id);
    auto &deck = history[i];
    const auto &state = view.engine.decks[i];
    const auto &track = view.tracks[i];
    if (deck.pendingGeneration == 0)
        return false;
    const auto sameLoad = track.generation == deck.pendingGeneration;
    juce::String error;
    if (deck.replacingPlaying)
    {
        auto receipt = session.replacementReceipt(id);
        if (receipt.generation != deck.pendingGeneration)
            return false;
        error = std::move(receipt.error);
    }
    else if (sameLoad)
    {
        if (state.commandPending || track.loading)
            return false;
        error = track.error;
    }
    const auto success = sameLoad && confirmed && deck.loaded == deck.pending && error.isEmpty();
    if (feedbackDeck == id && feedbackGeneration == deck.pendingGeneration)
    {
        if (success)
            loadStatus(id, deck.pending.getFileName() + (state.state == audio::State::playing
                                                             ? tr(" en reproducción")
                                                             : tr(" lista en pausa")));
        else if (error.isNotEmpty())
            loadStatus(id, error);
        feedbackDeck.reset();
    }
    if (deck.catalogLoad && error.isNotEmpty())
        libraryModel.refresh();
    const auto changed = success && deck.pending != deck.current;
    if (changed)
        deck.prior = std::exchange(deck.current, deck.pending);
    deck.catalogLoad = deck.replacingPlaying = false;
    deck.pending = juce::File{};
    deck.pendingGeneration = 0;
    return changed;
}

void TrackBrowser::updateHistory(const app::ViewState &view)
{
    bool changed = false;
    for (const auto id : {audio::Deck::a, audio::Deck::b})
    {
        const auto i = static_cast<std::size_t>(id);
        auto &deck = history[i];
        const auto &state = view.engine.decks[i];
        const auto &track = view.tracks[i];
        deck.canReplace = session.canLoadFromBrowser(id);
        deck.canConfirm = !deck.canReplace && session.canReplacePlaying(id);
        const auto confirmed = state.state != audio::State::empty &&
                               track.generation == state.loadGeneration && track.error.isEmpty() &&
                               !track.loading;
        const auto loaded = confirmed ? track.file : juce::File{};
        if (loaded != deck.loaded)
        {
            deck.loaded = loaded;
            changed = true;
        }
        changed = finishPendingLoad(id, view, confirmed) || changed;
    }
    if (changed)
        rebuildList();
}
} // namespace dj::ui
