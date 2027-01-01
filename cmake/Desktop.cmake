set(DJ_JUCE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.tools/JUCE" CACHE PATH "JUCE 8.0.8 source")
if(NOT EXISTS "${DJ_JUCE_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "Missing JUCE. Run python3 scripts/bootstrap.py JUCE")
endif()
add_subdirectory("${DJ_JUCE_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/JUCE" EXCLUDE_FROM_ALL SYSTEM)
get_directory_property(juce_version DIRECTORY "${DJ_JUCE_SOURCE_DIR}" DEFINITION PROJECT_VERSION)
if(NOT juce_version STREQUAL "8.0.8")
    message(FATAL_ERROR "Expected JUCE 8.0.8, found ${juce_version}")
endif()

juce_add_gui_app(DjDesktop PRODUCT_NAME "DJ Desktop" COMPANY_NAME "DJ Desktop"
    BUNDLE_ID "local.djdesktop.app" VERSION "${PROJECT_VERSION}")
target_compile_features(DjDesktop PRIVATE cxx_std_20)
target_compile_definitions(DjDesktop PRIVATE DJ_VERSION="${PROJECT_VERSION}" JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
    JUCE_MODAL_LOOPS_PERMITTED=0 JUCE_ASIO=0 JUCE_DIRECTSOUND=0 JUCE_USE_WINRT_MIDI=0)
target_link_libraries(DjDesktop PRIVATE juce::juce_gui_basics juce::juce_audio_devices)
install(TARGETS DjDesktop BUNDLE DESTINATION . RUNTIME DESTINATION .)

set(DJ_APP_CPP src/app/GridStudio.cpp src/features/grid/GridPanel.cpp
    src/features/grid/GridLayout.cpp src/features/grid/GridDetail.cpp
    src/app/MasterStudio.cpp src/features/recording/MasterPanel.cpp
    src/features/recording/MasterActions.cpp src/features/recording/MasterLayout.cpp
    src/app/SessionText.cpp src/app/PadShelf.cpp src/app/ClipStudio.cpp src/app/ClipJobs.cpp
    src/app/ClipTransport.cpp src/app/ClipPreview.cpp src/features/clips/StudioForms.cpp src/features/clips/StudioSoundForm.cpp src/features/clips/StudioSamplerForm.cpp
    src/features/clips/ClipPatterns.cpp src/features/clips/PatternForm.cpp src/features/clips/ClipGrid.cpp src/features/clips/ClipPainting.cpp
    src/features/clips/ClipPanel.cpp src/features/clips/ClipBank.cpp src/features/clips/ClipListen.cpp src/features/clips/ClipSelection.cpp src/features/clips/ClipLayout.cpp
    src/features/clips/ClipTimeline.cpp src/features/clips/ClipGestures.cpp src/features/clips/ClipActions.cpp
    src/app/Library.cpp src/app/LibraryQueue.cpp src/app/LibraryHistory.cpp src/app/LibraryPreparation.cpp src/app/LibrarySuggestion.cpp src/features/library/BrowserTable.cpp src/features/library/BrowserHistory.cpp src/features/library/BrowserSmart.cpp
    src/features/library/BrowserActions.cpp src/features/library/BrowserLayout.cpp src/features/library/BrowserDock.cpp src/features/library/BrowserFolders.cpp src/features/library/BrowserBatch.cpp src/features/library/BrowserRows.cpp src/features/library/BrowserReanalysis.cpp src/features/library/BrowserSuggestion.cpp src/features/library/BrowserTrackMenu.cpp
    src/features/library/BrowserLoad.cpp src/features/library/BrowserDialog.cpp src/features/library/BrowserSources.cpp
    src/app/OpenDeezerHttp.cpp src/app/OpenDeezerSettings.cpp src/app/OpenDeezerSource.cpp src/app/OpenDeezerText.cpp
    src/features/library/OpenDeezerPanel.cpp src/features/library/BrowserOpenDeezer.cpp
    src/app/Text.cpp src/app/MarkActions.cpp src/app/LiveControls.cpp src/app/DeckActions.cpp src/app/BeatSync.cpp src/app/PadActions.cpp src/app/Platter.cpp src/app/LoopActions.cpp src/app/MidiPickup.cpp src/ui/WaveDrawing.cpp src/ui/WaveReferences.cpp src/ui/TransitionMenu.cpp src/ui/WaveRhythm.cpp src/ui/DeckPads.cpp src/ui/DeckLayout.cpp src/ui/DeckPadBank.cpp src/ui/DeckFinePitch.cpp src/ui/DeckTempo.cpp
    src/ui/CabinetStyle.cpp src/ui/WaveDisplay.cpp src/ui/WaveOverview.cpp src/ui/Jog.cpp src/ui/JogControls.cpp src/ui/EffectBar.cpp src/ui/ConsoleKnob.cpp
    src/features/midi/MidiBindings.cpp src/features/midi/MixtrackInput.cpp src/features/midi/MixtrackLights.cpp src/ui/MidiPanel.cpp
    src/features/library/FolderAnalysis.cpp src/features/library/TrackBrowser.cpp src/audio/devices/StereoOutput.cpp src/audio/devices/HeadphoneOutput.cpp src/app/Main.cpp src/app/Session.cpp src/ui/Cabin.cpp src/ui/CabinLayout.cpp
    src/ui/DeckView.cpp src/ui/MixerView.cpp src/ui/Crossfader.cpp src/ui/NamedLoops.cpp src/ui/OutputPanel.cpp src/app/OutputDialog.cpp src/app/OutputPreferences.cpp)
target_sources(DjDesktop PRIVATE ${DJ_APP_CPP})
target_link_libraries(DjDesktop PRIVATE dj_infrastructure)
if(BUILD_TESTING)
    set(DJ_HARNESS_SOURCES tests/hardware/OutputSoak.cpp tests/ui/CabinSmoke.cpp tests/ui/GridChecks.cpp tests/ui/ClipChecks.cpp tests/ui/BankHistoryChecks.cpp tests/ui/StudioChecks.cpp tests/ui/MasterChecks.cpp tests/ui/LibraryChecks.cpp tests/ui/OutputPanelChecks.cpp tests/ui/BrowserChecks.cpp tests/ui/QueueChecks.cpp tests/ui/SuggestionCycleChecks.cpp tests/ui/RollChecks.cpp tests/ui/MidiChecks.cpp tests/ui/LiveChecks.cpp tests/ui/MarkChecks.cpp tests/ui/CurveChecks.cpp tests/ui/DeckLayoutChecks.cpp tests/ui/WaveReferenceChecks.cpp tests/ui/TransitionMenuChecks.cpp tests/ui/SmartChecks.cpp tests/ui/PlatterChecks.cpp tests/ui/FolderNavigationChecks.cpp tests/ui/SourceDialChecks.cpp tests/ui/LightChecks.cpp tests/ui/CabinGestures.cpp)
    set(DJ_DEVICE_TESTS tests/audio/devices/StereoOutputTests.cpp)
    add_executable(dj_device_tests ${DJ_DEVICE_TESTS} src/audio/devices/StereoOutput.cpp src/audio/devices/HeadphoneOutput.cpp)
    target_link_libraries(dj_device_tests PRIVATE dj_engine Catch2::Catch2WithMain juce::juce_audio_devices)
    target_compile_definitions(dj_device_tests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_ASIO=0
        JUCE_DIRECTSOUND=0 JUCE_USE_WINRT_MIDI=0)
    add_test(NAME dj_device_tests COMMAND dj_device_tests)
endif()
if(MSVC)
    set_source_files_properties(${DJ_APP_CPP} ${DJ_HARNESS_SOURCES} ${DJ_DEVICE_TESTS} PROPERTIES COMPILE_OPTIONS "/W4;/WX;/utf-8;/permissive-")
else()
    set_source_files_properties(${DJ_APP_CPP} ${DJ_HARNESS_SOURCES} ${DJ_DEVICE_TESTS} PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Wpedantic;-Wconversion;-Wsign-conversion;-Werror")
endif()

if(BUILD_TESTING)
    juce_add_console_app(dj_hardware PRODUCT_NAME "DJ Desktop output test")
    set_target_properties(dj_hardware PROPERTIES EXCLUDE_FROM_ALL TRUE)
    target_sources(dj_hardware PRIVATE tests/hardware/OutputSoak.cpp src/audio/devices/StereoOutput.cpp src/audio/devices/HeadphoneOutput.cpp)
    target_link_libraries(dj_hardware PRIVATE dj_engine juce::juce_audio_devices)
    target_compile_definitions(dj_hardware PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_ASIO=0
        JUCE_DIRECTSOUND=0 JUCE_USE_WINRT_MIDI=0)
endif()

if(APPLE)
    # Seal only the installed local bundle. This uses no identity or timestamp service.
    install(CODE [[
        set(bundle "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/DJ Desktop.app")
        execute_process(COMMAND /usr/bin/codesign --force --sign - --timestamp=none "${bundle}"
            COMMAND_ERROR_IS_FATAL ANY)
        execute_process(COMMAND /usr/bin/codesign --verify --strict "${bundle}"
            COMMAND_ERROR_IS_FATAL ANY)
    ]])
endif()

if(BUILD_TESTING)
    juce_add_console_app(dj_cabin_check PRODUCT_NAME "DJ Desktop native integration")
    set(cabin_sources ${DJ_APP_CPP})
    list(REMOVE_ITEM cabin_sources src/app/Main.cpp)
    target_sources(dj_cabin_check PRIVATE tests/ui/CabinSmoke.cpp tests/ui/GridChecks.cpp tests/ui/ClipChecks.cpp tests/ui/BankHistoryChecks.cpp tests/ui/StudioChecks.cpp tests/ui/MasterChecks.cpp tests/ui/LibraryChecks.cpp tests/ui/OutputPanelChecks.cpp tests/ui/BrowserChecks.cpp tests/ui/QueueChecks.cpp tests/ui/SuggestionCycleChecks.cpp tests/ui/RollChecks.cpp tests/ui/MidiChecks.cpp tests/ui/LiveChecks.cpp tests/ui/MarkChecks.cpp tests/ui/CurveChecks.cpp tests/ui/DeckLayoutChecks.cpp tests/ui/WaveReferenceChecks.cpp tests/ui/TransitionMenuChecks.cpp tests/ui/SmartChecks.cpp tests/ui/PlatterChecks.cpp tests/ui/FolderNavigationChecks.cpp tests/ui/SourceDialChecks.cpp tests/ui/LightChecks.cpp tests/ui/CabinGestures.cpp ${cabin_sources})
    add_test(NAME dj_output_panel COMMAND dj_cabin_check --simulated)
    target_link_libraries(dj_cabin_check PRIVATE dj_infrastructure juce::juce_gui_basics juce::juce_audio_devices)
    target_compile_definitions(dj_cabin_check PRIVATE DJ_ISOLATED_TESTS=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_ASIO=0
        JUCE_MODAL_LOOPS_PERMITTED=0 JUCE_DIRECTSOUND=0 JUCE_USE_WINRT_MIDI=0)
endif()
