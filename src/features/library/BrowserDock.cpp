#include "features/library/TrackBrowser.h"

#include "app/Text.h"
#include "features/library/BrowserDialog.h"
#include "infrastructure/MediaInfo.h"

#include <algorithm>

namespace dj::ui
{
namespace
{
void dockButton(juce::Rectangle<int> &row, juce::Component &control, int width,
                bool fromRight = false)
{
    if (control.isVisible())
        control.setBounds(fromRight ? row.removeFromRight(width) : row.removeFromLeft(width));
}
} // namespace

void TrackBrowser::setDocked(bool enabled)
{
    docked = enabled;
    sources.setDocked(enabled);
    table.setDocked(enabled);
    options.setTitle(docked ? tr("Acciones de biblioteca")
                            : tr("Acciones de la pista seleccionada"));
    updateToggle();
    updateFooter();
    resized();
}

void TrackBrowser::pressBrowse(bool shifted)
{
    if (shifted)
        return toggleBrowseSources();
    if (sourceCursor)
        return enterSource();
    if (enterDirectory())
        return;
    if (!docked)
        setExpanded(!expanded());
    else if (table.isShowing())
        table.focusSelection();
    else if (search.isShowing())
        search.grabKeyboardFocus();
}

auto TrackBrowser::keyPressed(const juce::KeyPress &key) -> bool
{
    if (key.getModifiers().isCommandDown() &&
        (key.getTextCharacter() == 'f' || key.getTextCharacter() == 'F'))
    {
        focusSearch();
        return true;
    }
    if (key.isKeyCode(juce::KeyPress::escapeKey) && !table.marks().empty())
    {
        table.clearMarks();
        return true;
    }
    if (docked && expanded() && key.isKeyCode(juce::KeyPress::escapeKey))
    {
        setExpanded(false);
        if (toggle.isShowing())
            toggle.grabKeyboardFocus();
        return true;
    }
    return false;
}

void TrackBrowser::focusSearch()
{
    leaveSources();
    updateFooter();
    if (!docked)
        setExpanded(true);
    if (search.isShowing())
        search.grabKeyboardFocus();
}

void TrackBrowser::updateToggle()
{
    const auto title = docked       ? expanded() ? tr("Restaurar cabina") : tr("Ampliar biblioteca")
                             : expanded() ? tr("Plegar biblioteca")
                                    : tr("Ver biblioteca");
    toggle.setButtonText(docked       ? expanded() ? tr("↙") : tr("⛶")
                               : expanded() ? tr("Plegar")
                                      : tr("Ver lista"));
    toggle.setTitle(title);
    toggle.setTooltip(title);
}

void TrackBrowser::resizedDocked()
{
    auto area = getLocalBounds();
    layoutReanalysis(area);
    const auto width = area.getWidth();
    const auto compact = width < 1100;
    const auto wide = width >= 1550;
    const auto sidebarWidth = std::clamp(width * 17 / 100, 168, 310);
    const auto edge = compact ? 7 : wide ? 16 : 10;
    const auto toolbarHeight = compact ? 38 : wide ? 46 : 41;
    auto toolbar = area.removeFromTop(toolbarHeight).reduced(edge, 4);
    const auto sourceBounds = toolbar.removeFromLeft(sidebarWidth - edge);
    heading.setBounds(sourceBounds);
    historySelect.setBounds(sourceBounds.reduced(3, 0));
    savedSession.setVisible(!compact && source.kind != Origin::history);
    dockButton(toolbar, toggle, 36, true);
    dockButton(toolbar, loadB, compact ? 70 : 82, true);
    dockButton(toolbar, loadA, compact ? 70 : 82, true);
    search.setBounds(toolbar.removeFromLeft(std::clamp(width * 21 / 100, 80, 500)).reduced(2, 1));
    dockButton(toolbar, clearSearch, 63);
    dockButton(toolbar, filters, 82);
    dockButton(toolbar, options, 92);
    dockButton(toolbar, savedSession, 123);
    dockButton(toolbar, historyToggle, 157);
    dockButton(toolbar, manage, 128);

    if (expanded())
    {
        auto actions = area.removeFromBottom(40).reduced(edge, 2);
        dockButton(actions, folder, 94);
        dockButton(actions, locate, 104);
        dockButton(actions, favorite, 110);
        dockButton(actions, append, 123);
        dockButton(actions, up, 55);
        dockButton(actions, down, 55);
        selection.setBounds(actions.reduced(8, 0));
    }

    if (notice.isVisible() && wideNotice)
        notice.setBounds(area.removeFromBottom(22).reduced(edge, 0));
    auto sidebar = area.removeFromLeft(sidebarWidth);
    if (previousPage.isVisible())
    {
        auto pagination = sidebar.removeFromBottom(26).reduced(3, 0);
        dockButton(pagination, previousPage, pagination.getWidth() / 2);
        dockButton(pagination, nextPage, pagination.getWidth());
    }
    if (notice.isVisible() && !wideNotice)
        notice.setBounds(sidebar.removeFromBottom(22).reduced(8, 0));
    sources.setBounds(sidebar);
    table.setBounds(area);
    empty.setBounds(area.reduced(8, 0));
    repaint();
}

void TrackBrowser::chooseFiles()
{
    constexpr int flags = juce::FileBrowserComponent::openMode |
                          juce::FileBrowserComponent::canSelectFiles |
                          juce::FileBrowserComponent::canSelectMultipleItems;
    const SafePointer<TrackBrowser> safe{this};
    openPicker(tr("Elige pistas para guardar"), activeFolder, flags, "*.wav;*.mp3;*.m4a",
               [safe](std::vector<juce::File> files)
               {
                   if (!safe)
                       return;
                   const auto total = juce::String{static_cast<int>(files.size())};
                   browserDialog::confirm(
                       *safe, tr("Guardar archivos elegidos"),
                       total + tr(" pistas seleccionadas. Se guardarán referencias locales."),
                       tr("Guardar referencias"),
                       [safe, files = std::move(files)]
                       {
                           if (safe)
                               safe->libraryModel.add(files);
                       });
               });
}

void TrackBrowser::genreMenu()
{
    const auto genres = libraryModel.sources.genres;
    juce::PopupMenu menu;
    menu.addItem(1, tr("Todos los géneros"), true, query.genre.empty());
    for (std::size_t i = 0; i < genres.size(); ++i)
        menu.addItem(static_cast<int>(i) + 2, juce::String::fromUTF8(genres[i].c_str()), true,
                     genres[i] == query.genre);
    menu.showMenuAsync(juce::PopupMenu::Options{}.withTargetComponent(filters),
                       [safe = SafePointer<TrackBrowser>{this}, genres, origin = source](int choice)
                       {
                           if (!safe || choice < 1 || safe->source != origin)
                               return;
                           safe->query.genre =
                               choice == 1 ? std::string{}
                                           : genres.at(static_cast<std::size_t>(choice - 2));
                           safe->searchPage();
                       });
}

void TrackBrowser::actionsMenu()
{
    juce::PopupMenu menu;
    menu.addItem(1, tr("Carpetas…"));
    menu.addItem(19, tr("Abrir pistas…"));
    menu.addItem(25, tr("OpenDeezer…"));
    if (source.kind == Origin::temporary && multiple && !batchRoot())
        menu.addItem(20, tr("Guardar lote completo…"),
                     libraryModel.ready && !libraryModel.importing);
    menu.addItem(2, tr("Guardar archivos elegidos…"),
                 libraryModel.ready && !libraryModel.importing);
    menu.addItem(3, tr("Nueva lista…"), libraryModel.ready);
    menu.addItem(13, tr("Ganancia automática al cargar"), true, session.automaticGain());
    if (source.kind == Origin::history)
        menu.addItem(24, tr("Borrar este historial…"), historySelection != 0 && !historyErase);
    const bool canReanalyze = libraryModel.ready && !libraryModel.importing && !analysisBusy() &&
                              libraryModel.sources.total > 0;
    menu.addItem(14, tr("Reanalizar pistas sin BPM o tono"), canReanalyze);
    menu.addItem(16, tr("Reanalizar toda la biblioteca"), canReanalyze);
    menu.addItem(17, tr("Sugerir siguiente con A"), canSuggest(audio::Deck::a));
    menu.addItem(18, tr("Sugerir siguiente con B"), canSuggest(audio::Deck::b));
    if (query.playlist && (query.playlistSort || query.descending))
        menu.addItem(15, tr("Restaurar orden de la lista"));
    const auto preparing = libraryModel.importing || analysisBusy();
    if (source.kind != Origin::upNext || preparing)
        menu.addItem(4, manage.getButtonText(),
                     manage.isEnabled() && (source.kind == Origin::playlist ||
                                            source.kind == Origin::temporary || preparing));
    if (!savedSession.isVisible())
        menu.addItem(5, savedSession.getButtonText(), libraryModel.ready);
    menu.addSeparator();

    const auto *track = selectedTrack();
    const auto canLocate = track && !selectedProtected() &&
                           track->status != library::Status::available &&
                           track->status != library::Status::pending;
    menu.addItem(6, tr("Limpiar búsqueda"), search.getText().isNotEmpty());
    menu.addItem(7, favorite.getButtonText(), track && !canLocate);
    menu.addItem(8, tr("Localizar…"), canLocate);
    menu.addItem(9, append.getButtonText(), append.isEnabled() && !canLocate);
    menu.addItem(10, tr("Gestionar pista…"),
                 track || (source.kind == Origin::temporary && selectedFile() != juce::File{}));
    if (track && track->item)
    {
        menu.addItem(11, tr("Subir"), up.isEnabled());
        menu.addItem(12, tr("Bajar"), down.isEnabled());
    }
    menu.showMenuAsync(
        juce::PopupMenu::Options{}.withTargetComponent(options),
        [safe = SafePointer<TrackBrowser>{this}, origin = source, preparing, row = table.selected(),
         id = track ? track->id : 0, item = track ? track->item : 0,
         file = selectedFile()](int choice)
        {
            if (!safe || choice == 0)
                return;
            if (choice == 19)
                return safe->openPicker(tr("Elige una o varias pistas"), safe->activeFolder,
                                        juce::FileBrowserComponent::openMode |
                                            juce::FileBrowserComponent::canSelectFiles |
                                            juce::FileBrowserComponent::canSelectMultipleItems,
                                        "*.wav;*.mp3;*.m4a",
                                        [safe](std::vector<juce::File> files)
                                        {
                                            if (safe)
                                                safe->openItems(std::move(files));
                                        });
            if (choice == 25)
                return safe->showOpenDeezer();
            if (choice == 20 && origin == safe->source && safe->multiple)
                return safe->confirmBatch(safe->batch, tr("Guardar lote completo"));
            if (choice == 24 && origin == safe->source)
                return safe->confirmHistoryRemoval();
            if (choice == 13)
                return safe->session.setAutomaticGain(!safe->session.automaticGain());
            if (choice == 14)
                return safe->libraryModel.retryIncomplete();
            if (choice == 16)
                return safe->libraryModel.reanalyzeAll();
            if ((choice == 17 || choice == 18) && safe->source == origin)
                return safe->suggestNext(choice == 17 ? audio::Deck::a : audio::Deck::b);
            if (choice == 15 && safe->source == origin)
                return safe->sortRows(library::Sort::added, false);
            if (choice == 4 && preparing != (safe->libraryModel.importing || safe->analysisBusy()))
                return;
            if (choice < 7 && (choice != 4 || safe->source == origin))
                return safe->runBrowserAction(choice);
            const auto *current = safe->selectedTrack();
            if (safe->source == origin && safe->table.selected() == row &&
                (current ? current->id : 0) == id && (current ? current->item : 0) == item &&
                safe->selectedFile() == file)
                safe->runBrowserAction(choice);
        });
}

void TrackBrowser::runBrowserAction(int choice)
{
    switch (choice)
    {
    case 1:
        return chooseFolder();
    case 2:
        return chooseFiles();
    case 3:
        return namePlaylist(false);
    case 4:
        return manageSource();
    case 5:
        return sessionMenu();
    case 6:
        return clearSearch.onClick();
    case 7:
        return favorite.onClick();
    case 8:
        return locateTrack();
    case 9:
        return addToList();
    case 10:
        return trackMenu();
    case 11:
        return movePlaylist(-1);
    case 12:
        return movePlaylist(1);
    default:
        break;
    }
}

auto TrackBrowser::beginTrackDrag(int row) -> juce::var
{
    if (row != table.selected() || selectedProtected())
        return {};
    const auto file = selectedFile();
    if (file == juce::File{})
        return {};
    const auto *track = selectedTrack();
    auto value = track ? *track : library::inspect(file.getFullPathName().toStdString(), false);
    if (value.identity.empty() || value.status != library::Status::available)
        return {};
    drag = {.track = std::move(value),
            .source = source,
            .file = file,
            .token = juce::Uuid{}.toString()};
    for (const auto deck : {audio::Deck::a, audio::Deck::b})
    {
        const auto i = static_cast<std::size_t>(deck);
        drag.generations[i] = session.loadGeneration(deck);
        drag.activities[i] = session.activity(deck);
    }
    return drag.token;
}

auto TrackBrowser::dragSourceMatches() const -> bool
{
    if (sourceCursor || drag.source != source || query.text != search.getText().trim().toRawUTF8())
        return false;
    if (source.kind == Origin::temporary)
        return std::ranges::find(visible, drag.file) != visible.end();
    if (libraryModel.searching)
        return false;
    return std::ranges::any_of(libraryModel.page.rows,
                               [expected = &drag.track](const auto &current)
                               {
                                   return current.id == expected->id &&
                                          current.item == expected->item &&
                                          current.revision == expected->revision &&
                                          current.path == expected->path &&
                                          current.status == library::Status::available &&
                                          library::sameSource(current, *expected);
                               });
}

auto TrackBrowser::trackDrag(audio::Deck deck,
                             const juce::DragAndDropTarget::SourceDetails &details, bool drop)
    -> bool
{
    const auto index = static_cast<std::size_t>(deck);
    if (index >= history.size() || !table.ownsDrag(details.sourceComponent.get()) ||
        drag.token.isEmpty() || details.description != juce::var{drag.token})
        return false;
    if (drop)
        drag.token.clear();
    if (!session.canLoadFromBrowser(deck) ||
        session.loadGeneration(deck) != drag.generations[index] ||
        session.activity(deck) != drag.activities[index] || !dragSourceMatches())
        return false;
    if (!drop)
        return true;
    const auto actual = library::inspect(drag.track.path, false);
    if (actual.status != library::Status::available || !library::sameSource(drag.track, actual))
    {
        libraryModel.notice = tr("El archivo cambió durante el arrastre.");
        if (drag.track.id != 0)
            libraryModel.refresh();
        return false;
    }
    return requestLoad(deck, drag.file, &drag.track) != 0;
}

} // namespace dj::ui
