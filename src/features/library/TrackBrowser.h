#pragma once

#include "app/Library.h"
#include "features/library/BrowserSources.h"
#include "features/library/BrowserTable.h"
#include "features/library/FolderAnalysis.h"

namespace dj::library
{
class FolderScan;
}
namespace dj::app
{
class OpenDeezerSource;
}

namespace dj::ui
{
class TrackBrowser final : public juce::Component, public juce::FileDragAndDropTarget
{
  public:
    using LoadClock = std::function<double()>;
    explicit TrackBrowser(app::Session &, std::filesystem::path database = {},
                          LoadClock clock = {});
    ~TrackBrowser() override;

    auto library() -> library::Library & { return libraryModel; }
    void browse(int delta);
    void pressBrowse(bool shifted = false);
    void focusSearch();
    void setDocked(bool);
    [[nodiscard]] auto selectionIssue() const -> juce::String;
    [[nodiscard]] auto loadFeedback() const -> juce::String;
    void restoreDock() { setExpanded(false); }
    auto trackDrag(audio::Deck, const juce::DragAndDropTarget::SourceDetails &, bool drop) -> bool;
    void load(audio::Deck);
    void loadFromController(audio::Deck, std::optional<double> receivedMs = {});
    void cancelLoadConfirmation();
    void show(const app::ViewState &);
    void openFolder(const juce::File &);
    auto isInterestedInFileDrag(const juce::StringArray &) -> bool override;
    void filesDropped(const juce::StringArray &, int, int) override;
    void previous(audio::Deck);
    void noteManualLoad(audio::Deck, const juce::File &, std::uint64_t generation);
    [[nodiscard]] auto expanded() const -> bool { return isExpanded; }
    std::function<void()> onLayout;

    void paint(juce::Graphics &) override;
    void resized() override;
    auto keyPressed(const juce::KeyPress &) -> bool override;

  private:
    struct History
    {
        juce::File current, prior, pending, loaded;
        std::uint64_t pendingGeneration{};
        bool canReplace{}, canConfirm{}, catalogLoad{}, replacingPlaying{};
    };
    enum class Origin
    {
        temporary,
        catalog,
        favorites,
        upNext,
        issues,
        history,
        smart,
        playlist,
        folder,
        heading
    };
    struct Source
    {
        Origin kind{Origin::catalog};
        library::Id id{};
        std::string folder;
        bool operator==(const Source &) const = default;
    };
    enum class LoadInput
    {
        protectedLoad,
        controller,
        button
    };
    struct LoadConfirmation
    {
        audio::Deck deck;
        LoadInput input;
        juce::File file;
        Source source;
        library::Id row{};
        std::uint64_t generation{}, activity{};
        double time{};
    };
    struct TrackDrag
    {
        library::Track track;
        Source source;
        juce::File file;
        std::array<std::uint64_t, audio::kDeckCount> generations{}, activities{};
        juce::String token;
    };
    class SearchBox final : public juce::TextEditor
    {
      public:
        std::function<void()> onNext;
        auto keyPressed(const juce::KeyPress &) -> bool override;
    };

    void configureControls();
    void updatePage(const app::ViewState &);
    auto followSelection() -> bool;
    void sortFolderRows(std::vector<BrowserRow> &);
    void sortRows(library::Sort, bool descending);
    auto makeRow(const juce::File &, const library::Track *, std::int64_t key) const -> BrowserRow;
    void loadStatus(audio::Deck, const juce::String &);
    void chooseFolder();
    void chooseFiles();
    void openPicker(juce::String title, const juce::File &start, int flags, juce::String pattern,
                    std::function<void(std::vector<juce::File>)> selected);
    auto browseSources(int delta) -> bool;
    void toggleBrowseSources();
    void enterSource();
    void leaveSources();
    void openLocation(const juce::File &, const juce::File &, bool singleFile = false);
    void openItems(std::vector<juce::File>);
    void beginPreview();
    void searchPreview();
    auto batchRoot() const -> bool { return multiple && activeFolder == juce::File{}; }
    auto canGoUp() const -> bool
    {
        return !batchRoot() && (multiple || activeFolder != rootFolder);
    }
    auto selectedItems() const -> library::ImportSelection;
    void confirmBatch(library::ImportSelection, const juce::String &);
    auto folderProgress() const -> juce::String;
    auto folderProgressDetail() const -> juce::String;
    auto recentLibraryNotice() -> bool;
    auto folderTrack(const juce::File &) const -> const library::Track *;
    auto selectedDirectory() const -> juce::File;
    auto enterDirectory() -> bool;
    void rebuildFolder(bool preserve);
    auto deckMarkers(const juce::File &) const -> juce::String;
    void changeSource(int);
    void rebuildSources();
    void rebuildList(bool preserve = true);
    void searchPage(bool reset = true);
    void page(int delta);
    void movePlaylist(int delta);
    auto resolveMove() -> int;
    void updateFooter();
    void updateHistory(const app::ViewState &);
    auto finishPendingLoad(audio::Deck, const app::ViewState &, bool confirmed) -> bool;
    void loadSelected(audio::Deck, LoadInput, std::optional<double> receivedMs = {});
    auto loadTime() const -> double;
    void validateLoadConfirmation(const juce::File &);
    auto confirmPlayingLoad(LoadConfirmation, const LoadConfirmation *prior) -> bool;
    auto matchingLoad(const LoadConfirmation &, const juce::File &, double now) const -> bool;
    auto requestLoad(audio::Deck, juce::File, const library::Track *expected = nullptr,
                     bool replacePlaying = false) -> std::uint64_t;
    auto beginTrackDrag(int row) -> juce::var;
    auto dragSourceMatches() const -> bool;
    void resizedDocked();
    void setExpanded(bool);
    void updateToggle();
    void actionsMenu();
    [[nodiscard]] auto canSuggest(audio::Deck) const -> bool;
    void suggestNext(audio::Deck);
    void applySuggestion();
    void clearSuggestion();
    [[nodiscard]] auto suggestionNotice(bool compact = false) const -> juce::String;
    void runBrowserAction(int);
    void filterMenu();
    void editSmartList(bool existing);
    void eraseSmartList();
    void updatePreparation();
    void historyMenu();
    void toggleHistory();
    void chooseHistory(library::Id);
    void confirmHistoryRemoval();
    [[nodiscard]] auto historyTitle(bool includeLabel) const -> juce::String;
    void genreMenu();
    struct TrackMenuTarget
    {
        Source origin;
        juce::File file;
        library::Id id{}, item{}, revision{};
        std::string identity;
        std::int64_t size{}, modified{};
        int row{};
        std::uint64_t selectionEpoch{};
        bool operator==(const TrackMenuTarget &) const = default;
    };
    void trackMenu(juce::Component *anchor = nullptr, juce::Rectangle<int> area = {});
    [[nodiscard]] auto trackMenuRecord(const juce::File &) const -> const library::Track *;
    [[nodiscard]] auto trackMenuTarget() const -> std::optional<TrackMenuTarget>;
    [[nodiscard]] auto canReanalyze(const TrackMenuTarget &, const library::Track *) const -> bool;
    void chooseTrackAction(const TrackMenuTarget &, int choice);
    [[nodiscard]] auto canEnqueue(const TrackMenuTarget &, const library::Track *) const -> bool;
    void applyQueueReceipt();
    void chooseQueueAction(const TrackMenuTarget &, bool enqueue);
    void manageSource();
    void addToList();
    void locateTrack();
    void namePlaylist(bool rename);
    void confirmImport(bool all);
    void sessionMenu();
    void showOpenDeezer();
    void reviewSession(bool restore);

