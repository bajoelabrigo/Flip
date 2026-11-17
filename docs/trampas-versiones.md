# Trampas que salieron en cada versión

Sacadas del estado de `CLAUDE.md` el 2026-11-17 (el contexto de cada una está en `docs/historia.md`, sección «Estado de CLAUDE.md hasta el 2026-11-16»).


## 0.31.0 PUBLICADA (2026-11-10)
- **Trampa nueva:** `X-Cutwire-App` tiene que decir `FlipStudio/0.31.0`, no solo `0.31.0` (si no, el servidor no filtra por versión). Y `build.py` daba por fallado un video de vista previa de menos de 10 kB: ahora 2 kB.
- **Trampa nueva:** al subir una tanda grande a Stock, mirar la **primera página** de su tipo con la versión nueva.

## Kits de LOGO, TikTok e Instagram PUBLICADOS en Stock (2026-11-10)
- **Trampa nueva:** la regla de `minAppVersion` de `publish.py` era `ig\d-` y dejó fuera ig10–ig14: usar `\d+`.
- **Trampa nueva:** las plantillas están en la fila de categorías después de Stickers; en una ventana angosta hay que correr la fila con la rueda (`click.ps1 -Wheel -120`, que usa coordenadas de pantalla).

## Stock: títulos tit1–tit7, llt16, YouTube Pack yp0–yp7 y llt11 rehecho PUBLICADOS (2026-11-09)
- **Trampa nueva:** `merge.py` de `stock_i18n` salta (y mueve a `merged/`) las claves que todavía no están en los índices de `publicar`: traducir antes de publicar obliga a guardar las tandas aparte y fusionarlas después de `publish.py`.
- **Trampa nueva:** la plantilla se cataloga al arrancar la app: una copiada a `scene-templates` con la app abierta no sale.

## Stock: 129 tercios nuevos llt4–llt15 PUBLICADOS (2026-11-07, noche)
- **Trampa nueva:** varios agentes de traducción en paralelo escriben su script con el mismo nombre en el scratchpad y se pisan: pedir nombres únicos.

## 0.30.2 PUBLICADA (2026-11-07)
- **Trampa nueva:** las formas de AE se miden por píxeles, no a ojo: la pelota con Continua da 0,50/0,20/0,05 de la velocidad inicial a ¼, ½ y ¾ del tramo (influencias ~33 % y velocidad inicial ≈ 3,2 × la media).
- **Trampa nueva:** en AE Ctrl+clic sobre una clave cambia su interpolación (aquí igual); para sumar a la selección, Mayús+clic.
- **Trampa nueva:** una clave recta no es «Continua»: al sacar el tirador de un lado el otro conserva su velocidad (`straightOther` en `speedDrag`). Desplazar en el tiempo parte la cúbica del recorrido con de Casteljau en cada clave (`roveJoinedPosition`); con tercios del tiempo hacía un quiebre.
- **Trampa nueva:** un trayecto unido curvo se mide en octavos de arco: la velocidad de un eje salta un poco en las claves aunque el tiempo sea suave. Las pruebas de suavidad del tiempo van con «Trayecto recto».

## 0.30.1 PUBLICADA (2026-11-05)
- **Trampa nueva:** la capa de ajuste de Squash vive en **su propia pista** (hija de la del clip, `scope: parentTrack`): para saber si un ajuste es «de» un clip usar `adjustmentTargetState`, no comparar la pista.
- **Trampa nueva:** la rueda de un `Flickable` de Qt 6 deja un flick andando: al cambiar de lista con la rueda hay que llamar `cancelFlick()` antes de subirla, o la lista nueva baja sola.
- **Trampa nueva:** `flipstudio-web/tools/make_novedades.py` reescribe la página entera distinto a la publicada (rompe «m*****» y quita «Editar en línea»): para una versión, insertar solo su sección a mano.

## 0.30.0 PUBLICADA (2026-11-05)
- **Trampa nueva:** un color animado de un efecto se arma desde sus canales; si sale `#rrggbbaa` y el shader declara `uniform vec3`, no se aplica y queda el color de antes (sin error). Solo los colores con alfa llevan 8 dígitos.
- **Trampa nueva:** `mcp_e2e.py` acepta `"mods": "ctrl,shift,alt"` en click/key/drag/wheel (los sostiene solo para la ventana de prueba con `AttachThreadInput` + `SetKeyboardState`); `pruebas	utorial-aeentana\middrag.py` toma una captura con el botón todavía apretado.
- **Trampa nueva:** el permiso del mouse va por ruta del ejecutable; un portable abierto desde `Downloads\FlipStudio\pruebas` (la unión) no es el mismo que desde `E:\FlipStudio\pruebas`.
- **Trampa nueva:** Rebote/Elástico solo actúan donde el valor se queda quieto (`settleOffset`): cualquier cosa que ponga claves después de una caída tiene que dejar una clave quieta antes.

