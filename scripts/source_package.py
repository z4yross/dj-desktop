"""Create a local, deterministic build-source ZIP without binaries or user files."""

from hashlib import sha256
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parents[1]
DESTINATION = ROOT / "build/package/Transiciones/DJ-Desktop-source.zip"
FILES = (
    "AGENTS.md", "README.md", ".clang-format", ".clang-tidy", ".editorconfig", ".gitignore",
    "CMakeLists.txt", "CMakePresets.json", "cmake/Desktop.cmake", "cmake/SQLite.cmake",
    "docs/PLAN_PULSOS_FX.md", "docs/PLAN_PROTECCION.md", "docs/PLAN_REVERB.md", "docs/PLAN_LOOP_ACTIVO.md", "docs/PLAN_SYNC_RELATIVO.md", "docs/PLAN_MINIATURA.md", "docs/PLAN_REANALISIS_PISTA.md", "docs/PLAN_TEMPO_SUGERENCIA.md", "docs/PLAN_MEZCLA_ADAPTATIVA.md", "docs/PLAN_BIBLIOTECA.md", "docs/design/biblioteca.md", "docs/design/biblioteca.html",
    "docs/PLAN_CABINA_DJ.md", "docs/design/cabina-dj.md", "docs/design/cabina-dj.html",
    "docs/PLAN_MIXTRACK_RESPUESTA.md", "docs/PLAN_NAVEGACION.md", "docs/AUDITORIA_AUDIO.md",
    "docs/PLAN_PREPARACION.md", "docs/PLAN_REANALISIS.md", "docs/PLAN_METRO.md", "docs/PLAN_AUDIFONOS_USB.md", "docs/PLAN_SALIDA_GUARDADA.md", "docs/design/decks-usb.html",
    "docs/PLAN_ZOOM_ONDA.md", "docs/PLAN_LINEAS_COMPAS.md", "docs/design/lineas-compas.html", "docs/PLAN_INERCIA.md", "docs/PLAN_EQ.md", "docs/design/analisis-carpeta.md",
    "docs/BENCHMARK.md", "docs/PLAN_SALTOS_COLA.md", "docs/design/saltos-cola.md", "docs/design/siguiente-cabina.md",
    "docs/PLAN_SELECCION_COMPASES.md", "docs/design/seleccion-compases.md",
    "docs/PLAN_VISTAS.md", "docs/design/vistas-decks.html", "docs/PLAN_PREPARACION_MEZCLA.md", "docs/PLAN_ROLL.md", "docs/design/preparacion-mezcla.md", "docs/PLAN_RESPALDO.md", "docs/PLAN_TRANSICIONES.md", "docs/ESTADO_TRANSICIONES.md", "docs/design/siguiente-preparacion.md", "docs/PLAN_ANALISIS.md",
    "docs/PLAN_REJILLA.md", "docs/REJILLA.md", "docs/design/beatgrid.html",
    "docs/PLAN_TEMPO.md", "docs/GRABACION_MASTER.md", "docs/PLAN_GRABACION_MASTER.md", "docs/design/grabacion-master.html",
    "docs/BIBLIOTECA.md", "docs/COMPASES.md", "docs/PLAN_COMPASES.md", "docs/PLAN_ESTUDIO_COMPASES.md", "docs/design/estudio-compases.html", "docs/design/compases.html", "docs/design/compases-crear.html",
    "scripts/verify_windows.py", "scripts/windows_kit.py", "docs/WINDOWS.md",
    "scripts/bootstrap.py", "scripts/source_package.py",
    "docs/USO.md", "docs/BUILD.md", "docs/PHASE_0.md", "docs/ROADMAP.md", "docs/PRODUCT.md",
    "docs/ARCHITECTURE.md", "docs/AGENT_WORKFLOW.md", "docs/adr/0001-native-baseline.md",
    "docs/OPENDEEZER.md", "docs/adr/0002-fuente-opendeezer.md",
    "docs/PHASE_0_FORMATS.md", "docs/design/mixtrack.html", "docs/design/mixtrack.md",
    "docs/NUMARK_LIVE.md", "docs/design/numark-native.md",
    "docs/design/README.md", "docs/design/phase-0.html",
)


def build_files():
    paths = [ROOT / item for item in FILES]
    for folder in ("src", "tests"):
        paths.extend(f for f in (ROOT / folder).rglob("*") if f.suffix in (".cpp", ".h"))
    for path in sorted(paths):
        if path.is_symlink() or not path.is_file() or ROOT not in path.resolve().parents:
            raise ValueError(f"Unexpected source path: {path}")
        yield path.relative_to(ROOT).as_posix(), path.read_bytes()


def package():
    destination = DESTINATION.parent
    destination.mkdir(parents=True, exist_ok=True)
    manifest = []
    archive = DESTINATION
    with ZipFile(archive, "w") as output:
        for name, data in build_files():
            output.writestr(ZipInfo(name), data, compress_type=ZIP_DEFLATED)
            manifest.append(f"{sha256(data).hexdigest()}  {name}\n")
        output.writestr(ZipInfo("SHA256SUMS"), "".join(manifest))
    with ZipFile(archive) as source:
        if source.testzip() is not None:
            raise ValueError("Source package failed its integrity check")
    print(f"{sha256(archive.read_bytes()).hexdigest()}  {archive.name}")


if __name__ == "__main__":
    package()