    [[nodiscard]] auto selectedFile() const -> juce::File;
    [[nodiscard]] auto selectedProtected() const -> bool;
    [[nodiscard]] auto loadSelectionIssue() const -> juce::String;
    [[nodiscard]] auto selectedTrack() const -> const library::Track *;
    [[nodiscard]] auto sourceTitle() const -> juce::String;

    app::Session &session;
    library::Library libraryModel;
    CabinLookAndFeel look;
    std::unique_ptr<library::FolderScan> scan;
    library::FolderAnalysis folderAnalysis;
    std::unique_ptr<juce::FileChooser> chooser;
    std::function<void(std::vector<juce::File>)> pickerAction;
    std::vector<juce::File> pickedFiles;
    juce::File sourceSelection;
    std::optional<Source> sourceCursor;
    juce::File rootFolder, activeFolder, preferred;
    juce::File analysisFile;
    library::ImportSelection batch;
    bool multiple{}, discovering{};
    int skippedEntries{};
    std::vector<juce::File> folders, visibleFolders;
    std::vector<juce::File> tracks, visible;
    std::array<History, audio::kDeckCount> history{};
    std::vector<Source> origins;
    Source source;
    library::Query query;
    TrackDrag drag;
    BrowserSources sources;
    BrowserTable table;
    juce::Label selection, count, heading, notice, empty, reanalysisLabel;
    juce::Rectangle<int> reanalysisBar;
    void layoutReanalysis(juce::Rectangle<int> &area);
    void updateReanalysis();
    [[nodiscard]] auto analysisBusy() const -> bool;
    void paintReanalysis(juce::Graphics &);
    LoadClock loadClock;
    std::optional<LoadConfirmation> loadConfirmation;
    juce::String loadMessage;
    juce::String seenLibraryNotice;
    double loadMessageAt{};
    double libraryNoticeUntil{};
    std::optional<audio::Deck> feedbackDeck;
    std::uint64_t feedbackGeneration{};
    SearchBox search;
    CabinButton folder, toggle, loadA, loadB, clearSearch, filters, manage, options, locate, append,
        favorite, up, down, previousPage, nextPage, savedSession;
    SafePointer<juce::DialogWindow> smartDialog;
    std::uint64_t smartErase{}, historyErase{};
    library::Id historySelection{}, seenHistorySession{};
    CabinButton historySelect{""}, historyToggle{""};
    bool ordering{}, docked{}, isExpanded{}, scanning{}, limited{}, unavailable{};
    int pendingRow{-1};
    bool updatingRows{}, wideNotice{};
    std::uint64_t selectionEpoch{}, seenQueueReceipt{};
    struct QueueRemoval
    {
        std::uint64_t ticket{}, epoch{};
        library::Id item{};
        int index{};
    };
    std::optional<QueueRemoval> queueRemoval;
    bool showingTemporaryResult{};
    std::uint64_t displayedSuggestion{};
    library::Id movingItem{};
    int moveOrigin{};
    // Created on first use. The window is declared last so it closes before its source.
    std::unique_ptr<app::OpenDeezerSource> deezer;
    std::unique_ptr<juce::DialogWindow> deezerWindow;
};
} // namespace dj::ui
