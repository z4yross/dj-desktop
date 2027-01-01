#include "features/library/OpenDeezerPanel.h"

#include "app/Text.h"

#include <array>

namespace dj::ui
{
namespace
{
constexpr int kWidth = 660, kHeight = 560;
constexpr int kRowHeight = 28;

auto text(const std::string &value) -> juce::String
{
    return juce::String::fromUTF8(value.c_str());
}

auto durationText(std::int64_t milliseconds) -> juce::String
{
    if (milliseconds <= 0)
        return {};
    const auto seconds = milliseconds / 1000;
    return juce::String{seconds / 60} + ":" + juce::String{seconds % 60}.paddedLeft('0', 2);
}

void updateLabel(juce::Label &label, const juce::String &value)
{
    if (label.getText() != value)
    {
        label.setText(value, juce::dontSendNotification);
        label.setTooltip(value);
    }
}

class SourceWindow final : public juce::DialogWindow
{
  public:
    SourceWindow(app::OpenDeezerSource &source, juce::Component &button)
        : juce::DialogWindow(tr("OpenDeezer"), style::kDeck, true), owner(&button)
    {
        setUsingNativeTitleBar(true);
        setResizable(false, false);
        setContentOwned(std::make_unique<OpenDeezerPanel>(source).release(), true);
        centreAroundComponent(button.getTopLevelComponent(), getWidth(), getHeight());
    }
    void closeButtonPressed() override
    {
        setVisible(false);
        if (owner && owner->isShowing() && !owner->isCurrentlyBlockedByAnotherModalComponent())
        {
            owner->getTopLevelComponent()->toFront(true);
            owner->grabKeyboardFocus();
        }
    }

