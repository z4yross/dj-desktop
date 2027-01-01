# Pistas de Deezer con OpenDeezer

DJ Desktop puede buscar en el catálogo de Deezer y cargar una pista en un deck a través de [OpenDeezer](https://github.com/z4yross/OpenDeezer), un reproductor aparte que se ejecuta en el mismo equipo. Es una función opcional. Si no la abres, la aplicación no crea hilos, no abre conexiones y sigue funcionando sin red. La [decisión y sus alternativas](adr/0002-fuente-opendeezer.md) están en un ADR.

El inicio de sesión de Deezer vive solo en OpenDeezer. DJ Desktop nunca pide ni guarda tu correo, tu contraseña ni el ARL. Se identifica ante OpenDeezer con un **token de integración** que tú creas y que puedes retirar cuando quieras.

## Conectar

1. Abre OpenDeezer en este equipo e inicia sesión en Deezer.
2. En OpenDeezer entra en **Remote → Other apps → Another app**. Ponle un nombre, por ejemplo «DJ Desktop». Desmarca **See and control** y marca **Play audio elsewhere** y **Search and browse**. Pulsa **Create connection** y copia el token. Empieza por `odt_` y solo se muestra una vez.
3. En DJ Desktop abre **Biblioteca → Acciones… → OpenDeezer…**. La primera vez aparece **Conexión**. Pega el token y pulsa **Guardar y probar**.
4. La dirección habitual es `http://127.0.0.1:7655`. Si OpenDeezer eligió otro puerto porque ese estaba ocupado, escribe el que indique. Solo se aceptan `127.0.0.1`, `localhost` y `[::1]`. El token no sale de este equipo.

La opción **Search and browse** llega con la versión de OpenDeezer que añade la API para apps de DJ. En una versión anterior el token necesita **See and control** y **Play audio elsewhere**. Funciona igual, pero concede más permisos de los necesarios.

## Buscar y cargar

- Escribe en el cuadro de búsqueda y pulsa Intro o **Buscar**. Verás pistas y, debajo, listas.
- **Mis listas** muestra tus listas de Deezer. Ábrelas con doble clic o Intro. **Favoritas** muestra tus pistas marcadas.
- Elige una pista y pulsa **Cargar A** o **Cargar B**. La pista se descarga completa a una carpeta temporal y entra en el deck por el mismo camino que un archivo local. El análisis de BPM y tono, la onda, Sync, los pads y el controlador MIDI funcionan igual.
- El avance de la descarga aparece en la ventana y en el pie de la cabina. **Cancelar descarga** la detiene y borra lo recibido.
- La ventana es independiente. Puedes dejarla abierta mientras mezclas.

El deck de destino debe estar en pausa. Si empieza a sonar mientras llega el archivo, la pista queda descargada y se carga al volver a pulsar con el deck en pausa. No hay sustitución de un deck en reproducción desde esta ventana.

## Qué significa cada aviso

| Aviso | Qué hacer |
|---|---|
| OpenDeezer no responde | Abre OpenDeezer en este equipo y revisa el puerto en **Conexión**. |
| Falta el token | Crea la conexión en OpenDeezer y pega el token. |
| OpenDeezer rechazó el token | El token es incorrecto o se retiró. Crea una conexión nueva. |
| Al token le faltan permisos | Vuelve a crearlo con búsqueda y audio. |
| OpenDeezer no tiene sesión de Deezer | Inicia sesión en OpenDeezer. |
| La cuenta solo recibe un avance de 30 segundos | Esa cuenta no tiene derecho a la pista completa. El avance no se carga ni se guarda. |
| Pista no disponible para esta cuenta o país | Elige otra versión de la pista. |
| OpenDeezer está ocupado | Has pedido muchas pistas seguidas. Espera unos segundos. |
| La descarga se interrumpió | Vuelve a pulsar Cargar. No queda ningún archivo parcial. |

## Qué se guarda

- **Conexión.** La dirección y el token se guardan en `opendeezer-v1.json`, junto a las demás preferencias del perfil local. El token no se escribe en registros ni mensajes. La copia de ajustes de `dj_catalog_copy --settings` no lo incluye.
- **Audio.** Cada pista se descarga una vez por sesión a `DJ Desktop OpenDeezer` dentro de la carpeta temporal del sistema. El nombre lleva artista, título, identificador y formato recibido, por ejemplo `Artista - Título [dz-3135556 MP3_320].mp3`. Al superar 2 GB se borran las más antiguas. La carpeta se vacía al cerrar la aplicación y también al abrir la ventana por primera vez, por si un cierre anterior no terminó bien.
- **Biblioteca.** Estas pistas no se añaden al catálogo. Una sesión guardada o un historial que las incluya no podrá reabrirlas después de cerrar.

## Límites

- Se pide siempre MP3 a 320 kbps. Los decks no leen FLAC. Si la suscripción solo permite 128 kbps, se carga esa calidad.
- No grabes estas pistas. Las condiciones de uso de OpenDeezer excluyen grabar o redistribuir su audio. Con la grabación del máster activa, la ventana no carga pistas. Iniciar una grabación con una pista de OpenDeezer ya cargada todavía no se impide. Hazlo solo con material propio.
- OpenDeezer limita las descargas simultáneas y las peticiones seguidas. Cargar los dos decks a la vez funciona. No hay precarga de listas.
- No se leen BPM, tono ni ganancia de Deezer. Los calcula DJ Desktop como con cualquier archivo.

## Contrato con OpenDeezer

Toda la comunicación está en [`src/infrastructure/opendeezer`](../src/infrastructure/opendeezer). `Protocol` contiene rutas, permisos y códigos de error. `Client` hace las llamadas sobre el puerto `Transport`. `TrackCache` nombra y limpia los archivos. El adaptador HTTP de JUCE es [`OpenDeezerHttp`](../src/app/OpenDeezerHttp.cpp). Todas las peticiones son `GET` con `Authorization: Bearer <token>`.

| Ruta | Uso |
|---|---|
| `/api/session` | Permisos del token |
| `/api/auth/status` | Sesión de Deezer en OpenDeezer |
| `/api/search?q=` | Búsqueda de pistas y listas |
| `/api/library/playlists` | Tus listas |
| `/api/playlist/{id}` | Pistas de una lista |
| `/api/library/tracks` | Tus favoritas |
| `/api/stream/{id}?q=mp3_320` | Archivo de audio completo |

Las cabeceras `X-OpenDeezer-Format` y `X-OpenDeezer-Preview` indican el formato entregado y si es un avance. La referencia completa está en la documentación de OpenDeezer.

## Verificación

Windows 11 x64 con MSVC 14.40 y CMake 4.4. Sin Mac disponible.

- Los 19 casos `[opendeezer]` pasan compilados con MSVC `/W4 /WX` y con GCC 16 y las opciones de advertencia del proyecto. Usan respuestas inventadas y un transporte simulado, sin red. Se compilaron fuera de `dj_tests`, porque en este equipo `dj_tests` no compila por errores previos en otros archivos.
- `DJ Desktop.exe` y `dj_cabin_check` compilan y enlazan con este cambio. Los archivos nuevos no producen advertencias con `/W4 /WX`. Otros archivos del proyecto sí las tenían antes de este cambio.
- El adaptador HTTP se comprobó contra un servidor local de prueba con datos numéricos. Cubre la descarga completa, el avance rechazado, el token incorrecto, el puerto cerrado, el corte a mitad y la cancelación.
- Pendiente. Compilar y ejecutar en macOS, abrir la ventana y cargar en un deck a mano, probar contra un OpenDeezer real, el arnés de cabina y el formato con clang-format 19.1.7. Aquí se usó la versión 17.
