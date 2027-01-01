# DJ Desktop

Native offline DJ application in Phase 0, with a local macOS build and a pending Windows x64 hardware and build gate. Uses C++20, JUCE, CoreAudio and WASAPI.

- [Copia y recuperación de la biblioteca](docs/BIBLIOTECA.md#copiar-la-biblioteca-o-recuperar-una-copia)
- [Benchmark de 21 tareas y próximos pasos](docs/BENCHMARK.md)
- [Guía de uso en español, Numark y audífonos USB](docs/USO.md)
- [Pistas de Deezer con OpenDeezer, opcional](docs/OPENDEEZER.md)
- [Sync a mitad o doble](docs/PLAN_SYNC_RELATIVO.md) · [Onda de la pista completa](docs/PLAN_MINIATURA.md) · [Reanálisis de una pista](docs/PLAN_REANALISIS_PISTA.md)
- [Tempo fino y sugerencias de pista](docs/PLAN_TEMPO_SUGERENCIA.md)
- [Mezcla adaptativa, Sync, Hot Cues, pulsos y Scratch](docs/PLAN_MEZCLA_ADAPTATIVA.md)
- [Biblioteca, búsqueda, playlists y guardado de la sesión](docs/BIBLIOTECA.md)
- [Estudio de Compases para Mac · Crear sonidos, editar patrones, escuchar por PFL y enviar a un deck](docs/COMPASES.md)
- [Recordar el máster y la preescucha](docs/PLAN_SALIDA_GUARDADA.md)
- [Preescucha por otro dispositivo y controles agrupados](docs/PLAN_AUDIFONOS_USB.md)
- [Tiempo visible y altura de las ondas](docs/PLAN_ZOOM_ONDA.md)
- [Líneas de compás y cuatro indicadores por deck](docs/PLAN_LINEAS_COMPAS.md)
- [Rejilla de tempo y primer tiempo en Mac](docs/REJILLA.md)
- [Grabación continua del máster en Mac](docs/GRABACION_MASTER.md)
- [Navegación Browse, Load y arrastre](docs/PLAN_NAVEGACION.md)
- [Preparación de carpetas, tonalidad y ganancia](docs/PLAN_PREPARACION.md)
- [Recuperar BPM y tonalidades pendientes](docs/PLAN_REANALISIS.md)
- [Ecualizador y filtro de cada deck](docs/PLAN_EQ.md)
- [Scratch, Shift, límites de loop y doble Load](docs/PLAN_INERCIA.md)
- [Análisis temporal y primer tiempo automático](docs/PLAN_METRO.md)
- [Análisis de pista y carga MIDI](docs/PLAN_ANALISIS.md) · [Comparación funcional](docs/BENCHMARK.md)
- [Cabina y respuesta de la Mixtrack](docs/PLAN_MIXTRACK_RESPUESTA.md)
- [Native waveforms, MIDI and Browse/Load](docs/NUMARK_LIVE.md)
- [Current verification and pending checks](CHECKPOINT.md)
- [Approved two-deck design](docs/design/phase-0.html)
- [Separate Mixtrack Pro FX interactive proposal](docs/design/mixtrack.html) and [control guide](docs/design/mixtrack.md)
- [Approved file formats](docs/PHASE_0_FORMATS.md)

- [Product map](docs/PRODUCT.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Roadmap](docs/ROADMAP.md)
- [Phase 0 plan](docs/PHASE_0.md)
- [Engineering standards](AGENTS.md)
- [Multi-agent workflow](docs/AGENT_WORKFLOW.md)

## Build and test

Phase 0 builds a two-deck application with stereo output, local MP3, M4A and WAV import, independent transport and seek, channel faders and a crossfader. The local Mac build also includes dual waveforms, temporary folder browsing, a persistent local catalog, playlists and opt-in paused session restore, a Mixtrack Pro FX MIDI input and provisional LED feedback with editable bindings, effects, four-channel monitoring, an eight-bar clip editor with two lanes and continuous stereo master recording to WAV, and beat-grid editing. Hardware mapping remains provisional. The [Phase 0 plan](docs/PHASE_0.md) specifies the physical validation and platform acceptance criteria.

Use CMake 3.25 or newer and Ninja. Use Apple Clang on Apple Silicon and an x64 Visual Studio Developer PowerShell or Developer Command Prompt on Windows. From the repository root, prepare the pinned SQLite 3.55.0, Catch2 3.8.1 and JUCE 8.0.8 sources before configuring the app. See the [build guide](docs/BUILD.md) for platform tool setup and offline preparation.

```sh
python3 scripts/bootstrap.py Catch2 JUCE SQLite

cmake --preset debug
cmake --build --preset debug
ctest --preset debug

cmake --preset release
cmake --build --preset release
ctest --preset release
```

On Windows, use `py -3 scripts/bootstrap.py Catch2 JUCE SQLite` if Python is available through the launcher.

## Package and run locally

```sh
cmake --install build/release --prefix build/package/Transiciones
python3 scripts/source_package.py
```

The Mac app is installed at `build/package/Transiciones/DJ Desktop.app`. The source ZIP is in the same folder. Previous packages remain separate. Do not open another instance over an active session. Windows x64 builds use the same source and install commands on Windows, producing `build/package/Transiciones/DJ Desktop.exe`. Windows execution and physical controller validation remain pending. See [Windows verification](docs/WINDOWS.md) and [the checkpoint](CHECKPOINT.md) for actual results.

## Quality checks

With clang-format and clang-tidy on the path before configuring, run both checks from a Debug build.

```sh
cmake --build --preset debug --target format-check lint
```

For coverage, make Clang with the GNU driver, llvm-profdata and llvm-cov available. On macOS the coverage preset can use the Xcode LLVM tools. On Windows keep the x64 MSVC environment active so Clang can use the same SDK and runtime.

```sh
cmake --preset coverage
cmake --build --preset coverage
```

The macOS sanitizers preset runs the tests with AddressSanitizer and UndefinedBehaviorSanitizer.

```sh
cmake --preset sanitizers
cmake --build --preset sanitizers
ctest --preset sanitizers
cmake --preset tsan
cmake --build --preset tsan
ctest --preset tsan
```