  private:
    juce::Component::SafePointer<juce::Component> owner;
};
} // namespace

auto openDeezerWindow(app::OpenDeezerSource &source, juce::Component &returnFocus)
    -> std::unique_ptr<juce::DialogWindow>
{
    return std::make_unique<SourceWindow>(source, returnFocus);
}

OpenDeezerPanel::OpenDeezerPanel(app::OpenDeezerSource &target)
    : source(target), setup(tr("Conexión…")), apply(tr("Guardar y probar")), find(tr("Buscar")),
      playlists(tr("Mis listas")), liked(tr("Favoritas")), loadA(tr("Cargar A")),
      loadB(tr("Cargar B")), stop(tr("Cancelar descarga")), list("opendeezer-results", nullptr)
{
    setLookAndFeel(&look);
    setTitle(tr("Pistas de OpenDeezer"));
    setFocusContainerType(FocusContainerType::keyboardFocusContainer);
    setOpaque(true);
    configureFields();
    configureControls();
    showSetup(source.connection().token.empty());
    setSize(kWidth, kHeight);
    timerCallback();
    startTimerHz(20);
}

OpenDeezerPanel::~OpenDeezerPanel()
{
    stopTimer();
    list.setModel(nullptr);
    setLookAndFeel(nullptr);
}

void OpenDeezerPanel::configureFields()
{
    for (auto *field : {&address, &token, &query})
    {
        field->setIndents(8, 6);
        field->setColour(juce::TextEditor::backgroundColourId, style::kPanel);
        field->setColour(juce::TextEditor::textColourId, style::kText);
        field->setColour(juce::TextEditor::outlineColourId, style::kRail);
        field->setColour(juce::TextEditor::focusedOutlineColourId, style::kFocus);
        addChildComponent(*field);
    }
    address.setTitle(tr("Dirección de OpenDeezer en este equipo"));
    address.setInputRestrictions(64);
    address.setText(text(source.connection().baseUrl), false);
    token.setTitle(tr("Token de integración de OpenDeezer"));
    token.setInputRestrictions(128);
    token.setPasswordCharacter(0x2022);
    token.setText(text(source.connection().token), false);
    token.onReturnKey = [this] { saveConnection(); };
    query.setTitle(tr("Buscar en Deezer"));
    query.setInputRestrictions(120);
    query.setTextToShowWhenEmpty(tr("Buscar pistas y listas en Deezer"), style::kSecondary);
    query.onReturnKey = [this] { source.search(query.getText()); };
    query.setVisible(true);
}

void OpenDeezerPanel::configureControls()
{
    for (auto *label : {&heading, &status, &addressLabel, &tokenLabel, &title, &progress})
    {
        style::describeLabel(*label, style::font(14.0F), style::kSecondary,
                             juce::Justification::centredLeft);
        label->setMinimumHorizontalScale(1.0F);
        label->setInterceptsMouseClicks(true, false);
        addChildComponent(*label);
    }
    heading.setFont(style::font(20.0F, true));
    heading.setColour(juce::Label::textColourId, style::kText);
    title.setFont(style::font(15.0F, true));
    title.setColour(juce::Label::textColourId, style::kText);
    heading.setText(tr("OpenDeezer"), juce::dontSendNotification);
    addressLabel.setText(tr("Dirección"), juce::dontSendNotification);
    tokenLabel.setText(tr("Token"), juce::dontSendNotification);
    for (auto *label : {&heading, &status, &title, &progress})
        label->setVisible(true);
    list.setModel(this);
    list.setTitle(tr("Resultados de OpenDeezer"));
    list.setRowHeight(kRowHeight);
    list.setColour(juce::ListBox::backgroundColourId, style::kWell);
    setup.onClick = [this]
    {
        setupNotice.clear();
        showSetup(!configuring);
    };
    apply.onClick = [this] { saveConnection(); };
    find.onClick = [this] { source.search(query.getText()); };
    playlists.onClick = [this] { source.showPlaylists(); };
    liked.onClick = [this] { source.showLiked(); };
    loadA.onClick = [this] { load(audio::Deck::a); };
    loadB.onClick = [this] { load(audio::Deck::b); };
    stop.onClick = [this]
    {
        source.cancel(audio::Deck::a);
        source.cancel(audio::Deck::b);
    };
    int order = 1;
    for (auto *button : {&setup, &apply, &find, &playlists, &liked, &loadA, &loadB, &stop})
    {
        style::describeButton(*button, button->getButtonText());
        button->setExplicitFocusOrder(order++);
        addChildComponent(*button);
        button->setVisible(button != &apply);
    }
    addAndMakeVisible(list);
}

void OpenDeezerPanel::showSetup(bool visible)
{
    configuring = visible;
    for (auto *part :
         std::array<juce::Component *, 5>{&addressLabel, &tokenLabel, &address, &token, &apply})
        part->setVisible(visible);
    resized();
}

void OpenDeezerPanel::saveConnection()
{
    setupNotice = source.connect(address.getText(), token.getText());
    if (setupNotice.isEmpty())
    {
        address.setText(text(source.connection().baseUrl), false);
        showSetup(false);
        focusInitialControl();
    }
}

void OpenDeezerPanel::focusInitialControl()
{
    if (!isShowing())
        return;
    if (configuring)
        token.grabKeyboardFocus();
    else
        query.grabKeyboardFocus();
}

auto OpenDeezerPanel::track(int row) const -> const opendeezer::Track *
{
    const auto &tracks = source.page().tracks;
    return juce::isPositiveAndBelow(row, static_cast<int>(tracks.size()))
               ? &tracks[static_cast<std::size_t>(row)]
               : nullptr;
}

auto OpenDeezerPanel::playlist(int row) const -> const opendeezer::Playlist *
{
    const auto &page = source.page();
    const auto index = row - static_cast<int>(page.tracks.size());
    return juce::isPositiveAndBelow(index, static_cast<int>(page.playlists.size()))
               ? &page.playlists[static_cast<std::size_t>(index)]
               : nullptr;
}

auto OpenDeezerPanel::getNumRows() -> int
{
    const auto &page = source.page();
    return static_cast<int>(page.tracks.size() + page.playlists.size());
}

auto OpenDeezerPanel::rowText(int row) const -> juce::String
{
    if (const auto *item = track(row))
        return text(item->artist.empty() ? item->title : item->title + " · " + item->artist);
    if (const auto *item = playlist(row))
        return tr("Lista · ") + text(item->name);
    return {};
}

auto OpenDeezerPanel::getNameForRow(int row) -> juce::String { return rowText(row); }

void OpenDeezerPanel::paintListBoxItem(int row, juce::Graphics &g, int width, int height,
                                       bool selected)
{
    if (!juce::isPositiveAndBelow(row, getNumRows()))
        return;
    auto area = juce::Rectangle<int>{0, 0, width, height};
    if (selected)
    {
        g.setColour(style::kRule);
        g.fillRoundedRectangle(area.toFloat().reduced(1.5F), 4.0F);
        if (list.hasKeyboardFocus(true))
            style::drawFocus(g, area.toFloat());
    }
    area.reduce(10, 0);
    const auto *item = track(row);
    const auto *group = playlist(row);
    const auto detail = item    ? durationText(item->durationMs)
                        : group ? juce::String{group->trackCount} + tr(" pistas")
                                : juce::String{};
    g.setColour(style::kSecondary);
    g.setFont(style::numberFont(12.0F));
    g.drawText(detail, area.removeFromRight(86), juce::Justification::centredRight);
    g.setColour(style::kText);
    g.setFont(style::font(14.0F, selected));
    g.drawText(rowText(row), area, juce::Justification::centredLeft, true);
}

void OpenDeezerPanel::openRow(int row)
{
    if (const auto *item = playlist(row))
        source.showPlaylist(*item);
}

void OpenDeezerPanel::listBoxItemDoubleClicked(int row, const juce::MouseEvent &) { openRow(row); }
void OpenDeezerPanel::returnKeyPressed(int row) { openRow(row); }
void OpenDeezerPanel::selectedRowsChanged(int) { updateActions(); }

void OpenDeezerPanel::load(audio::Deck deck)
{
    if (const auto *item = track(list.getSelectedRow()))
        source.load(deck, *item);
}

void OpenDeezerPanel::updateActions()
{
    const bool selected = track(list.getSelectedRow()) != nullptr;
    loadA.setEnabled(selected);
    loadB.setEnabled(selected);
    stop.setEnabled(source.downloading(audio::Deck::a) || source.downloading(audio::Deck::b));
}

void OpenDeezerPanel::timerCallback()
{
    if (shown != source.revision())
    {
        shown = source.revision();
        list.deselectAllRows();
        list.updateContent();
        list.scrollToEnsureRowIsOnscreen(0);
        list.repaint();
    }
    updateLabel(status, setupNotice.isNotEmpty() ? setupNotice : source.status());
    const auto &page = source.page();
    const auto empty = page.tracks.empty() && page.playlists.empty();
    updateLabel(title, source.looking() ? tr("Consultando OpenDeezer…")
                       : page.kind == app::OpenDeezerSource::Listing::none
                           ? tr("Busca o abre tus listas.")
                       : empty ? page.title + tr(" · Sin resultados")
                               : page.title);
    const auto a = source.transfer(audio::Deck::a);
    const auto b = source.transfer(audio::Deck::b);
    updateLabel(progress, a.isNotEmpty() && b.isNotEmpty() ? a + "\n" + b : a + b);
    updateActions();
}

void OpenDeezerPanel::paint(juce::Graphics &graphics) { graphics.fillAll(style::kDeck); }

void OpenDeezerPanel::resized()
{
    auto area = getLocalBounds().reduced(20, 14);
    auto top = area.removeFromTop(36);
    setup.setBounds(top.removeFromRight(120).reduced(0, 2));
    heading.setBounds(top);
    status.setBounds(area.removeFromTop(40));
    if (configuring)
    {
        for (auto *row : {&addressLabel, &tokenLabel})
        {
            auto line = area.removeFromTop(38).reduced(0, 3);
            row->setBounds(line.removeFromLeft(90));
            if (row == &tokenLabel)
                apply.setBounds(line.removeFromRight(170).withTrimmedLeft(8));
            (row == &addressLabel ? address : token).setBounds(line);
        }
        area.removeFromTop(6);
    }
    auto tools = area.removeFromTop(38).reduced(0, 3);
    liked.setBounds(tools.removeFromRight(100).withTrimmedLeft(6));
    playlists.setBounds(tools.removeFromRight(106).withTrimmedLeft(6));
    find.setBounds(tools.removeFromRight(90).withTrimmedLeft(6));
    query.setBounds(tools);
    title.setBounds(area.removeFromTop(30));
    auto actions = area.removeFromBottom(44).reduced(0, 4);
    loadA.setBounds(actions.removeFromLeft(104));
    loadB.setBounds(actions.removeFromLeft(110).withTrimmedLeft(6));
    stop.setBounds(actions.removeFromRight(160));
    progress.setBounds(area.removeFromBottom(40));
    list.setBounds(area.reduced(0, 4));
}
} // namespace dj::ui
