#pragma once

#include "app/OpenDeezerSource.h"
#include "ui/CabinetStyle.h"

#include <memory>

namespace dj::ui
{
// Search and playlists of a local OpenDeezer, with Load A and Load B.
class OpenDeezerPanel final : public juce::Component,
                              private juce::ListBoxModel,
                              private juce::Timer
{
  public:
    explicit OpenDeezerPanel(app::OpenDeezerSource &source);
    ~OpenDeezerPanel() override;
    void resized() override;
    void paint(juce::Graphics &) override;
    void focusInitialControl();

  private:
    auto getNumRows() -> int override;
    auto getNameForRow(int row) -> juce::String override;
    void paintListBoxItem(int row, juce::Graphics &, int width, int height, bool selected) override;
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent &) override;
    void returnKeyPressed(int row) override;
    void selectedRowsChanged(int row) override;
    void timerCallback() override;
    void configureControls();
    void configureFields();
    void showSetup(bool visible);
    void saveConnection();
    void openRow(int row);
    void load(audio::Deck deck);
    void updateActions();
    [[nodiscard]] auto track(int row) const -> const opendeezer::Track *;
    [[nodiscard]] auto playlist(int row) const -> const opendeezer::Playlist *;
    [[nodiscard]] auto rowText(int row) const -> juce::String;

    app::OpenDeezerSource &source;
    CabinLookAndFeel look;
    juce::Label heading, status, addressLabel, tokenLabel, title, progress;
    juce::TextEditor address, token, query;
    CabinButton setup, apply, find, playlists, liked, loadA, loadB, stop;
    juce::ListBox list;
    juce::String setupNotice;
    std::uint64_t shown{};
    bool configuring{};
};

// A separate window, so the cabin stays usable while browsing.
[[nodiscard]] auto openDeezerWindow(app::OpenDeezerSource &source, juce::Component &returnFocus)
    -> std::unique_ptr<juce::DialogWindow>;
} // namespace dj::ui