## Academia de la web (2026-11-04, noche)
- **Trampa nueva:** `anchorShift` solo se aplicaba si la capa tenía claves de anclaje (`FrameCompositor` `layoutRectForClip`, `TransformLayer`, y `restW/restH` de `PreviewController`): todo lo que mueva el tamaño sin claves (una expresión) tiene que pasar por esos tres.
- **Trampa nueva:** el panel General de un clip de audio muestra la ruta con el usuario de Windows: no capturarlo.
- **Trampa nueva:** las opciones de un menú contextual de QML salen donde está el mouse real de Jorge, y un clic simulado justo después de cargar un modelo puede caer en otro control: capturar antes de cada clic.

## Cursos de nulos y formas (2026-11-04, tarde)
- **Trampa nueva:** `AppController.cpp` no ve las cabeceras de Skia (compila también en las pruebas sin ellas): lo que necesite Skia va en `src/engine` con una función sin tipos de Skia (`text::characterOutlines`).
- **Trampa nueva:** al valor que muestra una fila (`propertyValueAt`) hay que darle la hora en `expressionContext()`: sin ella, una expresión que lee otra capa la lee en su inicio.
- **Trampa nueva:** el doble clic simulado le llega a un `AbstractButton` como dos clics: medir el tiempo entre clics.

## 0.29.0 PUBLICADA (2026-11-01)
- **Trampa nueva:** en el lienzo, cada caja bajo el puntero recibía el toque y ganaba la de abajo (un sólido de cuadro completo se tragaba los clics del tercio). Ahora solo responde la capa de arriba (`clipAtCanvasPoint`) y el arrastre lo toma la caja de arriba en z y lo entrega a la de arriba en el punto (`TransformOverlay.handleFor`).
- **Trampa nueva:** en un `Popup`/diálogo no se puede llamar `exit` (ni `enter`) a una propiedad: son sus transiciones.
- **Trampa nueva:** el arrastre que decide con un `HoverHandler` no sirve para cajas tapadas por la elegida (z 900): el «hover» no les llega. Decidir en el momento de apretar.
- **Trampa nueva:** el catálogo MCP tiene un presupuesto de tamaño (`catalogOpsIncludeWhen`, ahora < 21700): al añadir herramientas, subirlo.

## Editor web congelado: auditoría y 30 proyectos de prueba (2026-11-01)
- **Trampas:** en pruebas con chrome-devtools, `upload_file` a un `<input>` revelado salta el selector del sistema y esos archivos no se reabren en Chrome (es normal; en el celular sí, van con el proyecto); tocar código con el servidor de Vite abierto recarga la página y se pierden los archivos subidos así; lottie-web con datos en línea ya está cargado al volver de `loadAnimation` (no esperar solo `DOMLoaded`) y con `container` dibuja en su propio lienzo.

## 0.28.0 PUBLICADA (2026-10-31)
- **Trampa nueva:** en un `Menu`/`Popup` de QML no se puede declarar `property int clip` («Cannot override FINAL property»: la app no arranca y qmlcachegen no lo ve). Siempre abrir el portable en ventana tras tocar QML.
- **Trampa nueva:** los atajos de la app (`Shortcut` con `Qt.ApplicationShortcut`) llegan antes que cualquier `Keys.onPressed`; lo que deba ganarles va en `Main.qml` `dispatchAction` o con `Keys.onShortcutOverride`.

## 0.25.0 PUBLICADA (2026-10-27)
- **Trampas nuevas:** en `KeyframeGraph.qml` la propiedad `clip` son los datos del clip: nunca `clip: true` (qmlcachegen: «Property value set multiple times»); un `Loader` con alto fijo deja el gráfico en cero; el redondeo a fotogramas va solo en `snapKeyTime` (en `snapTime` rompía el imán de los clips).

