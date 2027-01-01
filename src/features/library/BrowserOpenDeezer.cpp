#include "features/library/TrackBrowser.h"

#include "features/library/OpenDeezerPanel.h"

namespace dj::ui
{
void TrackBrowser::showOpenDeezer()
{
    if (!deezer)
    {
        deezer = std::make_unique<app::OpenDeezerSource>(session);
        // Same bookkeeping as a file chosen by hand on the deck.
        deezer->onLoaded =
            [this](audio::Deck deck, const juce::File &file, std::uint64_t generation)
        { noteManualLoad(deck, file, generation); };
    }
    if (!deezerWindow)
        deezerWindow = openDeezerWindow(*deezer, options);
    deezerWindow->setVisible(true);
    deezerWindow->toFront(true);
    if (auto *panel = dynamic_cast<OpenDeezerPanel *>(deezerWindow->getContentComponent()))
        panel->focusInitialControl();
}
} // namespace dj::ui
