#include "features/library/TrackBrowser.h"

#include "app/OpenDeezerSource.h"
#include "app/Text.h"
#include "features/library/FolderScan.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>

namespace dj::ui
{
namespace
{
auto fromUtf8(const std::string &value) -> juce::String
{
    return juce::String::fromUTF8(value.c_str());
}

auto statusText(library::Status value) -> juce::String
{
    using library::Status;
    switch (value)
    {
    case Status::pending:
        return tr("Por revisar");
    case Status::available:
        return tr("Disponible");
    case Status::missing:
        return tr("No disponible");
    case Status::denied:
        return tr("Sin permiso");
    case Status::changed:
        return tr("Cambió");
    case Status::incompatible:
        return tr("Incompatible");
    case Status::protectedContent:
        return tr("DRM");
    }
    return {};
}

} // namespace

auto TrackBrowser::selectionIssue() const -> juce::String
{
    if (sourceCursor)
        return tr("Gira Browse para elegir un origen y pulsa para abrirlo.");
    if (source.kind == Origin::temporary && unavailable)
        return !canGoUp() ? tr("Carpeta no disponible. Elige otra ubicación.")
                          : tr("Carpeta no disponible. Pulsa Subir para volver.");
    if (selectedProtected())
        return protectedFileText();
    if (source.kind == Origin::temporary && !scanning && preferred != juce::File{})
        return tr("La selección ya no está disponible. Elige otra entrada.");
    const auto *track = selectedTrack();
    if (!track || track->status == library::Status::available ||
        track->status == library::Status::pending)
        return {};
    return statusText(track->status) + tr(" · Acciones → Localizar…");
}

TrackBrowser::TrackBrowser(app::Session &target, std::filesystem::path database, LoadClock clock)
    : session(target), libraryModel(target, std::move(database)),
      scan(std::make_unique<library::FolderScan>()), loadClock(std::move(clock)),
      folder(tr("Carpeta…")), toggle(tr("Ver lista")), loadA(tr("Cargar A")), loadB(tr("Cargar B")),
      clearSearch(tr("Limpiar")), filters(tr("Filtros")), manage(tr("Editar lista…")),
      options(tr("Acciones…")), locate(tr("Localizar…")), append(tr("Añadir a lista…")),
      favorite(tr("Favorita")), up(tr("Subir")), down(tr("Bajar")), previousPage(tr("Anterior")),
      nextPage(tr("Siguiente")), savedSession(tr("Última sesión…"))
{
    setLookAndFeel(&look);
    setTitle(tr("Biblioteca de pistas"));
    configureControls();
    rebuildSources();
    setExpanded(false);
}

TrackBrowser::~TrackBrowser()
{
    if (smartDialog)
        smartDialog->exitModalState(0);
    setLookAndFeel(nullptr);
}

void TrackBrowser::setExpanded(bool opened)
{
    const auto changed = isExpanded != opened;
    isExpanded = opened;
    updateToggle();
    if (opened && changed && !docked)
        searchPage(false);
    if (changed && onLayout)
        onLayout();
    updateFooter();
}

void TrackBrowser::rebuildSources()
{
    std::vector<SourceRow> rows;
    origins.clear();
    const auto insert = [&](Source origin, juce::String label, juce::String total = {})
    {
        rows.push_back({std::move(label), std::move(total), origin.kind == Origin::heading});
        origins.push_back(std::move(origin));
    };
    const auto &catalog = libraryModel.sources;
    insert({Origin::catalog, 0, {}}, tr("Todas"), juce::String{catalog.total});
    insert({Origin::favorites, 0, {}}, tr("Favoritas"), juce::String{catalog.favorites});
    if (catalog.upNext.id)
        insert({Origin::upNext, catalog.upNext.id, {}}, tr("A continuación"),
               juce::String{catalog.upNext.count});
    insert({Origin::issues, 0, {}}, tr("Por revisar"), juce::String{catalog.issues});
    const auto history =
        std::ranges::find(catalog.history, historySelection, &library::HistorySession::id);
    insert({Origin::history, 0, {}}, tr("Historial"),
           juce::String(history == catalog.history.end() ? 0 : history->count));
    if (multiple || activeFolder != juce::File{})
        insert({Origin::temporary, 0, activeFolder.getFullPathName().toStdString()},
               batchRoot() ? tr("Lote temporal") : tr("Temporal · ") + activeFolder.getFileName());
    insert({Origin::heading, 0, {}}, tr("Listas"));
    for (const auto &list : catalog.lists)
        insert({Origin::playlist, list.id, {}}, fromUtf8(list.name), juce::String{list.count});
    if (!catalog.smartLists.empty())
        insert({Origin::heading, 0, {}}, tr("Listas inteligentes"));
    for (const auto &list : catalog.smartLists)
        insert({Origin::smart, list.id, {}}, fromUtf8(list.name), juce::String(list.count));
    insert({Origin::heading, 0, {}}, tr("Carpetas"));
    std::map<juce::String, int> names;
    for (const auto &path : catalog.folders)
        ++names[juce::File{fromUtf8(path)}.getFileName()];
    for (const auto &path : catalog.folders)
    {
        const juce::File location{fromUtf8(path)};
        auto label = location.getFileName();
        if (names.at(label) > 1)
            label += tr(" · ") + location.getParentDirectory().getFileName();
        insert({Origin::folder, 0, path}, label);
    }
    const auto found = std::ranges::find(origins, sourceCursor ? *sourceCursor : source);
    sources.show(std::move(rows),
                 found == origins.end() ? -1 : static_cast<int>(found - origins.begin()));
}

void TrackBrowser::searchPage(bool reset)
{
    clearSuggestion();
    table.setHistory(source.kind == Origin::history);
    table.setSort(query.sort, query.descending, query.playlist != 0 && !query.playlistSort);
    if (reset)
    {
        ++selectionEpoch;
        query.offset = 0;
        pendingRow = -1;
        movingItem = 0;
        query.text = search.getText().trim().toRawUTF8();
    }
    if (source.kind == Origin::temporary)
        rebuildList(false);
    else if (libraryModel.ready && (source.kind != Origin::history || query.history > 0))
    {
        auto request = query;
        if (ordering)
            request.anchor = table.selectionKey();
        libraryModel.search(std::move(request));
    }
    updateFooter();
}

void TrackBrowser::rebuildList(bool preserve)
{
    const auto moving = movingItem != 0;
    const auto moveRow = moving ? resolveMove() : -1;
    if (moving && libraryModel.searching)
        return;
    std::vector<BrowserRow> rows;
    if (source.kind == Origin::temporary)
        return rebuildFolder(preserve);
    for (const auto &track : libraryModel.page.rows)
    {
        const juce::File file{fromUtf8(track.path)};
        auto row = makeRow(file, &track, track.item ? track.item : track.id);
        row.status = statusText(track.status);
        if (source.kind == Origin::history)
        {
            row.decks = juce::String(libraryModel.page.offset + static_cast<int>(rows.size()) + 1);
            row.when = juce::Time(track.playedAt).formatted("%H:%M:%S");
            row.playedDeck = track.playedDeck == 0 ? "A" : "B";
        }
        rows.push_back(std::move(row));
    }
    const auto preserveOnly = std::exchange(ordering, false);
    const juce::ScopedValueSetter updating{updatingRows, true};
    table.show(std::move(rows), preserve && !moving, !moving && !preserveOnly);
    if (moveRow >= 0)
        table.select(moveRow);
    if (!libraryModel.searching && pendingRow >= 0)
        table.select(std::exchange(pendingRow, -1));
    updateFooter();
}

auto TrackBrowser::selectedTrack() const -> const library::Track *
{
    const auto row = table.selected();
    if (sourceCursor || source.kind == Origin::temporary ||
        (source.kind == Origin::history && !query.history) || libraryModel.searching ||
        pendingRow >= 0 || movingItem != 0 || query.text != search.getText().trim().toRawUTF8() ||
        !juce::isPositiveAndBelow(row, static_cast<int>(libraryModel.page.rows.size())))
        return nullptr;
    return &libraryModel.page.rows[static_cast<std::size_t>(row)];
}

auto TrackBrowser::selectedFile() const -> juce::File
{
    if (sourceCursor)
        return {};
    const auto row = table.selected();
    if (source.kind == Origin::temporary)
        return query.text == search.getText().trim().toRawUTF8() &&
                       juce::isPositiveAndBelow(row, static_cast<int>(visible.size()))
                   ? visible[static_cast<std::size_t>(row)]
                   : juce::File{};
    const auto *item = selectedTrack();
    return item && item->status == library::Status::available ? juce::File{fromUtf8(item->path)}
                                                              : juce::File{};
}

auto TrackBrowser::selectedProtected() const -> bool
{
    const auto *track =
        source.kind == Origin::temporary ? folderTrack(selectedFile()) : selectedTrack();
    return track && track->status == library::Status::protectedContent;
}

void TrackBrowser::show(const app::ViewState &view)
{
    if (auto result = scan->take())
    {
        folders = std::move(result->folders);
        tracks = std::move(result->tracks);
        limited = result->limited;
        unavailable = result->unavailable;
        scanning = false;
        if (source.kind == Origin::temporary)
        {
            rebuildList(false);
        }
    }
    // Keep the visible rows and their file identities together until drop.
    const auto *container = juce::DragAndDropContainer::findParentDragContainerFor(this);
    if (drag.token.isEmpty() || !container || !container->isDragAndDropActive())
        updatePage(view);
    if (deezer)
        deezer->update();
    updateHistory(view);
    applySuggestion();
    updateFooter();
}
} // namespace dj::ui
