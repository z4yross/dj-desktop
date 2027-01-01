cmake_minimum_required(VERSION 3.25)

project(DjDesktop VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(DJ_ENABLE_COVERAGE "Instrument first-party sources for LLVM source coverage" OFF)
option(DJ_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

option(DJ_ENABLE_TSAN "Enable ThreadSanitizer for CPU-only tests" OFF)
if(DJ_ENABLE_TSAN AND (DJ_ENABLE_SANITIZERS OR DJ_ENABLE_COVERAGE))
    message(FATAL_ERROR "Use a separate build tree for ThreadSanitizer")
endif()

function(dj_set_project_warnings target)
    if(MSVC AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(${target} PRIVATE /W4 /WX /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
    endif()
endfunction()

include(cmake/SQLite.cmake)
set(DJ_DOMAIN_SOURCES src/domain/Vinyl.h src/domain/TempoMatch.h src/domain/BeatGrid.cpp src/domain/BeatGrid.h
    src/domain/Catalog.h src/domain/Arrangement.cpp src/domain/ArrangementEdits.cpp src/domain/Sequence.cpp src/domain/Sequence.h src/domain/Arrangement.h
    src/domain/OutputConfiguration.cpp
    src/domain/OutputConfiguration.h
)
add_library(dj_domain STATIC ${DJ_DOMAIN_SOURCES})
target_include_directories(dj_domain PUBLIC src)
target_compile_features(dj_domain PUBLIC cxx_std_20)
dj_set_project_warnings(dj_domain)

set(DJ_ENGINE_SOURCES
    src/audio/devices/CueBridge.cpp src/audio/devices/CueBridge.h
    src/audio/engine/MasterRecorder.cpp src/audio/engine/MasterRecorder.h src/audio/engine/MasterQueue.h
    src/audio/engine/Capture.cpp src/audio/engine/Capture.h
    src/audio/dsp/ClipSound.cpp src/audio/dsp/ClipSound.h
    src/audio/engine/ArrangementRender.cpp src/audio/engine/ArrangementRender.h src/audio/engine/ClipPreview.h
    src/audio/engine/Engine.cpp src/audio/engine/Voice.cpp src/audio/engine/Roll.cpp src/audio/engine/Engine.h src/audio/engine/MasterScope.h
    src/audio/engine/Mixer.h src/audio/engine/Crossfader.h src/audio/engine/PlayHistory.h src/audio/engine/Voice.h src/audio/engine/Roll.h
    src/audio/engine/Performance.h src/audio/engine/Sampler.h src/audio/engine/Latest.h src/audio/engine/BeatPhase.h src/audio/engine/PhaseSync.h src/audio/engine/TransportQueue.h
    src/audio/dsp/DeckProcessor.cpp src/audio/dsp/DeckProcessor.h src/audio/dsp/ChannelEq.h src/audio/dsp/RoomReverb.h
    src/audio/dsp/KeyLock.cpp src/audio/dsp/KeyLock.h src/audio/dsp/SpinReader.h)
set(DJ_RECORDING_CPP src/app/MasterRun.cpp src/infrastructure/MasterWriter.cpp
    src/infrastructure/MasterWriterFiles.cpp src/infrastructure/MasterRecovery.cpp)
set(DJ_IO_SOURCES ${DJ_RECORDING_CPP} src/app/MasterRun.h
    src/infrastructure/MasterWriter.h src/infrastructure/MasterWriterFiles.h
    src/infrastructure/ClipStore.h src/infrastructure/ClipSchema.h src/infrastructure/MixExport.h src/infrastructure/ClipStore.cpp src/infrastructure/ClipSchema.cpp
    src/infrastructure/ClipFiles.cpp src/features/waveform/Waveform.cpp src/features/waveform/WaveBands.cpp src/features/waveform/HarmonicGrid.cpp src/features/waveform/PhraseGrid.cpp src/features/waveform/SpectralPulse.cpp src/features/waveform/BeatPath.cpp src/features/waveform/PatternMeter.cpp src/features/waveform/BarGrid.cpp src/features/waveform/TempoConsensus.cpp src/features/waveform/SpectralTempo.cpp src/features/waveform/PercussionTempo.cpp src/features/waveform/PulseGrid.cpp src/features/waveform/Waveform.h
    src/infrastructure/WavReader.cpp src/infrastructure/WavReader.h
    src/infrastructure/DeckLoader.cpp src/infrastructure/DeckLoader.h
    src/infrastructure/Mp3Boundary.cpp src/infrastructure/Mp3Boundary.h
    src/infrastructure/TrackReader.cpp src/infrastructure/NativeReader.h src/infrastructure/ProtectedAudio.h)
if(APPLE)
    set(DJ_NATIVE_READER src/infrastructure/NativeReader_mac.cpp src/infrastructure/MediaInfo_mac.cpp)
    set(DJ_NATIVE_LIBS "-framework AudioToolbox" "-framework CoreFoundation")
elseif(WIN32)
    set(DJ_NATIVE_READER src/infrastructure/NativeReader_win.cpp src/infrastructure/MediaInfo_win.cpp)
    set(DJ_NATIVE_LIBS mfplat mfreadwrite mfuuid ole32 normaliz)
else()
    message(FATAL_ERROR "DJ Desktop uses the macOS or Windows native decoder")
endif()
set(DJ_CATALOG_CPP src/infrastructure/SettingsCopy.cpp src/infrastructure/CopyMarks.cpp
    src/infrastructure/catalog/CatalogGrid.cpp src/infrastructure/catalog/CatalogAnalysis.cpp
    src/infrastructure/PadStore.cpp src/infrastructure/TrackMemory.cpp src/infrastructure/TrackMemorySchema.cpp src/infrastructure/FolderImport.cpp src/features/waveform/TrackPreparation.cpp src/features/waveform/BandBalance.cpp src/app/CatalogPreparation.cpp src/app/CatalogResults.cpp src/infrastructure/catalog/CatalogSuggestion.cpp
    src/infrastructure/MediaInfo.cpp src/app/CatalogWorker.cpp src/app/CatalogImport.cpp
    src/infrastructure/catalog/Catalog.cpp src/infrastructure/catalog/CatalogLists.cpp
    src/infrastructure/catalog/CatalogSmart.cpp src/infrastructure/catalog/CatalogHistory.cpp
    src/infrastructure/catalog/CatalogSchema.cpp src/infrastructure/catalog/CatalogSearch.cpp
    src/infrastructure/catalog/Sqlite.cpp)
set(DJ_OPENDEEZER_CPP src/infrastructure/opendeezer/Json.cpp src/infrastructure/opendeezer/Protocol.cpp
    src/infrastructure/opendeezer/TrackCache.cpp src/infrastructure/opendeezer/Client.cpp)
list(APPEND DJ_IO_SOURCES ${DJ_OPENDEEZER_CPP} src/infrastructure/opendeezer/Json.h src/infrastructure/opendeezer/Protocol.h
    src/infrastructure/opendeezer/TrackCache.h src/infrastructure/opendeezer/Client.h)
list(APPEND DJ_IO_SOURCES src/infrastructure/SettingsCopy.h src/infrastructure/PrivateDirectory.h
    src/infrastructure/CopyMarks.h ${DJ_NATIVE_READER} ${DJ_CATALOG_CPP} src/app/CatalogWorker.h src/domain/Suggestion.h src/features/waveform/Spectrum.h src/infrastructure/PadStore.h src/infrastructure/TrackMemory.h src/infrastructure/FolderImport.h src/features/waveform/TrackPreparation.h src/domain/TrackAnalysis.h
    src/infrastructure/MediaInfo.h src/infrastructure/catalog/Catalog.h src/infrastructure/catalog/CatalogQuery.h
    src/infrastructure/catalog/CatalogSearch.h src/infrastructure/catalog/Sqlite.h)
add_library(dj_engine STATIC ${DJ_ENGINE_SOURCES})
target_link_libraries(dj_engine PUBLIC dj_domain)
dj_set_project_warnings(dj_engine)
add_library(dj_infrastructure STATIC ${DJ_IO_SOURCES})
target_link_libraries(dj_infrastructure PUBLIC dj_engine dj_sqlite PRIVATE ${DJ_NATIVE_LIBS})
dj_set_project_warnings(dj_infrastructure)

include(CTest)
if(BUILD_TESTING)
    set(DJ_CATCH2_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.tools/Catch2" CACHE PATH
        "Source directory for Catch2 3.8.1")
    if(EXISTS "${DJ_CATCH2_SOURCE_DIR}/CMakeLists.txt")
        add_subdirectory("${DJ_CATCH2_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/Catch2"
            EXCLUDE_FROM_ALL SYSTEM)
        get_directory_property(catch_version DIRECTORY "${DJ_CATCH2_SOURCE_DIR}"
            DEFINITION PROJECT_VERSION)
        if(NOT catch_version STREQUAL "3.8.1")
            message(FATAL_ERROR "Catch2 3.8.1 required, found: ${catch_version}")
        endif()
    else()
        include(FetchContent)
        FetchContent_Declare(Catch2
            URL https://codeload.github.com/catchorg/Catch2/tar.gz/refs/tags/v3.8.1
            URL_HASH SHA256=18b3f70ac80fccc340d8c6ff0f339b2ae64944782f8d2fca2bd705cf47cadb79
            DOWNLOAD_EXTRACT_TIMESTAMP FALSE
            SYSTEM)
        FetchContent_MakeAvailable(Catch2)
    endif()

    set(DJ_TEST_SOURCES tests/domain/TempoMatchTests.cpp tests/domain/BeatGridTests.cpp
        tests/audio/engine/MasterTests.cpp tests/audio/engine/MasterConcurrency.cpp
        tests/integration/MasterRunTests.cpp tests/infrastructure/MasterWriterTests.cpp
        tests/audio/engine/CaptureTests.cpp tests/audio/engine/ClipSoundTests.cpp tests/audio/engine/ClipPreviewTests.cpp tests/audio/engine/StoredPadTests.cpp tests/domain/SequenceTests.cpp tests/domain/GroupEditTests.cpp tests/domain/ArrangementTests.cpp
        tests/infrastructure/ClipStoreTests.cpp tests/infrastructure/CatalogTests.cpp tests/infrastructure/MediaInfoTests.cpp
        tests/integration/RetryTests.cpp tests/integration/CatalogWorkerTests.cpp tests/infrastructure/FolderImportTests.cpp tests/infrastructure/PreparationTests.cpp tests/domain/OutputConfigurationTests.cpp
        tests/audio/engine/EngineTests.cpp tests/audio/engine/CrossfaderTests.cpp tests/audio/engine/PlayHistoryTests.cpp tests/audio/engine/BeatJumpTests.cpp tests/audio/engine/RollTests.cpp tests/audio/engine/PerformanceTests.cpp tests/audio/engine/SamplerTests.cpp tests/audio/engine/SpinTests.cpp tests/audio/engine/EqualizerTests.cpp tests/audio/engine/PhaseSyncTests.cpp tests/audio/engine/ReverbTests.cpp
        tests/audio/engine/KeyLockTests.cpp tests/audio/engine/KeyLockQualityTests.cpp tests/audio/engine/KeyLoopTests.cpp tests/audio/engine/LoopBoundaryTests.cpp
        tests/infrastructure/PadStoreTests.cpp tests/infrastructure/TrackMemoryTests.cpp tests/infrastructure/SettingsCopyTests.cpp tests/infrastructure/SuggestionTests.cpp tests/infrastructure/AdaptiveEqTests.cpp tests/infrastructure/WaveformTests.cpp tests/infrastructure/WaveBandTests.cpp tests/infrastructure/BarGridTests.cpp tests/infrastructure/PhraseGridTests.cpp tests/infrastructure/SpectralPulseTests.cpp tests/infrastructure/PatternMeterTests.cpp tests/infrastructure/BeatPathTests.cpp
        tests/infrastructure/WavReaderTests.cpp
        tests/infrastructure/OpenDeezerProtocolTests.cpp tests/infrastructure/OpenDeezerClientTests.cpp
        tests/infrastructure/Mp3BoundaryTests.cpp tests/integration/DeckLoadingTests.cpp
        tests/audio/devices/CallbackTimingTests.cpp tests/audio/devices/CueBridgeTests.cpp)
    add_executable(dj_tests ${DJ_TEST_SOURCES})
    target_link_libraries(dj_tests PRIVATE dj_infrastructure dj_sqlite Catch2::Catch2WithMain)
    dj_set_project_warnings(dj_tests)
    add_test(NAME dj_tests COMMAND dj_tests)
endif()

option(DJ_BUILD_DESKTOP "Build DJ Desktop native application" ON)
if(DJ_BUILD_DESKTOP AND (NOT DJ_ENABLE_COVERAGE OR APPLE)
   AND NOT DJ_ENABLE_SANITIZERS AND NOT DJ_ENABLE_TSAN)
    include(cmake/Desktop.cmake)
    if(NOT DJ_ENABLE_COVERAGE)
        set(DJ_COPY_SOURCE src/app/CatalogCopy.cpp)
        add_executable(dj_catalog_copy ${DJ_COPY_SOURCE})
        target_link_libraries(dj_catalog_copy PRIVATE dj_infrastructure)
        dj_set_project_warnings(dj_catalog_copy)
        install(TARGETS dj_catalog_copy RUNTIME DESTINATION .)
    endif()
    if(BUILD_TESTING)
        set(DJ_TEST_HEADERS tests/audio/devices/TestBackend.h tests/ui/SilentCabin.h tests/ui/BrowserMenuFixture.h tests/ui/PadFixture.h tests/ui/OutputPreferencesChecks.h)
    endif()
    set(DJ_APP_HEADERS src/app/DeckLayout.h src/ui/TempoText.h src/app/GridStudio.h src/features/grid/GridPanel.h
        src/app/MasterStudio.h src/features/recording/MasterPanel.h
        src/app/SessionText.h src/app/ClipJobs.h src/app/ClipStudio.h
        src/features/clips/StudioForms.h src/features/clips/ClipForm.h src/features/clips/ClipTimeline.h src/features/clips/ClipPanel.h src/app/PadShelf.h src/app/Library.h src/app/LiveControls.h src/app/WheelMotion.h
        src/features/library/BrowserTable.h src/features/library/BrowserDialog.h src/features/library/BrowserSources.h src/ui/DeckPads.h src/ui/EffectBar.h src/ui/ConsoleKnob.h
        src/ui/WaveDisplay.h src/ui/WaveOverview.h src/features/midi/MixtrackLights.h src/ui/WaveDrawing.h src/features/library/FolderAnalysis.h src/features/library/FolderScan.h src/features/library/TrackBrowser.h src/features/midi/MidiBindings.h
        src/features/midi/MixtrackInput.h src/ui/MidiPanel.h src/app/PlayingReplacement.h src/app/Session.h src/app/OutputPreferences.h src/app/Text.h src/audio/devices/CallbackTiming.h src/audio/devices/StereoOutput.h src/audio/devices/HeadphoneOutput.h
        src/ui/Cabin.h src/ui/MasterTrace.h src/ui/ControlIcon.h src/ui/OutputPanel.h src/ui/CabinetStyle.h src/ui/DeckView.h src/ui/DeckTrackDetail.h src/ui/MixerView.h
        src/app/OpenDeezerHttp.h src/app/OpenDeezerJobs.h src/app/OpenDeezerSettings.h src/app/OpenDeezerSource.h src/app/OpenDeezerText.h src/features/library/OpenDeezerPanel.h)
endif()
if(BUILD_TESTING AND NOT DJ_ENABLE_COVERAGE AND NOT DJ_ENABLE_SANITIZERS AND NOT DJ_ENABLE_TSAN)
    set(DJ_BENCHMARK tests/audio/engine/Benchmark.cpp)
    add_executable(dj_benchmark ${DJ_BENCHMARK})
    target_link_libraries(dj_benchmark PRIVATE dj_engine)
    dj_set_project_warnings(dj_benchmark)
    set(DJ_SMART_BENCHMARK tests/infrastructure/SmartBenchmark.cpp)
    add_executable(dj_smart_benchmark ${DJ_SMART_BENCHMARK})
    target_link_libraries(dj_smart_benchmark PRIVATE dj_infrastructure)
    dj_set_project_warnings(dj_smart_benchmark)
endif()

set(DJ_OWN_SOURCES ${DJ_COPY_SOURCE} ${DJ_DOMAIN_SOURCES} ${DJ_ENGINE_SOURCES} ${DJ_IO_SOURCES} ${DJ_TEST_SOURCES}
    ${DJ_APP_CPP} ${DJ_HARNESS_SOURCES} ${DJ_DEVICE_TESTS} ${DJ_APP_HEADERS} ${DJ_TEST_HEADERS} ${DJ_BENCHMARK} ${DJ_SMART_BENCHMARK})
set(DJ_CORE_CPP src/audio/devices/CueBridge.cpp src/domain/BeatGrid.cpp ${DJ_RECORDING_CPP} src/audio/engine/MasterRecorder.cpp
    src/domain/Arrangement.cpp src/domain/ArrangementEdits.cpp src/domain/Sequence.cpp src/audio/dsp/ClipSound.cpp src/audio/engine/Capture.cpp src/audio/engine/ArrangementRender.cpp
    src/infrastructure/ClipFiles.cpp src/infrastructure/ClipStore.cpp src/infrastructure/ClipSchema.cpp ${DJ_CATALOG_CPP} ${DJ_OPENDEEZER_CPP} src/audio/dsp/DeckProcessor.cpp src/audio/dsp/KeyLock.cpp src/features/waveform/Waveform.cpp src/features/waveform/WaveBands.cpp src/features/waveform/HarmonicGrid.cpp src/features/waveform/PhraseGrid.cpp src/features/waveform/SpectralPulse.cpp src/features/waveform/BeatPath.cpp src/features/waveform/PatternMeter.cpp src/features/waveform/BarGrid.cpp src/features/waveform/TempoConsensus.cpp src/features/waveform/SpectralTempo.cpp src/features/waveform/PercussionTempo.cpp src/features/waveform/PulseGrid.cpp src/domain/OutputConfiguration.cpp src/audio/engine/Engine.cpp src/audio/engine/Voice.cpp src/audio/engine/Roll.cpp
    src/infrastructure/WavReader.cpp src/infrastructure/DeckLoader.cpp
    src/infrastructure/TrackReader.cpp src/infrastructure/Mp3Boundary.cpp ${DJ_NATIVE_READER})
find_program(DJ_CLANG_FORMAT NAMES clang-format)
if(DJ_CLANG_FORMAT)
    add_custom_target(format-check
        COMMAND "${DJ_CLANG_FORMAT}" --dry-run --Werror ${DJ_OWN_SOURCES}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
endif()

find_program(DJ_CLANG_TIDY NAMES clang-tidy)
if(DJ_CLANG_TIDY)
    if(APPLE AND CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        # Match the SDK's libc++ with the compiler's builtin headers in external clang-tidy.
        execute_process(COMMAND "${CMAKE_CXX_COMPILER}" -print-resource-dir
            OUTPUT_VARIABLE dj_clang_resources OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY)
        set(dj_lint_options "--extra-arg=-resource-dir=${dj_clang_resources}")
    endif()
    add_custom_target(lint
        COMMAND "${DJ_CLANG_TIDY}" -p "${CMAKE_CURRENT_BINARY_DIR}" ${dj_lint_options}
            ${DJ_CORE_CPP} ${DJ_COPY_SOURCE} ${DJ_TEST_SOURCES} ${DJ_APP_CPP} ${DJ_HARNESS_SOURCES} ${DJ_DEVICE_TESTS} ${DJ_BENCHMARK} ${DJ_SMART_BENCHMARK}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM)
endif()

if(DJ_ENABLE_SANITIZERS OR DJ_ENABLE_COVERAGE OR DJ_ENABLE_TSAN)
    if(NOT BUILD_TESTING OR NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang"
       OR NOT CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
        message(FATAL_ERROR "Coverage and sanitizers require tests and a Clang compiler with GNU flags")
    endif()
endif()

if(DJ_ENABLE_SANITIZERS OR DJ_ENABLE_TSAN)
    if(DJ_ENABLE_TSAN)
        set(sanitizer_options -fsanitize=thread)
    else()
        set(sanitizer_options -fsanitize=address,undefined -fno-sanitize-recover=all)
    endif()
    foreach(target dj_domain dj_engine dj_infrastructure)
        target_compile_options(${target} PRIVATE ${sanitizer_options})
    endforeach()
    target_compile_options(dj_tests PRIVATE ${sanitizer_options})
    target_link_options(dj_tests PRIVATE ${sanitizer_options})
endif()

if(DJ_ENABLE_COVERAGE)
    get_filename_component(llvm_compiler_directory "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
        execute_process(COMMAND xcrun --find clang++
            OUTPUT_VARIABLE xcode_compiler OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY)
        get_filename_component(llvm_compiler_directory "${xcode_compiler}" DIRECTORY)
    endif()
    find_program(DJ_LLVM_PROFDATA NAMES llvm-profdata HINTS "${llvm_compiler_directory}" REQUIRED)
    find_program(DJ_LLVM_COV NAMES llvm-cov HINTS "${llvm_compiler_directory}" REQUIRED)
    foreach(target dj_domain dj_engine dj_infrastructure dj_tests)
        target_compile_options(${target} PRIVATE -fprofile-instr-generate -fcoverage-mapping)
    endforeach()
    target_link_options(dj_tests PRIVATE -fprofile-instr-generate)

    set(test_binaries dj_tests)
    set(coverage_objects)
    if(TARGET dj_device_tests)
        # Instrument our application sources only. JUCE compiles its own sources into each target.
        set_property(SOURCE ${DJ_APP_CPP} ${DJ_HARNESS_SOURCES} ${DJ_DEVICE_TESTS}
            APPEND PROPERTY COMPILE_OPTIONS -fprofile-instr-generate -fcoverage-mapping)
        foreach(target dj_device_tests dj_cabin_check DjDesktop dj_hardware)
            target_link_options(${target} PRIVATE -fprofile-instr-generate)
        endforeach()
        list(APPEND test_binaries dj_device_tests dj_cabin_check)
        list(APPEND coverage_objects -object "$<TARGET_FILE:dj_device_tests>"
            -object "$<TARGET_FILE:dj_cabin_check>")
    endif()

    get_property(test_names DIRECTORY PROPERTY TESTS)
    set(profiles)
    foreach(name IN LISTS test_names)
        set(raw "${CMAKE_CURRENT_BINARY_DIR}/${name}.profraw")
        set_tests_properties(${name} PROPERTIES ENVIRONMENT "LLVM_PROFILE_FILE=${raw}")
        list(APPEND profiles "${raw}")
    endforeach()
    set(data "${CMAKE_CURRENT_BINARY_DIR}/dj-desktop.profdata")
    add_custom_target(coverage
        COMMAND "${CMAKE_COMMAND}" -E rm -f ${profiles} "${data}"
        COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure --no-tests=error
        COMMAND "${DJ_LLVM_PROFDATA}" merge -sparse ${profiles} -o "${data}"
        COMMAND "${DJ_LLVM_COV}" report "$<TARGET_FILE:dj_tests>" ${coverage_objects}
            "-instr-profile=${data}" "${CMAKE_CURRENT_SOURCE_DIR}/src"
        DEPENDS ${test_binaries}
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        VERBATIM)
endif()
