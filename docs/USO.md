# Primera mezcla con DJ Desktop

Abre [DJ Desktop para Mac](../build/package/Transiciones/DJ%20Desktop.app). Si ya tienes abierta una versión anterior, termina la sesión y ciérrala antes de abrir la nueva. La aplicación inicia con los decks vacíos. En el primer inicio, si hay una salida predeterminada compatible, verás su nombre, el par del máster, la frecuencia y el tamaño de búfer en la cabecera.

Al abrir, la cabina muestra las dos ondas encima de los decks, el mezclador y los efectos en el centro y la biblioteca debajo. Usa **Cabina** para volver a los decks o el botón de ampliación de la biblioteca para ver más filas. Arrastra una fila a un deck en pausa para cargarla. **Compases** abre el montaje y conserva la biblioteca debajo.

## Preparar una transición

1. Abre el selector de segundos y altura de las ondas. En **Color** elige **Por bandas**. Los graves usan el color del deck, los medios se aclaran y los agudos destacan en el borde. Vuelve a **Por deck** para recuperar el color uniforme. Puedes cambiarlo mientras mezclas. No hace falta reanalizar tu biblioteca.
2. Busca los corchetes de los loops guardados en la miniatura y en la onda grande. Pasa el puntero por una marca para consultar su posición. El verde menta identifica el loop activo. **Marcas → Mostrar loops guardados** oculta o muestra los demás. Ambas preferencias se recuerdan al abrir la app.
3. Haz clic derecho o Control + clic en la **miniatura** del deck que está sonando y elige **Marcar salida aquí**. Haz lo mismo en el otro deck para **Marcar entrada aquí**. También puedes enfocar la miniatura y pulsar **Mayús + F10** para usar la posición del cursor de reproducción. El menú conserva el instante en que lo abriste. Para cambiar una marca, colócala de nuevo o quítala en el mismo menú. La entrada debe preceder a la salida.
4. En **Biblioteca → Acciones… → Sugerir siguiente con A** o **con B**, consulta la [energía estimada](BIBLIOTECA.md#sugerir-la-siguiente-pista). Las marcas te sirven como referencia para mezclar a mano. Tú eliges cuándo cargar, reproducir y mover el crossfader.

## Cambiar la vista de los decks

Elige una de las tres vistas **debajo del crossfader**. Cambian los dos decks a la vez. Puedes hacerlo con la pista sonando. Las ondas, el mezclador, la posición de reproducción y el loop activo permanecen en su sitio.

| Vista | Cuándo usarla |
|---|---|
| **Básica** | Para mezclar con un plato más grande, el fader de tempo, su rango, CUE, Play, SYNC y el loop. |
| **Pads + FX** | Para tocar los ocho pads con más espacio. Incluye selección de banco, Atajos, Shift, Scratch, Inicio y los botones de tempo. |
| **Completa** | Para tener todos los controles, incluidos Tap y Key. Es la vista inicial. |

En cualquiera de las tres, usa **FX A** o **FX B** bajo el deck. Ambos muestran el mismo efecto, duración y nivel Wet/Dry. Si cambias uno de esos ajustes se refleja en ambos lados. **Mantén** aplica el efecto mientras lo pulsas y **Fijar A** o **Fijar B** lo deja activo solo en ese deck. El EQ global está junto al selector de vista.

La última vista se guarda en este equipo al elegirla. Si no se puede guardar, la app lo avisa y mantiene la vista durante esa sesión. Si falta la preferencia o está dañada, arranca en **Completa**.

## Preparar la primera mezcla

Para ajustar el tempo y señalar el primer tiempo de una pista, consulta [Rejilla de tempo](REJILLA.md). La rejilla no inicia la reproducción ni alinea los decks automáticamente.

Para guardar una mezcla continua, consulta [Grabación del máster](GRABACION_MASTER.md). Selecciona una carpeta local y comienza y detén la grabación explícitamente.

Para guardar un fragmento y pasarlo a un deck, abre **Compases** en la cabecera. La [guía de grabación y edición](COMPASES.md) explica la marca del primer tiempo, los cuatro carriles y la carga en pausa. **Volver a cabina** devuelve la cabina y mantiene la captura en curso.

## Pistas de Deezer

Si usas [OpenDeezer](OPENDEEZER.md) en este equipo, **Biblioteca → Acciones… → OpenDeezer…** abre una ventana para buscar en Deezer y cargar una pista en un deck en pausa. Es opcional y no cambia nada si no la abres.

## Archivos protegidos

Cuando el sistema confirma la protección de una canción, verás **DRM** en BPM y **Archivo protegido (DRM)** al seleccionarla. La pista sigue en tu carpeta y en las listas. Sus datos musicales quedan sin calcular. No se puede cargar ni reanalizar. El reanálisis completo la omite, sin contarla en el total ni como error. Puedes añadir una copia local autorizada sin protección.

Esta versión actualiza el catálogo al esquema 12 y las marcas al 4. Si quieres conservar la posibilidad de volver a TempoFino, guarda una copia privada de la carpeta Library con DJ Desktop cerrado antes de abrir esta versión.

## Reanalizar una canción

Haz **clic derecho** o **Control + clic** en la canción y elige **Reanalizar esta pista**. Con el teclado, selecciona la fila y pulsa **Mayús + F10**. Abrir el menú no inicia el análisis. Esc lo cierra. El pie muestra el resultado y la fila cambia de aspecto mientras se procesa. Si ya hay un análisis o una importación, espera a que termine.

El nuevo análisis se aplica al cargar de nuevo la pista. No se interrumpe la música ni se borran el loop, las marcas o la rejilla manual. Si quieres quitar una corrección manual, usa Rejilla. Para una pista que solo has abierto desde una ubicación temporal, el resultado permanece en esa vista hasta salir de la carpeta. Las pistas de Biblioteca conservan sus datos al cerrar.

## Volver a analizar todo

Abre **Biblioteca → Acciones… → Reanalizar toda la biblioteca**. El análisis omite las pistas protegidas y recorre el resto de la biblioteca aunque tengas una búsqueda o una lista activa. Si solo exploraste la carpeta, primero usa **Guardar carpeta**. Espera a que termine una importación o análisis activo para lanzar otro. El análisis no recarga ni detiene los decks que estás usando. Vuelve a cargar la pista para ver la nueva medición. Las marcas manuales se conservan.

## Navegar y cargar pistas

Arrastra una o varias carpetas o canciones desde Finder o el Explorador a Biblioteca. Un grupo abre **Lote temporal** y analiza también las subcarpetas. Una sola canción abre su carpeta y queda seleccionada. Usa **Subir** para volver dentro de la ubicación elegida. Abrir o seleccionar no reproduce ni guarda la pista.

La tabla muestra canciones antes que carpetas. Empieza por BPM ascendente. Pulsa **BPM**, **Tono** u otro encabezado y vuelve a pulsarlo para invertir el orden. Gira Browse para seleccionar. Pulsa Browse para entrar en una carpeta y usa Load 1 o Load 2 para cargar una pista en A o B. Si has seleccionado una carpeta, el aviso de Load te indica que pulses Browse. Si hay una pista seleccionada, comprueba el aviso Load 1 → A o Load 2 → B en la cabina. Indica la carga o explica por qué se ha bloqueado. El deck se queda en pausa. Al llegar a la primera canción, seguir girando hacia atrás mantiene la selección ahí, incluso con Shift. Para cambiar de origen desde la raíz de la biblioteca acoplada sin búsqueda, mantén **Shift** y pulsa **Browse**. Suelta Shift, gira para elegir y pulsa Browse para abrir. Repite **Shift + pulsar Browse** para cancelar. Consulta [Navegación](PLAN_NAVEGACION.md).

La onda superior azul sigue A y la naranja sigue B. Abre el selector superior **8 s · 100 %**. En **Ondas visibles** elige **A y B**, **Solo A** o **Solo B** para ampliar una pista. En **Canales por pista** elige **Una onda combinada** o **Dos ondas L y R**. Son ajustes independientes del tiempo y de la altura del dibujo. La vista combinada conserva los picos de ambos canales. Una fuente mono siempre tiene una sola onda. La vista inicial adapta los canales al espacio disponible hasta que eliges. Los ajustes de onda duran esta sesión. Las miniaturas, las luces, ambas rejillas y el sonido siguen activos. El cabezal central está fijo. Con una rejilla anclada, cada compás tiene una línea vertical en la onda superior. El resumen muestra las mismas divisiones y las agrupa solo si quedan demasiado juntas. En el centro de la cabecera, a la derecha de **Máster**, hay dos filas de cuatro luces. La fila azul sigue al deck A y la naranja al B. Una luz rellena sigue el tiempo del compás detectado o marcado. Si solo se conoce el pulso, avanza un contorno y cada cuatro golpes aparece una división provisional con trazos largos. Si solo hay BPM, ambas ondas muestran guiones con borde oscuro y marcas huecas iguales bajo la señal. La guía parte del segundo cero y no interviene en Sync. Ninguna de estas dos guías provisionales identifica el primer tiempo. Las líneas del resumen se agrupan solo cuando falta espacio. En ventanas estrechas, las luces se mantienen centradas sobre la salida de audio. Si no hay una referencia de primer tiempo, usa **Rejilla → Marcar aquí** en el primer golpe de un compás. En la franja de cada onda, la marca grande distingue el primer tiempo estimado o corregido. Al cargar una pista, las líneas de pulso se muestran sin números hasta que se detecte o marques el primer tiempo del compás. Si la estimación no coincide, usa **Rejilla A/B**. Las correcciones guardadas tienen prioridad. [Qué se analiza al cargar](BENCHMARK.md).

## Elegir dónde escuchar

| Quieres usar | Conexión y selección |
|---|---|
| Altavoces del equipo | En **Salida**, elige los altavoces del Mac o PC. |
| Audífonos USB | Conéctalos al computador. Abre **Salida**, pulsa **Actualizar** si es necesario y elige los audífonos por su nombre en **Preescucha**. Si los seleccionas como máster, recibirán la mezcla del público. |
| Numark Mixtrack Pro FX y altavoces | Conecta la consola por USB al computador. Los altavoces amplificados o el amplificador se conectan a la salida RCA trasera. Elige la interfaz de audio de la consola en **Salida** si el sistema la ofrece. |
| Audífonos con conector analógico en la Numark | Usa uno de los conectores frontales de 3,5 o 6,35 mm. Elige la interfaz de la consola y comprueba el par de canales correspondiente. La detección de la interfaz no identifica qué conector analógico tiene un cable insertado. |

La [guía oficial de la Mixtrack Pro FX, páginas 7 a 11](https://cdn.inmusicbrands.com/Numark/vAC9uYWEnT/mtprfx/MixTrackProFX-UserGuide-v1.2.pdf#page=7) describe los conectores y las funciones de la controladora. El mapa físico de sus canales en DJ Desktop queda por verificar en el equipo de uso.

1. Baja el volumen de escucha antes de probar una ruta nueva. Conecta el dispositivo y abre **Salida**. Si la lista no cambia, pulsa **Actualizar**.
2. Elige el dispositivo. Cuando solo ofrece un par estéreo se propone automáticamente. Si ofrece más, selecciona el par que corresponda a tu conexión. Los números por sí solos no identifican RCA ni auriculares.
3. Puedes dejar **Frecuencia** y **Búfer** en automático. La cabecera de la cabina muestra los valores que se obtuvieron al abrir la ruta. Los ajustes manuales dependen del dispositivo y pueden afectar a otras aplicaciones que lo utilicen.
4. Pulsa **Aplicar** o **Conectar**. Si cambias el máster o activas o desactivas su par 3–4, ambos decks quedan en pausa. Cambiar únicamente los audífonos externos mantiene el máster. Comprueba la cabecera antes de pulsar **Reproducir**.
5. Para dejar la app sin salida selecciona **Desconectar** y luego **Aplicar**. **Mantener** revoca la solicitud y **Cancelar** descarta el cambio. Al retirar un dispositivo, vuelve a elegir la salida y reanuda manualmente.

### Recordar la salida

Elige el dispositivo del máster y el par de preescucha una vez y pulsa **Aplicar** o **Conectar**. Conéctalos antes de abrir DJ Desktop la próxima vez. La app recupera el máster, sus canales, la frecuencia, el búfer y la preescucha. En automático, la frecuencia y el búfer se negocian de nuevo. Los decks siguen en pausa.

Si faltan los audífonos o cambia el nombre de uno de los canales guardados, solo se abre el máster. Si la app no reconoce el máster guardado, queda sin salida y evita pasar el sonido a los altavoces del Mac. La elección se conserva para el siguiente arranque. Para recuperar la ruta sin reiniciar, conecta el dispositivo, abre **Salida**, pulsa **Actualizar** y confirma la selección. **Desconectar → Aplicar** guarda la decisión de arrancar sin salida. **Cancelar** conserva la última elección confirmada.

**Qué indican PFL y MIDI**. PFL permite escuchar el deck antes de su fader. Para preparar B mientras suena A, baja el fader de B, pulsa **PFL B** y ajusta **Cue vol**. **Cue mix** combina la preescucha con el máster. El borde amarillo indica el foco de teclado. Si aparece **sin ruta**, falta una salida de preescucha. El botón **MIDI** en azul indica que hay una entrada del controlador conectada. Ábrelo para ver los mensajes de los mandos o configurar sus asignaciones.

### Máster por el Mac y audífonos en la Numark

1. Conecta los audífonos al frontal de la Mixtrack Pro FX y baja **Cue Gain**. En **Salida** deja el máster en **MacBook Pro Speakers** y el par **1–2**. Mantén la frecuencia y el búfer actuales.
2. En **Preescucha** elige **3–4 · MixTrack Pro FX** y pulsa **Aplicar**. Comprueba que la ruta activa indica 3–4. En la [guía de canales de la Mixtrack Pro FX](https://opendj.app/docs/controllers/numark-mixtrack-pro-fx), 1–2 corresponde a la salida principal de la consola. Evita ese par para la escucha privada. Si solo aparece 1–2, mantén la preescucha desactivada y revisa la interfaz antes de mezclar.
3. Para preparar B con A al aire, baja el fader de B, activa el botón de audífonos de B en el mezclador (**PFL B**), desactiva **PFL A** y pulsa Play en B. Lleva **Cue Mix** hacia CUE y sube **Cue Gain** poco a poco. En pantalla también puedes usar **Cue mix** y **Cue vol**. El botón CUE junto a Play sirve para el punto de retorno.
4. Para la próxima apertura se guarda la ruta elegida. Vuelve a activar PFL en el deck que quieras escuchar. Si la consola se desconecta, la preescucha se apaga y el máster continúa por el Mac.

### Numark para el público y audífonos USB para preparar la pista

1. Conecta ambos al Mac. En **Salida** elige la Numark como máster y selecciona el par conectado a los altavoces, normalmente 1–2. Verifícalo a volumen bajo.
2. En **Preescucha** selecciona los audífonos por su nombre, canales 1–2. Pulsa **Aplicar**. Si el aviso dice que se pausarán los decks, haz el cambio entre canciones. Para cambiar solo los audífonos externos conserva el máster, su par, la frecuencia y el búfer.
3. Con A al aire, baja por completo el fader de B antes de darle Play. Activa **PFL B**, deja **PFL A** apagado y gira **Cue mix** hacia la izquierda. Sube **Cue vol** poco a poco. Así puedes buscar en B sin que se oiga por la Numark. Al mezclar, abre el fader de B y ajusta el crossfader.
4. Los audífonos USB dependen del Mac. El control físico de volumen de auriculares de la consola podría actuar solo sobre sus conectores. Usa **Cue vol** en pantalla.
5. Si se desconectan los audífonos, el máster sigue activo. Vuelve a elegirlos en **Salida** y activa PFL. Si se pierde el máster se detienen los dos decks. No se elige automáticamente otro dispositivo.

Si el máster también sale por la Numark, usa **Misma interfaz · Canales 3–4** cuando esté disponible con el máster en 1–2. Para trabajar sin preescucha elige **Desactivada**. La preescucha externa admite tasas de 32 a 96 kHz y búferes de hasta 4096 muestras. Su retardo depende de ambos dispositivos y de la cola de adaptación. La prueba física de los pares y de la latencia sigue pendiente.

## Cargar y controlar los decks

**Shift + −** invierte la reproducción del deck mientras mantienes pulsado el botón − de Tempo. En el Mac mantén Mayús al pulsar − en pantalla. Suelta − para seguir hacia delante desde donde llegaste. Al mantener −, el botón + acelera la reversa incluso con Shift pulsado. Suelta + para retirar el empuje sin cambiar de dirección. Suelta Shift y pulsa **Loop** para repetir hacia atrás el tramo anterior al cursor. Al llegar al inicio del loop vuelve al final del mismo intervalo. ½ y ×2 conservan la entrada del loop y el sentido de reproducción. Con Shift + Loop se recupera el loop guardado desde su extremo final si sigues en reversa. Sin loop se queda en silencio al llegar a cero hasta que sueltes −. Si el deck está pausado, el gesto no lo arranca. Para cambiar el rango pulsa el botón **±8 %**, que alterna con **±16 %** y **±50 %**.

**Shift + CUE** borra el punto de retorno del deck sin mover la pista. En pantalla mantén Mayús y pulsa **CUE** junto a Play. Si no hay punto guardado, la posición se mantiene. El siguiente CUE durante la reproducción vuelve al inicio dentro de los límites del loop. Para ir al comienzo usa **Inicio**. Los puntos de los pads se borran por separado con **Shift + pad**. Los botones de audífonos del mezclador controlan la preescucha PFL.

Cada deck agrupa el tempo en el extremo exterior. Scratch e Inicio quedan junto al plato, con CUE, reproducción y SYNC debajo. Loop y Pads están junto al mezclador central. Ambos decks conservan sus botones y atajos.

1. Pulsa **Cargar** en A o arrastra un archivo sobre ese deck. Haz lo mismo con B. El USB de almacenamiento debe estar montado en Finder o el Explorador. Elige un archivo local autorizado cada vez. El botón Carpeta permite abrir una lista local por separado. DJ Desktop no copia tus pistas.
2. Elige **MP3**, **M4A con AAC** o **WAV** con PCM entero de 16, 24 o 32 bits o Float32. El archivo debe ser local, sin protección, mono o estéreo a 44,1 o 48 kHz. En Mac también puedes abrir MP3 de 32 kHz, que verás a 48 kHz por la conversión en memoria. MP3 y M4A dependen del códec del sistema y admiten hasta 512 MiB por archivo. En macOS el lector también admite ALAC dentro de M4A cuando el sistema lo permite. El límite por archivo es de 24 millones de frames, unos 9 min 04 s a 44,1 kHz u 8 min 20 s a 48 kHz. No basta con cambiar la extensión de un archivo. La app avisa si la pista no se puede abrir.
3. Espera **Listo** y pulsa **Reproducir**. La barra de posición permite saltar dentro de la pista. **Inicio** vuelve a cero. Pausa el deck antes de sustituir su pista. **Cancelar** durante la carga deja el deck vacío.
4. Ajusta los niveles A y B. El crossfader a la izquierda deja pasar A y a la derecha B. En el centro cada deck aporta la mitad de su amplitud después de su fader. Para conservar A/B usa Última sesión… en la biblioteca.
5. Usa Tab y Mayús+Tab para recorrer controles, las flechas para ajustar deslizadores y Espacio para activar el control o deck enfocado. Escape cierra el diálogo de salida.

El pie muestra los percentiles de tiempo de procesamiento de los bloques de audio de la ruta activa y los XRuns que comunica el sistema. Estas mediciones no indican el retraso físico entre pulsar un botón y oír la señal.

### Escribir el tempo de reproducción

Haz doble clic en el número grande de BPM o enfócalo y pulsa **F2**. Escribe, por ejemplo, **79,00** o **79.00**. Las flechas ↑ y ↓ cambian el borrador en 0,01 BPM. **Intro** aplica exactamente el tempo introducido dentro del rango disponible y sale de Sync. **Esc**, salir del campo o cargar otra canción descartan el borrador. Para corregir el BPM de origen usa **Rejilla**.

### Ajustar el tempo con precisión

Pulsa el porcentaje de Tempo del deck y elige **−0,01 %**, **+0,01 %** o **Centrar**. También puedes poner el foco en ese porcentaje o en el fader y usar **Opción + ↑/↓** en Mac o **Alt + ↑/↓** en Windows. Esc cierra el panel. Cada paso cambia el tempo en 0,01 puntos porcentuales del original, unos 0,012 BPM a 120 BPM. La posición base se ve en el panel. El porcentaje exterior también refleja el bend temporal. Un ajuste manual sale de Sync y la consola retoma el control al alcanzar el nuevo valor.

El rango inicial es ±8 %. El botón de rango permite ±16 % y ±50 %. Un movimiento normal en el mapeo MIDI de 128 valores cambia unos 0,15 BPM a 120 BPM en ±8 %. Las dos posiciones centrales representan cero. Los botones bajo el fader son temporales. **+** empieza en +0,5 % y en medio segundo llega al +10 % del tempo original. Mantenerlo pulsado conserva ese empuje. Con el fader centrado, una pista de 120 BPM llega a 132 BPM. Al soltar vuelve al ajuste vigente del fader. **−** frena un 4 %. El límite global de velocidad sigue siendo ±60 % y **Shift + +** mantiene su función de Key fuera de la reversa sostenida.

## Preparar la cola

En Biblioteca haz clic derecho en una canción guardada y elige **Añadir a continuación**. En **Orígenes → A continuación** puedes cambiar su orden, quitar una aparición o cargar la fila seleccionada en A o B. La cola se conserva al cerrar y cada carga es manual. Consulta [Cómo cambiar el orden y quitar pistas](BIBLIOTECA.md#la-cola-a-continuación).

## Elegir la siguiente pista

Con una pista con tempo en un deck, entra en la biblioteca guardada y elige **Acciones → Sugerir siguiente con A** o **con B**. Repite la misma acción para recorrer hasta tres canciones distintas. **Con A · 2/3** indica que estás viendo la segunda de las tres opciones para A. Después de la última vuelves a la primera.

El pie muestra la diferencia de BPM respecto al deck y la relación entre tonalidades. Puedes usar **Añadir a continuación** o cargar tú mismo la pista. Pedir sugerencias nunca inicia la reproducción ni modifica el orden de la cola. Consulta [cómo se eligen](BIBLIOTECA.md#sugerir-la-siguiente-pista).

La carpeta abierta es temporal. Para guardar referencias, organizar listas y recuperar A/B, consulta [Biblioteca local](BIBLIOTECA.md). Cmd+F enfoca Buscar. En la biblioteca guardada usa **Acciones… → Reanalizar pistas sin BPM o tono** para volver a analizar pistas sin BPM o tonalidad. Las pistas completas conservan sus valores.

1. En **Acciones…** elige **Carpetas…** o **Abrir pistas…**. Usa ⌘/Ctrl + clic para marcar elementos, Mayús + clic para un rango y Esc para limpiar. En **Acciones…** guarda la selección, la carpeta o el lote. El avance aparece al pie de Orígenes.
   Confirma **Guardar referencias** para incluir subcarpetas y preparar pistas en segundo plano. La aplicación guarda los resultados en el [catálogo local](BIBLIOTECA.md). Al cargar, comprueba la tonalidad estimada y la compensación automática en el detalle de la pista. Puedes desactivarla desde **Acciones… → Ganancia automática al cargar** para las próximas cargas. Si no hay evidencia suficiente, el dato correspondiente puede quedar sin determinar.
2. En **Buscar** escribe parte del nombre o selecciona con las flechas. La pista elegida se resalta en la tabla, tanto en la vista acoplada como en la ampliada. Seleccionar una pista no la reproduce.
3. Si está sonando A, usa **Cargar B** y comprueba el título y la onda antes de dar Play. Si quieres sustituir A en reproducción, puedes usar el doble Load descrito abajo. Una muestra activa o el plato retenido en Scratch también protegen la pista. **Anterior** recupera la carga anterior de ese mismo deck cuando está disponible.

## Conectar la Mixtrack Pro FX

La entrada MIDI se abre automáticamente cuando el sistema ofrece la Mixtrack Pro FX. Si hay un único par inequívoco de entrada y salida MIDI de este modelo, la app inicia la identificación y envía estados de luces para transporte, Scratch, loop, modos, pads, selección de FX, PFL y medidor. Sin salida MIDI compatible no hay retorno de luces. La correspondencia física sigue pendiente de comprobar. La salida de audio se configura aparte. Algunos mandos analógicos, como la ganancia de micrófono, pueden carecer de datos MIDI. La app no lee esas posiciones ni detecta cables analógicos.

- El mapa inicial incluye Browse y Load. Si tu unidad responde de otro modo, entra en **MIDI → Configurar Browse y Load** con la consola conectada. Gira Browse una muesca a la derecha y una a la izquierda, pulsa y suelta Browse, luego Load A y Load B. Revisa los canales y los posibles conflictos antes de pulsar **Asignar**. El asistente acepta giros relativos 1/127 y 65/63. Puedes cancelar para mantener el mapa actual.
- Usa **Guardar mapa…** para conservar el perfil local `.djmap`. Al volver a abrir la aplicación usa **Abrir mapa…**. Cada inicio usa el mapa preliminar. Abrir un perfil sustituye el mapa. Si un perfil conserva el giro Browse de fábrica pero le falta Load, recuperamos solo los botones de carga cuyas notas estén libres. El archivo en disco no cambia. En perfiles antiguos pueden faltar Scratch, ½ o ×2. Vuelve a aprender las acciones que falten y guarda el resultado con un nombre distinto para conservar tu perfil anterior.
- Gira **Browse** para elegir la siguiente pista. Mantén Shift en la consola para saltar de cinco en cinco. Pulsa Browse para entrar en una carpeta y **Load** en el lado deseado para cargar una pista. El deck espera a que pulses Play.
- Para reemplazar una pista que suena, selecciona la nueva y pulsa y suelta **Load 1** o **Load 2** dos veces en 0,6 segundos, sin cambiar la selección. También funciona con **Cargar A** y **Cargar B** en la Biblioteca. El primer toque muestra «Pulsa Load otra vez para reemplazar». Confirma con el mismo botón sin alternar entre consola y pantalla. Al segundo toque, la pista actual sigue sonando hasta que la nueva esté lista. La nueva queda al inicio en pausa. Si falla la lectura o cambias la posición antes de confirmar, se conserva la anterior. Los controles MIDI personalizados que solo envían un pulso sin soltar no sirven para confirmar la sustitución.
- Para los demás controles, elige grupo, acción y tipo en **MIDI**, pulsa **Aprender**, mueve el mando, revisa el evento y confirma. El panel muestra el último mensaje recibido. El aprendizaje suspende las acciones MIDI mientras está activo. Un evento sin asignación no mueve el motor.
- Para evitar saltos, acerca cada mando absoluto a la posición solicitada en el pie. Es el porcentaje del recorrido físico, incluida la inversión si la elegiste. Un triángulo señala la posición pendiente en las perillas. Una vez alcanzado el objetivo, el siguiente movimiento se aplica. Un cambio con ratón o teclado vuelve a exigir coincidencia en ese mando.

## Leer las ondas y mezclar

Un **loop activo** se reconoce por el botón de duración verde menta, el título «Loop activo» y una franja del mismo color entre sus extremos en las dos ondas. Una pequeña marca en U señala los intervalos más cortos sin ampliar su duración. «Loop guardado» sin franja indica que el intervalo está disponible para recuperar.

La miniatura muestra toda la canción. La parte intensa representa la energía media de los dos canales. Los picos se ven como un fondo tenue. Las líneas, marcas de cue y cursor conservan sus posiciones. El zoom vertical solo afecta a las ondas grandes. Dos canciones con los mismos BPM pueden recorrer la pantalla a distinta velocidad si tienen pitch diferente, porque la escala es tiempo del archivo.

**Sync** ajusta únicamente el deck que pulsas. Escoge el objetivo alcanzable más cercano a su tempo actual entre el tempo del otro deck, la mitad y el doble. Con A a 80 y B a 158, Sync en A lleva A a 79 y muestra **÷2**. Si en cambio partes de 80 y 158 y pulsas Sync en B, B pasa a 160 y muestra **×2**. En estas relaciones, un pulso de la lenta coincide con dos de la rápida. Las luces de cada deck siguen contando sus propios pulsos. No hace falta que enciendan la misma casilla. El indicador de fase necesita una referencia de pulso. La sincronización no corrige una rejilla analizada con un BPM equivocado.

Cuando una pista tiene tempo variable, Sync compara los golpes que rodean la posición actual. Alinea el deck elegido solo si los dos próximos pulsos comunes se prevén a 10 ms o menos entre sí. Si falta una marca, conserva **Solo BPM**. El ajuste es puntual. Si las pistas vuelven a separarse, el indicador deja de mostrar fase. Marcar el tempo con Tap cancela una alineación pendiente aunque introduzcas el mismo BPM.


- La onda superior corresponde a A y la inferior a B. Comparten escala. El cabezal blanco marca la posición que informa el motor. El selector entre **Salida** y **MIDI** empieza en **8 s · 100 %**. En **Tiempo visible** elige 1, 2, 4, 8, 16 o 32 segundos. Menos segundos separan los golpes en pantalla. En **Altura de la onda** elige 50, 75, 100, 150 o 200 %. Para ver más detalle, prueba 2 s y 150 %. Si los picos se ven planos arriba y abajo, reduce el porcentaje. El ajuste es visual y conserva el volumen, el pitch y la posición. Con el foco en el selector, pulsa Intro para abrir el menú y usa las flechas para elegir. El resumen inferior de cada pista marca el tramo visible. Arrastra en el resumen para saltar o usa las flechas con el foco allí. A la izquierda de cada onda y en el centro del plato ves el tiempo transcurrido y, debajo, el restante.
- Cuando hay espacio, el detalle estéreo separa los dos canales. **L/R combinados** conserva los extremos de los dos. En ventanas amplias, **Máster** en la cabecera muestra los últimos dos segundos de la salida digital después de efectos, mezcla y límite de nivel. No incluye la preescucha independiente. La línea plana indica silencio.
- La app estima el tempo a partir de hasta tres ventanas de un minuto en distintas zonas de la pista. Necesita al menos 12 segundos para estimar automáticamente. Si no encuentra un tempo, vuelve a buscar pulsos en graves y exige que ambas mediciones coincidan en tempo y fase. Con al menos 36 segundos también puede comparar tres secciones, sus acentos y la periodicidad en dos bandas. Para resolver dudas de tonalidad compara hasta 192 ventanas. Si detecta ritmos incompatibles o no puede distinguir entre el tempo y su mitad, deja los BPM sin asignar. Los montajes de Compases conservan su valor conocido.
- **Filtro** deja pasar toda la señal en el centro. Hacia la izquierda recorta agudos y hacia la derecha recorta graves. El último 10 % del recorrido atenúa el deck hasta silenciarlo en cualquiera de los dos topes, incluidos sus efectos, pads y preescucha. La pista sigue avanzando. Vuelve al centro para escucharla sin filtro.
- **Low**, **Mid** y **High** ajustan graves, medios y agudos. Los cruces están en 300 Hz y 2,4 kHz. Elige **EQ Clásico** (inicial) o **EQ Adaptativo** junto al selector de vista. La elección se guarda para ambos decks. Adaptativo puede recortar hasta 2 dB por banda según el balance de cada canción, sin mover las perillas. En el detalle de pista verás **EQ activa**, **EQ neutra** o **EQ sin datos**. Pasa el puntero por el detalle para consultar los recortes. Sin datos se aplica la curva clásica. Empieza con los tres al centro. Para retirar el bajo de una pista, baja **Low**. **Filtro** es independiente. Hacia la derecha quita graves, hacia la izquierda quita agudos, y al centro no cambia la señal. La EQ y el filtro actúan sobre la pista antes de FX y de la preescucha. Las muestras del sampler se suman después.
- **Tap** permite marcar el tempo con al menos cuatro pulsaciones cuando no hay estimación fiable. **Mayús + Tap** recupera la estimación original. **Sync** aplica el ajuste una vez. **BPM · Fase** indica que ambos decks en reproducción se han alineado al pulso más cercano. **Solo BPM** conserva el ajuste de tempo si falta una referencia de pulso fiable, hay un loop, falta reproducción estable o no se puede alinear sin salir de la pista. Las líneas provisionales creadas solo a partir de BPM nunca mueven el audio. Conserva el rango de pitch elegido si alcanza el objetivo y puede ampliarlo hasta ±50 %. La luz se apaga si divergen. **Key** mantiene el tono al cambiar el tempo. La función sigue siendo experimental. Cuando detecta un golpe aislado, el motor usa el mismo ataque como referencia para ambos canales. Dentro de un loop sigue la posición del golpe en cada vuelta. Si mueves el tempo durante ese golpe, conserva la referencia mientras se solapan los fragmentos. Puedes desactivar Key para que el tono varíe con la velocidad. El jog sirve para ajustar el tempo momentáneamente o buscar posición. Con **Scratch** activo, tocar el plato retiene el deck y girarlo cambia la posición en ambos sentidos. Con Scratch en ambos decks cada contacto se procesa por separado. Al soltar uno, el otro sigue retenido mientras se mantenga su contacto. Si activas Scratch con un plato ya tocado, la aplicación usa el contacto que recibió para ese deck. Al soltar, solo se reanuda si sonaba y no hubo otro cambio o desconexión. Mientras mantienes el plato tocado, el desplazamiento es silencioso. Si lo sueltas con impulso, se oye el giro hacia delante o atrás y la velocidad se calcula con los intervalos de llegada de la rueda. Los paquetes posteriores permiten frenar o invertir el giro. La escala provisional es de 12 ms por cuenta. La velocidad sigue el giro medido hasta 8× y luego se comprime progresivamente hacia 12×. Cuando dejan de llegar movimientos, el plato recupera el pitch en función del último impulso. A 4,8× tarda unos 910 ms y a 7,2×, unos 1270 ms. En reversa, parte de ese tiempo corresponde a volver a acelerar hacia delante. Al llegar al inicio de la canción vuelve a avanzar desde reposo. Durante el impulso se suspende Key Lock. Un giro con Shift busca desde unos 26 ms por paso y acelera progresivamente hasta unos 63 ms por paso sin lanzar el plato. Al girar el borde del plato en reproducción, el primer paso corrige un 0,1 %. Los giros rápidos aumentan la corrección progresivamente hasta un máximo de ±3 %. Al soltar, la velocidad vuelve suavemente al valor de pitch. En pausa, con Shift o al retener el plato en Scratch, el giro sigue moviendo la posición.
- Con **Reverb**, Wet/Dry controla cuánta reverberación se añade a la pista. Al máximo se conserva el 93,6 % de la amplitud directa y se limita el retorno para proteger los picos. A cero, la señal pasa sin efecto.
- Selecciona el efecto bajo cualquiera de los decks o con los seis botones FX de la consola. La palanca arriba mantiene el efecto, abajo lo activa mientras la sostienes y al centro lo suelta. Si también lo fijaste en pantalla, desactiva Fijar para apagarlo. **Mantén** lo aplica mientras pulsas y **Fijar A/B** lo deja activo en el lado correspondiente. Regula cuánto se mezcla con Wet/Dry. Al activar **Echo**, la canción sigue sonando mientras se prepara la primera repetición. A 120 BPM, 1 beat son 0,5 s, 4 beats son 2 s y 8 beats son 4 s. Al llegar la primera repetición, la mezcla entra en 5 ms. Si alargas el intervalo y aún falta audio, sigue el eco anterior hasta que el nuevo esté listo. En **Reverb** y **Echo** ya establecidos, el 40 % conserva el 97,44 % de la amplitud directa antes de sumar el efecto. En Echo, el 0 % deja solo la señal original y el 100 % solo el efecto tras la primera repetición. Vigila los medidores y deja margen de ganancia para el retorno. En Reverb se filtran graves y se suavizan los agudos. En Echo la primera repetición sigue el tiempo seleccionado y las siguientes pierden brillo. Al soltar sin Fijar, el efecto se desvanece mientras el deck sigue sonando. Reverb decae durante 1,5 s y Echo hasta seis intervalos con un límite de 4 s, más un fundido breve. Para ecos más largos, mantén la palanca hasta escuchar la repetición. Pausar o saltar a otra posición limpia la cola. Si faltan BPM, los efectos temporales parten de 120 BPM.
- **Cue** en pausa fija una posición nueva. En el punto Cue, mantén pulsado para escuchar y soltar vuelve al punto. En reproducción, Cue detiene y regresa. Brake asignado por MIDI detiene el transporte sin simular una curva de frenado.
- Los **ocho pads** siguen el modo seleccionado de cada deck. **Hot Cue** guarda o recupera una posición. Shift + pad borra esa marca.
- **Auto Loop** ofrece 1, 2, 4 y 8 tiempos arriba y ⅛, ¼, ½ y 16 abajo. Al cambiar de pad, el loop conserva su entrada y desplaza la salida. Pulsa de nuevo el pad activo para salir. Si el archivo termina antes, la duración se limita a lo que queda de pista.
- **Cuts** mantiene el nivel elegido mientras pulsas. Arriba tienes 0, 33, 67 y 100 %. Abajo tienes 10, 25, 50 y 75 %. Al soltar vuelve al último pad que sigas presionando o al ajuste actual del fader. Cambiar de modo también libera el corte.
- **Sampler** marca el punto de la primera pulsación y repite desde allí un golpe de la propia pista mientras mantienes el pad. Sin BPM toma un segundo. Al soltar se silencia con una rampa de 5 ms. Shift + pad borra el punto. Las muestras duran hasta cambiar de pista.
- **Beat Jump** mueve la pista en tiempos. Arriba retrocedes 1, 2, 4 u 8 y abajo avanzas las mismas distancias. Cada pulsación salta una vez. Se mantiene la pausa o la reproducción, también en reversa. Dentro de un loop, si cruzas un extremo vuelves por el otro. Por ejemplo, en un loop de cuatro tiempos, un salto de cuatro vuelve al mismo sitio. Si los pads están desactivados por falta de BPM, usa Rejilla o Tap.
- **Roll** repite un fragmento mientras mantienes un pad. Arriba tienes 1/32, 1/16, 1/8 y 1/4 de tiempo. Abajo tienes 1/2, 1, 2 y 4 tiempos. La onda y los pulsos siguen avanzando. Al soltar vuelves al punto de la mezcla que habrías alcanzado sin la repetición.
- **Atajos** ofrece Stutter, Anterior y saltos de −5 y +5 segundos. En Auto Loop o Cuts, mantén Shift y usa los pads 5 a 8 para esas mismas acciones.
- Con un loop activo, el plato, la onda, CUE y los saltos de ±5 s se mantienen entre entrada y salida. Al rebasar un extremo continúan por el opuesto. Desactiva el loop para buscar fuera de él. **½** reduce su duración y **×2** la duplica desde la entrada, hasta el límite de la pista. Para un loop manual sin BPM, mantén Shift y pulsa ½ para marcar la entrada y ×2 para marcar la salida. Para loops automáticos con BPM, el rango es de 1/32 a 64 beats. Pulsa **½** para pasar de ⅛ a 1/16 y a 1/32. **×2** recorre esos pasos al revés. Para estas combinaciones con ratón mantén **Mayús** en el teclado.
- Los ocho Hot Cues y el último loop de cada archivo identificado se guardan automáticamente. **Loop guardado** indica que hay un intervalo recuperable. Mantén **Mayús** y pulsa **Loop** para activarlo desde el inicio en avance o desde el final en reversa. Cargar la canción no lo activa. Al abrir el almacén de marcas se conservan los cuatro puntos y el loop de la versión anterior. Tras la migración, las versiones antiguas no podrán leer el nuevo formato. Las muestras, las marcas de un montaje sin archivo y el historial de navegación son temporales. La última sesión de biblioteca se guarda solo por acción explícita.

### Hacer un Roll sin perder el tiempo

Con la pista sonando y los BPM disponibles, elige **Roll** en el selector de pads del deck. Mantén un pad con el ratón, con Espacio o Intro cuando tenga el foco, o con el control MIDI asignado. El pad iluminado y el título encima del selector indican la duración que está sonando. Una activación accesible sin pulsación sostenida dura dos vueltas.

Por ejemplo, a 120 BPM, **1/2** repite un cuarto de segundo. Si lo sostienes dos segundos y lo sueltas, la pista vuelve dos segundos más adelante. Si mantienes otro pad cambia la duración. Suéltalo para recuperar el anterior. Con un loop activo, el punto de regreso sigue dentro de ese loop. Los pads más largos que el loop quedan desactivados. Para terminar suelta todos los pads. Pausar, salir de Roll o perder el foco de la ventana también lo interrumpe.

## Comprobación física pendiente

La respuesta de las luces, los platos y los botones requiere validación física. Antes de probar en directo, con el volumen bajo, comprueba orientación y recorrido de faders, posición central, liberación de Cue y palancas, ambos jogs, modos de pads, selección Browse/Load y correspondencia real de RCA y auriculares con 1–2 y 3–4. Tras desconectar, la salida requiere selección y arranque manuales.

## Curva del crossfader

Haz clic derecho sobre el crossfader o dale el foco y pulsa **Mayús + F10**. La curva se guarda en el equipo. Al cambiarla se conserva la posición del deslizador. **Lineal** deja pasar la mitad de la amplitud de cada deck en el centro. **Potencia constante** deja pasar cerca del 71 % de cada uno. **Corte** abre el canal en el primer 5 % del recorrido y en el centro deja pasar ambos al completo. Vigila el medidor del máster si suenan las dos pistas. La preescucha PFL pura sigue antes del crossfader.

## Mis loops

Con una canción cargada, activa un loop y abre **Atajos → Mis loops…** en ese deck. Guarda el intervalo en una de las cuatro posiciones y dale nombre. En una posición ocupada, **…** permite renombrar, reemplazar o borrar. Borrar una memoria conserva el loop que esté sonando. **Activar** recupera la posición y respeta la pausa. Roll es momentáneo y no se guarda aquí. Sigues teniendo **Mayús + Loop** para el último loop y ocho Hot Cues separados.

Las marcas se guardan en el equipo por archivo y revisión. La migración a la versión 4 conserva una copia previa junto a `marks.sqlite3`, en una carpeta con sufijo `.before-v4`. Si necesitas volver a la versión anterior, conserva los respaldos privados del catálogo y de las marcas.

Consulta también [Historial](BIBLIOTECA.md#historial-de-sesión) y [Listas inteligentes](BIBLIOTECA.md#listas-inteligentes).