## 0.24.0 PUBLICADA (2026-10-27)
- **Trampas nuevas:** un `Switch` con `clip: true` y ancho fijo pierde su extremo derecho por el `leftPadding` del estilo Basic (`padding: 0`); `beginEditSession` con una sesión abierta la cierra primero (si no, Cancelar deshacía todo lo anterior); en QML, leer todo lo que hace falta **antes** de la primera edición (los delegados se rehacen y las propiedades quedan `undefined`); `mcp_e2e.py` `sleep` va en **segundos**.

## 0.23.0 PUBLICADA (2026-10-26)
- **Trampas nuevas:** todo QML nuevo va en `qt_add_qml_module` de `CMakeLists.txt` (si no, lupdate del CI no lo ve y la app no lo carga); `qFuzzyCompare` no existe en QML; `layoutKey` tiene que contar todo lo que cambia el trazado (los tramos no estaban y no se veían); los catálogos se regeneran con el artefacto `i18n-regenerated` del run de Windows que falla en Traducciones; `tools/e2e/drag.ps1` y `type.ps1` para elegir letras y escribir en pruebas.

## 0.22.0 PUBLICADA (2026-10-24)
- **Trampa:** los menús de clic derecho y los desplegables no se abren con clics simulados si la ventana está de fondo: `py tools/e2e/ctxclick.py <pid> x y` (avisa a la ventana que está activa; no toca el mouse). El menú sale donde está el ratón real de Jorge.
- **Trampa:** `type_text` no confirma un campo numérico: hace falta otro clic en otro campo o la tecla Enter (WM_KEYDOWN 0x0D) para que se guarde.

## 0.21.0 PUBLICADA (2026-10-23)
- **Trampa:** el servidor oculta a una app vieja lo que tiene `minAppVersion` mayor (cabecera `X-Cutwire-App`) en Todo, inicio y novedades: así la 0.20 no ve los efectos `.driftfx` que no sabe instalar.
- **Trampa:** `tools/e2e/shot.ps1` y `click.ps1` llevan `-TargetPid` (obligatorio). Con un nombre equivocado (`-ProcessId`) lo ignoraban y actuaban sobre la ventana del frente: una vez hicieron clic en otra app de Jorge.

## Editor web en el celular como CapCut, etapa 7 (2026-10-23, desplegado, `flipstudio-app` `web/movil-capcut`)
- **Trampa:** en `flipstudio-app` los tipos se revisan con `npx tsc -b`; `tsc -p .` no revisa nada.

## 0.19.0 PUBLICADA (2026-10-22)
- **Trampa:** `lupdate` va con `-disable-heuristic sametext -disable-heuristic similartext` (también en `LUPDATE_OPTIONS` de CMake): las heurísticas dejaban traducciones adivinadas sin terminar (es_CO mostraba 148 textos mal).

