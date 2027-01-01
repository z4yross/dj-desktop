# 0002 · OpenDeezer como fuente opcional de pistas

Propuesta pendiente de aprobación de Kevin. AGENTS.md pide aprobación expresa para cualquier integración externa o uso de red, y este cambio es la primera.

## Problema

DJ Desktop solo carga archivos locales. Quien tiene su música en Deezer no puede mezclarla sin otro programa.

## Decisión

Hablar con [OpenDeezer](https://github.com/z4yross/OpenDeezer), un reproductor que el usuario ejecuta en el mismo equipo, por su API HTTP local. DJ Desktop busca, lista y descarga el archivo completo a una carpeta temporal. Después lo carga con `Session::load`, igual que un archivo elegido a mano. El motor de audio, el análisis y el MIDI no cambian.

- La función es opcional. No se crea ningún hilo ni conexión hasta abrir **Acciones… → OpenDeezer…**.
- Solo se aceptan direcciones de bucle local. El token de integración no sale del equipo.
- Las credenciales de Deezer se quedan en OpenDeezer. DJ Desktop guarda únicamente el token de integración, que el usuario puede retirar.
- No se añade ninguna dependencia. Se usa `juce::WebInputStream`, que ya forma parte de `juce_core`, y un lector JSON propio y acotado en el núcleo sin JUCE.
- No hay servidor, telemetría ni subida de datos. La aplicación sigue funcionando sin red.

## Alternativas

- **Integrar Deezer directamente.** Obligaría a guardar credenciales de Deezer y a mantener el descifrado en este proyecto. Descartada.
- **Reproducir por streaming con lectura parcial.** El deck necesita el PCM completo en memoria para análisis, loops y scratch. Descargar el archivo entero mantiene el contrato de carga del [ADR 0001](0001-native-baseline.md).
- **Añadir libcurl y una biblioteca JSON.** Dos dependencias nuevas para siete peticiones `GET`. Descartada.
- **Integrarlo como un origen más de la tabla de Biblioteca.** Encaja mejor a largo plazo, pero toca la tabla, el catálogo y el arrastre a los decks, y necesita diseño aprobado. Se deja como paso siguiente.

## Consecuencias

- `dj_infrastructure` gana el módulo `opendeezer`, sin JUCE y cubierto por pruebas unitarias. La capa de aplicación gana el adaptador HTTP, la preferencia de conexión y una ventana.
- Una pista de OpenDeezer es un archivo temporal. No entra en el catálogo y no sobrevive al cierre.
- Las condiciones de uso de OpenDeezer excluyen grabar o redistribuir el audio. La ventana no carga con la grabación del máster activa. Falta decidir si la grabación y Compases deben rechazar un deck que tenga una de estas pistas.
- La interfaz nueva no pasó por una propuesta de diseño. Sigue los estilos de la cabina, pero necesita la revisión habitual.
- El token se guarda en un archivo del perfil, legible solo por el usuario. Un almacén de credenciales del sistema sería más seguro y requiere código por plataforma.

## Evidencia

Ver [Verificación](../OPENDEEZER.md#verificación). No se ha compilado en macOS ni probado contra un OpenDeezer real.