## 0.18.3 PUBLICADA (2026-10-20)
- **Trampa:** Partner Center da «Tienes que corregir todos los errores de validación del paquete» si se sube el instalador `.exe` de `versiones\`: la Store solo acepta el `.msix` de `tienda\FlipStudio-Store\paquete-<versión>\`.
- **Trampa:** el `.icns` hecho con Pillow no trae `icp4` (16 px) e `iconutil` falla en la prueba de macOS: escribirlo a mano con todos los tipos (icp4…ic14) en PNG.

## Editor web en celulares y tabletas, como CapCut (2026-10-21, etapa 1 desplegada)
- Pedido de Jorge tras probarlo en su iPad. Plan, estado y trampas en `docs/plan-movil.md` (rama `web/movil` de `flipstudio-app`). Diseño táctil = mismo `Editor` con `TouchTimeline` + barra de abajo + hoja con los paneles.
- **Trampa:** en iOS un `:hover` que muestra algo (estrella, «+») se come el primer toque: lo que sale al pasar el mouse va siempre visible bajo `@media (hover: none)`.

## Editor web, tarde del 2026-10-20: IA en el navegador y barra derecha igual al escritorio (desplegado)
- **Trampa:** ORT Web con WebGPU calcula mal la capa de 15 canales de RIFE: usar `rife_v4.25_web.onnx`.

## 0.18.1 PUBLICADA (2026-10-19)
- **Trampas nuevas:**

## 2026-10-19: paridad del editor web, etapa 1 (rama `web/paridad-1` de `flipstudio-app`)
- **Trampa gorda, arreglada:** abrir un proyecto **nunca funcionó** en la web. `sha256` hacía `instanceof SharedArrayBuffer` sin comprobar que exista (en una página sin aislamiento entre orígenes lanza `ReferenceError`), y el lector de zstd usaba una API que `zstd-codec` no tiene (`ZstdCodec.run`), con un `.d.ts` inventado. Además su wasm necesita `SharedArrayBuffer`, así que se pasó a **`fzstd`** (zstd en JavaScript puro; la web solo descomprime). Los blobs con `codec: "zstd"` se descomprimen y su digest se comprueba después, como en `ProjectBundle.cpp`.

## 0.18.0 PUBLICADA (2026-10-18)
- **Trampas nuevas:** el contador de la 0.17 no contaba en vista previa ni exportación (se dibuja por `FrameCompositor::fillTextLayer`, no por `makeTextPainter(clip, …)`); y `apply_delta.sh` se corta en su resumen final (`python3` del heredoc) y deja `flipstudio-templates.old`: borrarla a mano después de comprobar.

## 0.17.0 PUBLICADA (2026-10-18)
- **Trampa nueva:** `mcp_e2e.py --attach` se conecta al editor que tenga el puente MCP abierto, que puede ser el de Jorge. Con dos editores abiertos, solo clics y capturas por pid.

## 0.14.0 PUBLICADA (2026-10-17)
- **Trampa nueva:** **`--headless` no tiene sesión de cuenta.** `AccountController` carga la sesión guardada en el editor con ventana, así que con `--headless` toda llamada `market_*` responde `authenticated:false` y el servidor contesta 401. Las pruebas de Stock van con `mcp_e2e.py --window` o `--attach <pid>` a un editor abierto, con `mcp/startOnLaunch = true` (y la cuenta rotada se exporta **después** de la prueba, como avisa la trampa de abajo).

## Stock ampliado y DESPLEGADO (2026-10-16/17), contenido y servidor
- **Trampas de esta tanda:**

## 0.11.0 PUBLICADA (2026-10-15): plantillas editables, plantillas como composición, fotogramas en la pista
- **Trampa:** `finishEdit(msg)` **ignora** el texto; para que el usuario vea un aviso, `setLastMessage(msg, severidad)`.
- **Trampa:** sin música, el análisis de golpes termina vacío y `analyzeBeats` no repite el mismo tramo: cualquier cosa que espere golpes tiene que aceptar también `beatAnalysisCoversClip`.

## Etapa 2 de plantillas (en curso, 2026-10-15)
- **Trampa:** un efecto con picos animados (`rgb_split`, `strobe_flash`, `beat_shake`, `zoom_pulse`) necesita la clave de caída en `"hold"`, si no sube en rampa hasta el siguiente pico y lava la imagen.
- **Trampa:** evitar fotos de ejemplo con marcas (Converse, Nike, Adidas…): revisar la cuadrícula.

## 0.12.0 PUBLICADA (2026-10-15)
- **Trampa Lottie:** la primera forma de una capa se dibuja **encima**: los detalles van antes que el fondo (las caras salían sin ojos).
- **Trampa curvas:** tangentes Catmull-Rom → Bézier = (siguiente − anterior) / 6, no / 2.

## 101 plantillas de tendencia en Stock (2026-10-15, pedido de Jorge: «surtir la tienda»)
- **Trampa:** un canal animado vale su **primera clave** antes de ella: un pico que empieza en el s 10 deja el efecto al máximo los 10 s anteriores. Los ayudantes `spikes()` ponen `(0, 0, "hold")` delante.

## 0.10.0 PUBLICADA EN GITHUB (2026-10-14): cuenta de Google, Stock y estadísticas anónimas
- Detalles de la cuenta, el servidor y las trampas en «Pendiente» (punto 5) y en las trampas (navegador y WSA).

## 0.9.9 PUBLICADA (2026-10-14): capas de ajuste como en Photoshop
- **Trampa de pruebas:** matar la app de prueba deja `recovery\autosave.json` y la siguiente apertura pregunta «Trabajo no guardado»; borrarlo al terminar. La prueba de estabilizar de Windows a veces falla en CI por OpenGL 3.0 del runner: relanzar con `gh run rerun <id> --failed`.

## Pendiente
- **Trampa:** desde aquí no se puede abrir el navegador de Jorge (`start`/`rundll32` no hacen nada o cortan la URL en el `&`); para probar, imprimir la URL y que él la abra.
