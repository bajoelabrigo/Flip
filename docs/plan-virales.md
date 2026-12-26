# Reels virales hechos con Flip Studio (desde el 2026-12-17)

Pedido de Jorge (2026-12-17): estudiar los videos virales de `C:\Users\bajoe\Videos\aTubeCatcher` (casi todos
tutoriales de CapCut), ver cuáles se pueden replicar con Flip Studio y hacer **nuestra versión** de cada uno para
las redes de Flip. **Jorge los sube a mano** (nadie publica ni programa nada). Si al editar algo falla, se corrige el
MCP o la app (y se anota aquí y en `docs/plan-0.36.md` cuando exista).

**Este archivo es el estado.** Lo puede continuar cualquiera: Claude, Hermes (`E:\FlipStudio\Hermes\HERMES-Flip.md`)
o Claude Code con el modelo local. Al terminar cada video: marcarlo ✅ en la tabla, anotar los archivos y lo que
falló, y hacer commit de este archivo.

---

## Reglas (Jorge)

1. **De a uno.** Terminar un video (estudio → guion → armado → revisión → exportar) antes de empezar el siguiente.
2. **Variar las plantillas:** ninguna plantilla de Stock se repite entre videos. Usar sobre todo las de **VFX**
   (`fx-*`) y las de los **packs** (kits de YouTube, Instagram, TikTok: `yp*`, `kit-*`, `llt*`, `tit*`). Anotar en
   la tabla «Plantillas usadas» cuáles se usaron, para no repetirlas.
3. **No copiar:** el video de referencia se estudia para entender el efecto y el ritmo; el nuestro muestra cómo se
   hace **en Flip Studio**, con nuestras tomas y textos. Nunca se usan cuadros del video original.
4. **Sin la cara de Jorge.** Sin marcas ajenas (logos de CapCut, TikTok, Nike…). Fotos y videos de Stock (Pexels,
   Pixabay) o generados en la PC (ComfyUI: Flux/Wan/LTX; MOSS para imágenes con texto).
5. **Música:** solo de «Música libre», **nunca** las canciones de Rafael Krux (Content ID las reclama): Adventure,
   Emotional Blockbuster 2, Dreams of Vain, Magic in the Garden, Hopeful, Llama in Pajama, The Celebrated Minuet for
   Piano, Cursed Intro, Hidden Truth, One Step Closer.
6. **Formato:** vertical 1080×1920, 15–45 s, gancho en los primeros 2 s, subtítulos, cierre con «Hecho en Flip
   Studio · gratis en la Microsoft Store» (o el botón de seguir de un pack). Respetar las zonas seguras
   (`check_safe_zones`).
7. Antes de exportar: `review` sin problemas, volumen ~-14 LUFS, y mirar `frames` del video entero.
8. **Jorge revisa cada video antes de subirlo:** al terminar uno, mandárselo (SendUserFile o decirle la ruta) y
   marcarlo «✅ listo para revisar»; pasa a «✅ subido» solo cuando él lo diga.
9. Si se acaba el saldo a mitad de un video: commit de lo que haya y anotar aquí en qué paso quedó.

## Qué videos de Stock bajar (Jorge, 2026-12-17)

**Cada reel en español y en inglés (Jorge, 2026-12-18), para el mismo canal, como CapCut y Filmora:** la versión en inglés se graba de nuevo con Flip en inglés (`ui/language` = `en`), no solo con los rótulos traducidos, porque la app se tiene que ver como la tiene el que mira. Se guarda en `virales\ingles\<clave>\` con `armar.py` propio (mismos pasos, rótulos, gancho y cierre en inglés, misma música). En inglés algunos botones cambian de lugar: en «Custom speed», «Smooth» está en x=175 (no 226); lo demás coincide. Grabar de un tirón con marcas de tiempo (`date +%s%N`) para armar sin adivinar.

**Qué mostrar (Jorge, 2026-12-18):** videos de skateboard, básquet, alpinismo, parkour y deportes de aventura: alegres, sanos y llamativos. Si Stock (Pexels/Pixabay desde Flip) no tiene uno bueno, se genera con ComfyUI (`E:\Strata`, Wan 2.2 / LTX). Preferir 1080×1920 reales o 4K vertical y un momento que luzca con el efecto (para una rampa: un salto en cámara lenta).

**Cada reel con un video de Stock distinto (Jorge, 2026-12-17):** nunca repetir un clip de otro reel, para que no se vean iguales. Los clips ya usados se anotan en `E:\FlipStudio\pruebas\virales\usadas.txt` (líneas `pexels:<id>`) junto con las plantillas; mirar esa lista antes de elegir.

Lo que aprendimos con el reel 1 (la cabeza de la bailarina se difuminaba al cruzar las letras):

- **Resolución real de 1080×1920 o más.** Pexels a veces llama «1080×1920» a un archivo de 720×1280. Después de
  `market_download`, comprobar con `ffprobe` el tamaño del archivo; si es menor de 1080 de ancho, buscar otro clip.
  Mejor si hay variante 4K (2160×3840).
- **Vertical** (`filters:{orientation:"portrait"}`), la persona entera o de cintura para arriba, centrada.
- **Movimiento tranquilo**: caminar, girar despacio, posar, hablar. Nada de brazos o pelo que se agiten rápido:
  traen desenfoque de movimiento y el recorte queda semitransparente (se ve el texto a través).
- **Pelo recogido o corto, ropa con borde nítido** y de color distinto al texto (camiseta blanca + texto blanco se
  pierde).
- **Fondo liso o despejado y con contraste** con la persona (pared, cielo, calle abierta); que no haya otras
  personas detrás (el recorte de personas se las llevaría también).
- **Buena luz, sin contraluz**, enfocado y sin cámara temblorosa (el texto queda fijo y la persona debe moverse
  contra él, no el cuadro entero).
- **Espacio para el texto**: que la cabeza quede por encima de donde irán las letras, o que las letras pasen por detrás
  del cuerpo, no del pelo.
- Antes de armar el reel, hoja de 4 cuadros del clip (`ffmpeg`) para comprobar todo lo anterior.

## Herramientas (en `E:\FlipStudio\pruebas\virales\`)

- Exportar un vertical: `export_video({height:1080})` (alto = lado corto). Antes de la 0.36, `height:1920` sacaba
  1920×3412. `set_clip_speed` llega a 4×: una espera larga se corta en dos tramos. `insert_template` con
  `at`/`duration` no devuelve el id: buscar el `composite` con ese `start` en `inspect`.
- `lib.c(tool, quiet, timeout_=180, **args)`: el plazo se llama `timeout_` porque `w` es argumento de `set_transform`.
- `plantillas.py <template|vfx|ytkit> <categoría> <hoja.jpg> [vertical|-] [q]` (categorías: `market_status`): hoja de las plantillas de Stock sin usar.
- `shots.py <hoja.jpg> t1 t2 …`: cuadros del proyecto abierto en esos segundos.
- Esperas: `lib.job(r)` (exportar, voz…) y `lib.recorte(r)` (segment_clip) vuelven en cuanto termina; nunca un bucle
  propio con `sleep`. Los clics en la ventana: `tools/e2e/click.ps1`, `drag.ps1`, `type.ps1`, `shot.ps1` (con `-Title`
  para un diálogo) y `virales\ventanas.py` (qué ventanas tiene abiertas la app).
- Tutorial grabado: `start_ui_recording {cursor:true}`; en la edición, las esperas del motor (recorte, exportar) se
  aceleran a 2–3 s (Jorge: que nadie piense que el motor demora).
- Música: `list_sounds` (desde la 0.36); antes, importar el `.m4a` de `addons\musica.libre\sound-effects\musica`.
- Títulos VFX de letras: `set_template_text size` funciona desde la 0.36; antes, agrandar con `set_transform` de la plantilla.

## Cómo se arma (por MCP)

- Abrir Flip Studio con **Acceso de agente** encendido. Proyecto nuevo 1080×1920 por video, guardado en
  `E:\FlipStudio\pruebas\virales\<clave>\<clave>.drift`; export en `...\<clave>\export\<clave>.mp4`.
- Hojas de cuadros de cada video de referencia: `E:\FlipStudio\pruebas\virales\hojas\<clave>.jpg`
  (se generan con `E:\FlipStudio\pruebas\virales\hojas.py`).
- Para mostrar la app: `start_ui_recording` / `stop_ui_recording` (graba solo la ventana de Flip).
- Pasos típicos: `search` el efecto → `toolbox` → `apply` en una sola llamada con varias ops → `frames` para
  revisar → `review` → `export`.

---

## Lista (orden en que se hacen)

Estado: ⬜ por hacer · 🔄 en curso · ✅ hecho · ⛔ no se puede (anotar por qué)

| # | Clave | Video de referencia | Qué muestra | Cómo en Flip | Estado | Plantillas usadas | Notas |
|---|---|---|---|---|---|---|---|
| 1 | textdetras | Text BEHIND Viral Effect | texto detrás de la persona | Pexels 8929211; copia del clip con recorte rvm (`segment_clip`), texto «BAILA» entre las dos; la copia se oculta 3–9 s para mostrar los pasos | ✅ listo para revisar (`E:\FlipStudio\pruebas\virales\textdetras\export\textdetras.mp4`) | fx-y92-e05 (gancho), fx-y34-e09, fx-y23-e09 (pasos), fx-z24-e01 (destello), fx-y63-e05 («¡LISTO!»), r-guardalo (cierre); música Funky Energy Loop | -15,9 LUFS (normalize a -14 recortaba). Las plantillas ya usadas están en `virales\usadas.txt`. **Rehecho como tutorial (2026-12-17, ✅ listo para revisar):** `E:\FlipStudio\pruebas\virales\tutorial1\` — grabación de la ventana en español con la 0.36 de prueba (`grabacion.mp4`, pasos con clics reales), resultado `export\resultado.mp4`, reel armado por `tutorial1\armar.py` (cada paso: tramo de la grabación acercado con `set_transform`, acelerado, con su rótulo; la espera del recorte en dos tramos a 4×), gancho `fx-y23-e07`, cierre `ytk-cinetico-grande-chico-vertical`, música «Fresh Focus». Exportado `export\tutorial-texto-detras.mp4` (1080×1920, 40,9 s, -15 LUFS). Jorge: «todo lo demás quedó excelente», pero la cabeza se difuminaba al cruzar las letras (el clip de Pexels es 720p aunque diga 1080, y el pelo trae desenfoque de movimiento): el texto se bajó 180 px (`resultado2.mp4`) para que la cabeza quede encima. **Para el texto detrás: que la cabeza no cruce las letras; buscar clips de 1080 reales (`ffprobe` después de bajar)** **Versión 2 (2026-12-17, ✅ para revisar):** `virales\tutorial2\` — mismo reel (pasos, rótulos, plantillas, música) con Pexels 4540333 en 4K (bajado a 1080 con lanczos: `media\baile-1080.mp4`), «BAILA» a 411 px y arriba (cabeza y hombros delante, bordes limpios); el gancho y el «¡Listo!» van sobre la calle (y=590 / 1380) para no tapar la cabeza. `export\tutorial-texto-detras-4k.mp4` (39,7 s, -16,6 LUFS, pico -0,9; música a 0,85). Jorge pidió la palabra más grande y más arriba. **Ojo:** importar el 4K directo dejaba la vista previa borrosa hasta reiniciar la app (anotado en la 0.36): importar la copia 1080. **Versión 3 (2026-12-17, ✅ para revisar):** Jorge prefirió el recorte al pecho, con letras más grandes, y pidió que **antes de recortar se vea la palabra encima de la persona**: paso «Así queda: el texto encima» (la vista previa reproduciendo, 5 s) entre «Hazlo grande» y «Duplica el video». «BAILA» a 411 px, caja y=432 (letras ~590–980, la cabeza siempre arriba). `export\tutorial-texto-detras-v3.mp4` — **aprobado por Jorge (2026-12-17), falta que lo suba** — (46,2 s, -16,9 LUFS, pico -1,6). **Regla para estos tutoriales: mostrar siempre el efecto “antes” (texto encima) y después el recorte.** **En inglés (2026-12-18), aprobado por Jorge, falta que lo suba:** `virales\ingles\texto\export\tutorial-text-behind.mp4` (47,1 s, -17 LUFS, pico -2,5), palabra «DANCE», gancho «TEXT BEHIND YOU», cierre «made with FLIP STUDIO · free on the MICROSOFT STORE»; el recorte tardó 96 s (en el reel va a 4×). |
| 2 | rampa | CRAZY VIRAL SPEED RAMP on Phone | rápido al llegar, lento en el salto, rápido al salir | Pexels 33670184 (skater con kickflip al atardecer, 1080×1920, ya en cámara lenta). Ventana «Velocidad personalizada»: extremos a 3×, cuatro puntos con «Suave», el salto a 0,6× (`tutorial4\curva.sh`, clics reales con `drag.ps1 -Title`); 11,96 s → 9,63 s | ✅ **aprobado por Jorge (2026-12-18), falta que lo suba** (`E:\FlipStudio\pruebas\virales\tutorial4\export\tutorial-rampa.mp4`) | fx-y34-e02 (gancho «CÁMARA LENTA ÉPICA», agrandado a 1566 de ancho), r-link-perfil (cierre «DESCÁRGALO GRATIS»); música «Backbeat» (sin reclamos de YouTube) | Hecho por Claude (Hermes había empezado con el clip 10189802; se rehízo con el skate por la regla de deportes). `tutorial4\armar.py` (como el del reel 1: pasos 1–5, antes y «¡Así queda!»), 45,1 s, -16,7 LUFS, pico -2,3. En la grabación: arrastrar la tarjeta de Medios deja la ventana sin clics hasta `esc.ps1` (se usó `place_clip`). Arreglado en la 0.36: la rampa dejaba una pista vacía y decía que no tocaba el clip; Play sin nada corría sin fin. **En inglés (2026-12-18), aprobado por Jorge, falta que lo suba:** `virales\ingles\rampa\export\tutorial-speed-ramp.mp4` (45,9 s, -16,7 LUFS, pico -2,6), gancho «EPIC SLOW MOTION», cierre «DOWNLOAD IT FREE · link in bio». |
| 3 | videotexto | Video inside text (text mask) | vídeo dentro de las letras | Pexels 9953666 (wakeboard con salto y espuma, 4K): copia 1080 recortada hacia el deportista y con más color (`crop=1440:2560:480:60, eq=saturation=1.45:contrast=1.12` → `reel3\media\wake-1080.mp4`). Jorge (2026-12-19): el primero (snowboarder casi quieto) parecía una foto: **dentro de las letras tiene que verse movimiento**. Rehecho por Claude en lugar del de Hermes: grabación con clics reales `reel3\grabar.sh` (tarjeta de Medios › «+», Video › Máscara › Texto, escribir con `key.ps1`, Alto), `reel3\armar.py en|es` toma los tiempos de `marks.txt` | ✅ listo para revisar: `E:\FlipStudio\pruebas\virales\reel3\es\export\tutorial-video-dentro-del-texto.mp4` (37,4 s, AGUA) y `reel3\en\export\tutorial-video-inside-text.mp4` (37,3 s, WAVE) | fx-y34-e01 (gancho a 1,25× arriba, sin tapar el salto), ytk-cinetico-grande-chico-vertical (cierre); música «Beat One» | -17,5 LUFS. La versión con nieve quedó en `reel3\foto-nieve\`. La máscara trae «TEXTO» en español (5 letras): borrar con 10 retrocesos. |
| 4 | textocontorno | Outline text (text behind + outline copy on top) | texto detrás del sujeto y copia hueca encima | Pexels 7006048 (básquet, camiseta roja, fondo azul liso, 4K → `reel4\media\basket-1080.mp4`). Grabación con clics reales `reel4\grabar.sh` (WORD, CUT = título del diálogo de recorte, HOLLOW_Y = 390 en español y 362 en inglés porque las categorías de Efectos ocupan dos filas en español): Títulos › Título limpio, Anton, tamaño 411, duplicar el video, texto en medio, Recortar personas en la copia de arriba, duplicar el texto, la copia arriba, Efectos › Básicos › Hueco, Básico › Trazo › Grosor fino. `reel4\armar.py en|es` arma con `marks.txt` | ✅ listo para revisar: `reel4\es\export\tutorial-texto-contorno.mp4` (48,4 s, JUEGA) y `reel4\en\export\tutorial-outline-text.mp4` (48,0 s, PLAY) | fx-l39-e01 (gancho, 1,7×, debajo de la palabra), ytk-cinetico-grande-chico-vertical (cierre); música «City Sunshine» | -16,6 LUFS. «Hueco» trae un borde de 0,05 em que cierra las letras gruesas: se afina en el tutorial; en la 0.37 pasa a 0,02 em (Flip-037 23966). La pestaña Efectos recuerda la última categoría: tocar Básicos antes de Hueco. |
| 5 | portada | Vogue Trend (magazine cover) | el video se congela en una pose y queda como portada de revista: título grande detrás de la cabeza | Categoría **moda** (Jorge, 2026-12-19: no todo deporte; la categoría va con el efecto). Pexels 7762513 (vestido camel en estudio blanco, 4K, acercado 1,3× → `reel5\media\camel-1080.mp4`); se congela a los 3 s, cuando abre los brazos. `reel5\grabar.sh` (WORD, CUT, ELEG_X = 1096 en español y 1078 en inglés): pausa en la pose, clic derecho › Congelar fotograma, borrar el resto, Títulos › Título limpio, Elegantes › Playfair Display, tamaño ~300, subirlo, color #8B1E3F, duplicar la foto, título en medio, Recortar personas (2 s en una foto). Apaga los fotogramas clave automáticos (`set_ui_preferences autoKey:false`): con ellos, mover el título lo animaba. `reel5\armar.py en|es` | ✅ listo para revisar: `reel5\es\export\tutorial-portada-revista.mp4` (50,7 s, MODA) y `reel5\en\export\tutorial-magazine-cover.mp4` (50,8 s, STYLE) | lt-helen (gancho), ytk-cinetico-grande-chico-vertical (cierre); música «Downtown Boogie» y «Cámara de fotos» al congelar | -17,2 LUFS. Los filtros piden un clip elegido (sin selección no hacen nada): se dejó sin filtro. Una letra más grande partía la palabra («MOD / A») en la caja fija del título: arreglado para la 0.37 (Flip-037 5b2e6). |
| 6 | subtitulos | Hormozi captions (auto subtitles, viral style) | subtítulos automáticos palabra por palabra, la primera en color, en una receta narrada | Categoría **cocina**: batido de fresa con tres clips de Pexels (6535486 leche sobre fresas, 8802332 licuadora, 4752363 el vaso), 4 s de cada uno a 1080×1920 → `reel6\media\video.mp4`, con voz local de Flip (`local_tts_generate`, Valeria en español, Bella en inglés; Giulia es italiana y Whisper la oía mal) mezclada a -16 LUFS → `receta-es.mp4` / `receta-en.mp4`. `reel6\grabar.sh` (LANG_, MENU_X = 210 en español y 152 en inglés): Herramientas › Subtítulos automáticos, elegir el video, estilo Hormozi, Crear subtítulos (11 s), y `reel6\fixes.py` compara con el guion y corrige en la ventana lo que Whisper oyó mal («Patido» → «Batido», «Licua» → «Licúa»; el «estar.» que inventó al final se quita con Unir y reescribiendo, porque un bloque de 0,14 s no se puede tocar en la 0.36). `reel6\armar.py en|es`: gancho y «¡Listo!» con la voz y sus subtítulos; de las correcciones muestra la primera y la última | ✅ listo para revisar: `reel6\es\export\tutorial-subtitulos-virales.mp4` (41,9 s) y `reel6\en\export\tutorial-viral-captions.mp4` (31,7 s; en inglés Whisper no se equivocó, así que no hay paso de corrección) | lt-mari (gancho, 1,5× y arriba), ytk-cinetico-grande-chico-vertical (cierre); música «Funshine» (baja sola bajo la voz) | -17 LUFS. La opción «Dos líneas por subtítulo» queda guardada: si un clic la marca, los subtítulos salen de dos en dos. Arreglado para la 0.37 (Flip-037 0e257, b76bd): las palabras que Whisper inventa al final se descartan (el alineador les da 0), un subtítulo muy corto se puede seleccionar con un clic, y `set_clip_speed` dice la velocidad real (pasa de 0,25 a 4: pedir 6 daba 4 y decía 6). |
| 7 | titulo-cine | Cinematic Title Reveal | un título grande entra enfocándose letra a letra sobre un paisaje, con sombra suave para leerse sobre las nubes | Categoría **viajes**: Machu Picchu con nubes (Pexels 34533157, 4K → 1080×1920 a 30 fps, 8,4 s → `reel7\media\peru-1080.mp4`). `reel7\grabar.sh` (LANG_, WORD = PERÚ/PERU, SEARCH = enfoca/sharpening, CARD_X = 1084 en español y 964 en inglés: en español «enfoca» da tres tarjetas): Títulos › Título limpio, escribir, Aplicar, Impacto › Anton, tamaño 411, Animación › Entrada › «Barrido que enfoca» (Sharpening sweep) a 1,2 s, Básico › Sombra 97 % y 31 px. Deja `check-*.png` para ver cada paso delicado y marcas `vista`, `basico` y `arrastre` para saltar los desplazamientos. `reel7\armar.py en|es` | ✅ listo para revisar: `reel7\es\export\tutorial-titulo-de-cine.mp4` y `reel7\en\export\tutorial-cinematic-title.mp4` (45,9 s cada uno) | ytk-tercio-doble (gancho), ytk-cinetico-grande-chico-vertical (cierre); música «Honor Bound» | -16,5 LUFS. Una sombra muy difusa (111 px) dejaba ver el borde donde se cortaba, como una línea recta sobre el cielo: el margen del texto daba 2× el desenfoque y el desenfoque llega a 3×. Arreglado para la 0.37 (Flip-037 8a25e, con prueba); en la 0.36 se usa ~30 px. |
| 8 | look-cine | Film bloom / cinematic look | las luces de una calle de noche brillan como en película y el color pasa a verde azulado y naranja; termina con Antes / Después | Categoría **ciudad de noche**: calle mojada con un bus (Pexels 35996432, 8 s a 1080×1920 y 30 fps → `reel8\media\calle-1080.mp4`). `reel8\grabar.sh` (LANG_, S1 = halo/halation, S2 = cinemat/cinematic): Efectos › Halo (se crea una capa de ajuste sobre el clip), intensidad 1,41, umbral 0,50, extensión 26,7, y en la misma capa Cinematográfico con fuerza 0,45. `reel8\armar.py en|es` | ✅ listo para revisar: `reel8\es\export\tutorial-look-de-cine.mp4` (32,0 s) y `reel8\en\export\tutorial-film-look.mp4` (32,2 s) | ytk-estilo-ventana (gancho), ytk-cinetico-grande-chico-vertical (cierre); música «City Run» | -16,7 LUFS. El reel de esquinas redondeadas (How to Make VIRAL ROUND CORNERS) queda para después de compilar la 0.37: Flip no podía redondear un video; ya está la opción «Redondear esquinas» en la máscara rectángulo (Flip-037 2a631). `inspect` muestra los efectos de una capa de ajuste también en el clip de abajo (no se aplican dos veces; solo lo informa así). |
| 9 | letras-caen | Tutorial de herramientas (Jorge, 2026-12-19: tipo After Effects) | letras que caen una por una y rebotan al llegar, con una estrella de cómic al caer | Categoría **tienda**: bolsas de compras (`reel9\media\tienda-1080.mp4`). `reel9\grabar.sh`: Títulos › Título limpio «OFERTA»/«SALE», Anton, rojo, Animación › Squash & Stretch › Caer, Aplicar letra por letra, Stock › VFX › Acción › estrella de cómic sobre la palabra. `armar_tut.py reel9 es|en` | ✅ listo para revisar: `reel9\es\export\tutorial-letras-que-caen.mp4` (47,4 s) y `reel9\en\export\tutorial-falling-letters.mp4` (45,0 s) | ytk-estilo-cinta (gancho), fx-y32-e03; música «Funkeriffic» | Arreglado en la 0.37 (Flip-037 6d662c): al caer, cada letra se hundía ~200 px bajo su lugar (el aplastamiento se anclaba al pie de la caja y no al de la letra). |
| 10 | rebote | Tutorial de herramientas | el título cae y rebota con gravedad; al chocar salpica agua | Categoría **animales**: canguro (`reel10\media\canguro-1080.mp4`). `reel10\grabar.sh`: Título limpio «¡SALTA!», Anton amarillo, clave arriba en 0 s y abajo, Motion Tools › Rebote (más amplitud y gravedad), Stock › VFX › Agua y líquidos › «Charco que salta» en blanco, detrás del texto al impacto | ✅ listo para revisar: `reel10\es\export\tutorial-rebote.mp4` y `reel10\en\export\tutorial-bounce.mp4` (62,9 s) | ytk-titulo-barras (gancho), fx-y50-e01; música «Happy Whistling Ukulele» | |
| 11 | letras-saltan | Tutorial de herramientas | las letras saltan de alegría una tras otra y estallan burbujas | Categoría **fiesta**: globos y cupcakes (`reel11\media\`). `reel11\grabar.sh`: Título limpio «¡FIESTA!»/«PARTY!», Anton rosa, Squash & Stretch › Saltos › saltos emocionados, letra por letra, Stock › VFX › Energía › Estallido de burbujas | ✅ listo para revisar: `reel11\es\export\tutorial-letras-que-saltan.mp4` (49,2 s) y `reel11\en\export\tutorial-jumping-letters.mp4` (46,7 s) | yt-sub-gancho (gancho), fx-y24-e01; música «Cumbish» | |
| 12 | tercio-inferior | Tutorial de herramientas | Herramientas › Tercio inferior con **todas** sus variantes (Jorge): Limpio · Barrido · izq., Con línea · Deslizar, Inclinado · Zoom · der., Dos colores · Aparecer · centro, Cargo en barra · segundo acento · Desvanecer, cada uno con sus colores | Categoría **entrevista**: hombre de camisa blanca hablando (Pexels 8048481 → `reel12\media\entrevista-1080.mp4`). `reel12\grabar.sh`: cinco rondas cada 2,2 s, todo con clics reales en el diálogo | ✅ listo para revisar (`tutorial-tercio-inferior.mp4` / `tutorial-lower-third.mp4`, 62 s) | yt-sub-rojo (gancho); música «From Page to Practice» | Arreglado en la 0.37: el cargo de una etiqueta inclinada a la derecha se cortaba (bf8e8), el cargo era gris oscuro sobre etiqueta oscura (a229d), y en «Cargo en barra» el cargo es blanco sobre un acento oscuro (411fa). En inglés el diálogo tiene otras posiciones (muestras de color 826/862/906, Zoom y Desvanecer en la primera fila, alineación 831/879/929): `grabar.sh` las cambia por idioma. |
| 13 | morphing | Tutorial de herramientas | un sol, una estrella y un corazón vuelan con estelas y se convierten en el título, con salpicadura líquida | Categoría **playa** (Pexels 10461487 → `reel13\media\playa-1080.mp4`). `reel13\grabar.sh`: formas y título por MCP; grabado: Ctrl+clic en orden (el título al final, `virales\clickc.ps1 -Ctrl`), Motion Tools › Elementos › Morph, estelas 2 y salpicadura líquida, Transformar | ✅ listo para revisar: `reel13\es\export\tutorial-morphing.mp4` y `reel13\en\export\tutorial-morphing-en.mp4` (25,7 s) | yt-sub-burbuja (gancho); música «Adding the Sun» | |
| 14 | texto-liquido | Tutorial de herramientas | una gota escribe la palabra y un chorro de pintura blanca la subraya | Categoría **arte**: pintura que gotea de un pincel (Pexels 8347727 → `reel14\media\pintura-1080.mp4`). `reel14\grabar.sh`: Stock › VFX › Títulos líquidos › «Letras azules», escribir «PINTA»/«PAINT», Transformar › Escala ~170 %, una línea con la herramienta de línea, Motion Tools › Elementos › Chorro líquido en blanco | ✅ listo para revisar (`tutorial-texto-liquido.mp4` / `tutorial-liquid-text.mp4`, 48 s) | yt-sub-una-palabra (gancho), fx-y92-e01; música «Fresh Focus» | `template_info` no listaba una palabra de una sola letra («NO VAS A CREER»): la «A» quedaba en el video. Arreglado en la 0.37 (30a94). Además `market_search` por MCP devolvía los videos «populares» del panel en vez de lo buscado (el panel lanzaba su propia búsqueda al cambiar de fuente): arreglado en d1c08 y 7fef1, sin compilar todavía; mientras tanto, dejar Stock en Videos › Pexels antes de buscar. |
| 15 | transicion-liquida | Tutorial de herramientas | una avenida de día pasa a la misma de noche con una transición líquida en colores de atardecer | Categoría **ciudad**: avenida de día desde arriba (Pexels 35424639) y de noche (Pexels 26077829) → `reel15\media\dia-1080.mp4`, `noche-1080.mp4`. `reel15\grabar.sh`: Transiciones › Líquidas y VFX, cabezal en el corte y clic en «Remolino blanco, rosa y azul», Colores: rosa → naranja, turquesa → dorado, morado → azul noche | ✅ listo para revisar (`tutorial-transicion-liquida.mp4` / `tutorial-liquid-transition.mp4`, 44 s) | yt-sub-neon (gancho); música «Martini Sunset» | En inglés las transiciones líquidas salen con su nombre interno («Liquid transition 23-01»). Arrastrar una tarjeta con `drag.ps1` deja la app en un arrastre colgado (se sale con Escape): las transiciones se ponen con un clic. `market_search` devolvía los videos del panel (d1c08, 7fef1). |
| 16 | texto-que-se-escribe | Tutorial de herramientas | una mano escribe «welcome» con tiza y la palabra de abajo se dibuja sola en contorno | Categoría **pizarra**: mano que escribe «welcome» (Pexels 3825398 → `reel16\media\pizarra-1080.mp4`). `reel16\grabar.sh`: Texto › Efectos › Hueco, cabezal a 6,3 s, Motion Tools › Recorte (Trim Paths) con 45 fotogramas › Copias. «BIENVENIDOS» / «EVERYONE» | ✅ listo para revisar (`tutorial-texto-que-se-escribe.mp4` / `tutorial-text-writes-itself.mp4`, 30 s) | yt-sub-marcador (gancho); música «Piano Magic Motive» | Recorte necesita un texto con trazo: el estilo «Hueco» lo da. En inglés «Hollow» está en y=360 y la pestaña Trim en x=860. |

## Los 40 tutoriales tipo After Effects (Jorge, 2026-12-19)

Pedido: 40 tutoriales de herramientas tipo After Effects, cada uno en su carpeta con español, inglés y la descripción para YouTube, TikTok, Facebook e Instagram, sin repetir efectos de texto. Están en `E:\FlipStudio\Tutoriales-AE\NN-nombre\{es,en}\` (los reels 9–16 de la tabla de arriba son los tutoriales 01–08). El estado de cada uno está en `Tutoriales-AE\LISTA.md`; las descripciones las escribe `Tutoriales-AE\descripciones.py` (`descripcion.txt` en cada carpeta).

- Grabación: `virales\reelNN\grabar.sh` con `LANG_=es|en` (clics reales en la portable `run-037*`); muchas posiciones cambian en inglés y cada `grabar.sh` las elige por idioma (ver `E:\FlipStudio\Hermes\HERMES-Flip.md`).
- Armado: `virales\fin.sh <reel> <NN-nombre> <salida.mp4> es|en` (exporta el resultado si falta, `armar_tut.py`, exporta, copia a `Tutoriales-AE` y marca la LISTA). Rótulos de los pasos de ~30 letras como mucho, si no salen en dos líneas.
- Arreglado para la 0.37 mientras se hacían: Elástico con escala por claves, arrastre del recuadro de seguimiento, desenfoque de caras que saltaba al pecho/abrigo al agachar la cabeza (d131e, con prueba).
- Seguimientos (sin arreglar): la cuadrícula de anclaje no marca el punto elegido; la Pluma rellena de rosa por defecto (un trazo abierto sale relleno); Suprimir no borró una forma elegida; `set_keyframe` con `quiet` oculta `bad_args`; en inglés la categoría «Rótulos y nombres» de Títulos y sus ejemplos siguen en español; algunos emoji (🥜) se ven raros.

## Virales que faltaban (Jorge, 2026-12-20)

«Al terminar sigues con los videos que dejamos pendiente, puedes utilizar videos similares a los del ejemplo, solo no
uses videos eróticos, de Halloween, navideños o de ninguna fiesta pagana» y «si no encuentras tomas en Pexels usas
ComfyUI para generar los videos». Cada uno en español y en inglés (grabados con la app en cada idioma), con portada.
Carpeta `E:\FlipStudio\pruebas\virales\<clave>\{es,en}`; terminados en `E:\FlipStudio\Virales\NN-clave\{es,en}`.

| # | Clave | Referencia (aTubeCatcher, hoja en `virales\hojas`) | Nuestra versión | Estado |
|---|---|---|---|---|
| 17 | lento | CREATE VIRAL SLOW MOTION EFFECT (`lento.jpg`) | cámara lenta suave (cuadros interpolados) de un perro corriendo | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\17-lento\{es,en}` con portada y `descripcion.txt`. Pexels 41586048 (cachorro, 4K 60 fps → 1080), 3 s a 0,25×; grabado con la 0.37 de prueba (`lento\grabar.sh`, `armar.py es|en`), 40,5 s, -17,3 LUFS; gancho ytk-estilo-resaltado-vertical, música «I Guess What I'm Trying to Say». La IA tardó ~6 min (en el reel a 4×). Arreglado en la 0.37: el lector de video repetía y saltaba cuadros al ir lento (0,25× daba saltos y la versión suave salía con cuadros repetidos). |
| 18 | esquinas | How to Make VIRAL ROUND CORNERS (`esquinas.jpg`) | esquinas redondeadas, bordes suaves y marco de papel sobre una toma aérea | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\18-esquinas\{es,en}` con portada y `descripcion.txt`. Toma aérea de la carretera; Máscara › Rectángulo (ancho, alto, esquinas 35 %, bordes suaves), Sombra paralela y fondo del proyecto en Desenfoque; 40,5 s, -16,8 LUFS; gancho ytk-estilo-esquinas-vertical, música «Alls Fair In Love». Arreglado en la 0.37: relleno desenfocado detrás de la máscara, nombre e intensidad del desenfoque. Pendiente: la vista previa de la ventana se ve blanda con sombra + desenfoque (la exportación sale nítida). |
| 19 | papel | Ali Abdaal Paper Transition (`papel.jpg`) | persona recortada como pegatina de papel con borde blanco, a saltos | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\19-papel\{es,en}` con portada y `descripcion.txt`. Pexels 7005918 (hombre con trofeo) sobre la foto de papel 20818870; Eliminar fondo › Recortar personas, Fusión › Estilos de capa › Trazo (blanco, 18) y Sombra paralela, Posterizar tiempo a 12; 49,5 s, -16,6 LUFS; gancho ytk-tipo-apilado-vertical, música «Brewing Potions». Arreglado en la 0.37: los estilos de capa no seguían el recorte (el trazo contorneaba el cuadro entero y no se veía). |
| 20 | intro | Unlock VIRAL Video Intros (`intro.jpg`) | título metálico dorado con barrido sobre un paisaje | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\20-intro\{es,en}`. Nubes sobre montañas; Títulos › Título limpio, plantilla Oro, estirado al final, entrada «Brillo que florece»; 47 s, -18,3 LUFS; gancho ytk-titulo-cuadro-vertical, música «Strength of the Titans». Arreglado en la 0.37: el oro ya no se apaga tras el brillo. |
| 21 | clones | YOU NEED TO TRY THIS (`probar.jpg`) | la misma persona aparece varias veces al cruzar (cuadros congelados recortados) | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\21-clones\{es,en}`. Pexels 10240526 (hombre ante un muro, al revés); Eliminar fondo › Recortar personas sobre una copia sin recortar y «Congelar en una pista nueva» a 1,6, 2,5 y 3,4 s; 42 s, -17,5 LUFS; gancho ytk-cinetico-cortes-vertical, música «Experimental Test Subject». Nuevo en la 0.37: Congelar en una pista nueva. El congelado se hizo por MCP (el menú del clic derecho no sale en la captura de la ventana). |
| 22 | calidad | 5 TRICKS for Better Quality (`calidad.jpg`) | 5 trucos de calidad en Flip | ✅ para revisar (2026-12-20): `E:\FlipStudio\Virales\22-calidad\{es,en}`. Pexels 40350857 (calle con casas de madera); Ajuste (contraste, altas luces, sombras, saturación), Filtros › Turquesa y naranja, Efectos › Nitidez y Viñeta, Exportar › Mejor calidad; 53 s, -16,9 LUFS; gancho ytk-tipo-capitulo-vertical, música «Behind Enemy Lines». |
| 23 | doble | «Double exposure» de CapCut (vídeo de Jorge, `doble\ref.mp4`), copiado casi cuadro por cuadro: subtítulos, títulos, tarjetas y ritmo | doble exposición: tocas la cámara y tu día pasa por tu silueta | ✅ para revisar (2026-12-23): `E:\FlipStudio\Virales\23-doble\{es,en}`. Protagonista y tomas generadas con ComfyUI, 10 clips de Pexels, voz local, música «Screen Saver». Se graba con `doble\pasos.py`, `montar.py`, `sonido.py`. |
| 24 | doble-android | el mismo, con la app de Android | igual, en el celular | ✅ para revisar (2026-12-23): `E:\FlipStudio\Virales\24-doble-android\{es,en}`. Grabado en el emulador con la 0.1.10 local (`android\tut\doble\grabar.py`); música «Del Rio Bravo». **No publicar antes de que la 0.1.10 esté en Google Play:** usa el botón nuevo «Clip compuesto». |

## Carpeta «nuevos virales» (pedido de Jorge del 2026-12-23)

35 reels de `C:\Users\bajoe\Videos\aTubeCatcher\nuevos virales` (`snapgram.io_<id>.mp4`), **uno por uno**, copiando lo más fiel posible subtítulos, títulos, tarjetas y ritmo, en es y en.
Guiones de referencia: `E:\FlipStudio\pruebas\virales\nuevos\t1.txt` y `t2.txt`; hojas de cuadros en `nuevos\hojas\<id>.jpg`. Molde: `virales\doble`. Lo de Android se graba en el teléfono de Jorge.

**Regla (Jorge, 2026-12-23): cada tutorial se hace en las dos apps, escritorio y Android, en español e inglés (como «doble»).
Un reel está terminado con sus cuatro videos.**

| # | Referencia | Clave | Efecto | Dificultad | Estado |
|---|---|---|---|---|---|
| 25 | `zwt7mm4ps4u1` | portal | tocas la cámara, el cuadro se encoge y tú quedas fuera (máscara con fotogramas clave + quitar fondo) | fácil | **listo** en las dos apps, `Virales/25-portal` y `25-portal-android` |
| 26 | `wnipjyjrl1ai` | montañas | el nombre del lugar sube detrás de las montañas al levantar los brazos | fácil | **listo** en las dos apps, `Virales/26-montanas` y `26-montanas-pc` |
| 27 | `9hmxhpln8na6` | foco-color | deporte en blanco y negro con un cuadro a color y borde blanco | fácil | **listo** en las dos apps, `Virales/27-*` |
| 28 | `rp035j97jhi0` | ciudad | título detrás de los edificios y destellos blancos al ritmo | fácil | **listo** en las dos apps (2026-12-24), `Virales/28-*` |
| 29 | `wr7n7msa3lkb` | silueta | silueta blanca que parpadea antes de aparecer | fácil | **listo** en las dos apps (2026-12-24), `Virales/29-*` |
| 30 | `cbfyj1pailgn` | aparecer | apareces de la nada con «Flashback» | fácil | **listo** en las dos apps (2026-12-24), `Virales/30-*` |
| 31 | `dk51yua0f8i2` | copias | copias tuyas aparecen en un lugar vacío | fácil | **listo** en las dos apps (2026-12-24), `Virales/31-*` |
| 32 | `4le8ar45lnlw` | pasaporte | pasaporte que barre la cámara y cambia de lugar | fácil | **listo** en las dos apps (2026-12-24), `Virales/32-*` |
| 33 | `oi4gqchvfueh` | gimnasio | de la sala al gimnasio en plena caída | fácil | **listo** en las dos apps (2026-12-24), `Virales/33-*` |
| 34 | `59w4s7tjtb3t` | multitud | quieto entre gente en cámara rápida | media | **listo** en las dos apps (2026-12-24), `Virales/34-*`; Android necesita la 0.1.12 y la PC la 0.37.1 (Eco temporal) |
| 35 | `dyiou3e0dhao` | cielo | cielo en cámara rápida detrás de ti | fácil | **listo** en las dos apps (2026-12-24), `Virales/35-*`; mismas versiones que el 34 |
| 36 | `5py5xs3p5j4v` | paneles | paneles de tu día se abren detrás de ti | media | **listo** en las dos apps (2026-12-24), `Virales/36-*`. Falta en la PC: «Sustituir» un solo clip conservando máscara y claves (el celular ya lo tiene) |
| 37 | `yfi9gcdi37b5` | franja | franja de cortes rápidos que crece detrás | media | **listo** en las dos apps (2026-12-25), `Virales/37-*` |
| 38 | `kb372jv7uax8` | piezas | apareces armado por piezas al ritmo | media | **listo** en las dos apps (2026-12-25), `Virales/38-*` |
| 39 | `pr9c86w4yjxm` | salto | siluetas blancas que saltan | media | **listo** en las dos apps (2026-12-25), `Virales/39-*` |
| 40 | `oghzl7f67zql` | dia-noche | cuadros de día y de noche | media | **listo** en las dos apps (2026-12-25), `Virales/40-*` |
| 41 | `fac9tt882o47` | texturas | tu cuerpo relleno de imágenes | media | **Android listo** (2026-12-25), `Virales/41-texturas-android`; falta la versión de PC |
| 42 | `jw5v0wivkc9v` | recortes | jugada aislada sobre blanco | media | **Android listo** (2026-12-25), `Virales/42-recortes-android`; falta la versión de PC |
| 43 | `bpndk1ex17nq` | toque | tu copia te toca y cambias de lugar | media | **Android listo** (2026-12-25), `Virales/43-toque-android`; falta la versión de PC |
| 44 | `44t7lu47qeej` | zoom-fotos | alejar foto dentro de foto | media | **Android listo** (2026-12-25), `Virales/44-zoomfotos-android`; falta la versión de PC |
| 45 | `82qvh30u6bhs` | marco-dedos | marco con los dedos abre otro video | media | **Android listo** (2026-12-25), `Virales/45-marco-android`; falta la versión de PC |
| 46 | `cn1oy3tm6p0l` | publicacion | el video sale de su publicación | media | **Android listo** (2026-12-25), `Virales/46-publicacion-android`; falta la versión de PC |
| 47 | `1a9lvkulxt03` | cuadricula | cuadrícula de franjas con la persona delante | media | **Android listo** (2026-12-25), `Virales/47-cuadricula-android`; falta la versión de PC |
| 48 | `3k7g39771t09` | collage | collage de cuadros al ritmo | media | **Android listo** (2026-12-25), `Virales/48-collage-android`; falta la versión de PC |
| 49 | `0jcf1195lg93` | controles | controles del teléfono flotando | media | **Android listo** (2026-12-25), `Virales/49-controles-android`; falta la versión de PC |
| 50 | `44w6t0bv7num` | dibujo | un auto se dibuja con un chasquido | difícil | **Android listo** (2026-12-25), `Virales/50-dibujo-android`; falta la versión de PC |
| 51 | `7c8nhjyy9h6g` | pantallas | pantallas del teléfono detrás de ti | media | **Android listo** (2026-12-25), `Virales/51-pantallas-android`; falta la versión de PC |
| 52 | `ax30vzrcew3z` | reproductor | reproductor de música flotante | media | pendiente |
| 53 | `rc02b9ow3c3d` | letra | letra de canción detrás de ti con efectos | media | pendiente |
| 54 | `iubdmga4ve1f` | marcos | marcos dentro de marcos y destellos | media | **Android listo** (2026-12-25), `Virales/54-marcos-android`; falta la versión de PC. El resultado completo sale de `marcos/sin_ventana.py` |
| 55 | `yu3ja8xrfdup` | espalda | cortes por lugares con la espalda fija (seguimiento) | difícil | pendiente |
| 56 | `qgvga1rtsd0i` | gorra | gorra lanzada a la cámara (croma) | difícil | pendiente |
| 57 | `cun8o1q389mm` | brillo | persona que brilla; allá con IA de pago, aquí con recorte y resplandor | adaptar | pendiente |
| 58 | `l1pus2ffkhmb` | titulos-doble | títulos de doble exposición; allá con IA de otra marca, aquí con lo del reel 23 | adaptar | pendiente |
| 59 | `oum0bachvuf6` | luz | cambiar la luz; allá con IA de otra marca: ver si Flip lo logra, si no, avisar a Jorge | adaptar | pendiente |

Fuera: cambio de cara (TikTok, app ajena), animación que habla (Flip no mueve la boca), foto dentro del texto, look de
cine nocturno y texto AE sobre papel (repiten reels 3, 8 y los tutoriales).

## Versiones horizontales (16:9), 2026-12-22

Los virales 1–8 y 17–22 están rehechos en horizontal, en español e inglés, con acercamientos por zona (carpetas `pruebas\virales\hvNN`). Junto con los 40 de AE, están entregados con portada 1920×1080 y `descripcion.txt` en `E:\FlipStudio\Tutoriales-Horizontales` (ver su `LISTA.md`; `entregar_h.py`).

## Estado del 2026-12-25, 21:20

1. Celular (Android): entregados 41 a 49 y 54. Grabados y a la espera de sus voces: 50 y 51 (al resultado del 51 se le quitó la cola en negro). En fila: 53 y 55. Faltan las tomas de 52, 56, 57, 58 y 59.
2. ComfyUI: `gpu/lote11.sh` … `lote16.sh`, uno tras otro (cada uno salta lo ya hecho). Después, los videos de brillo, títulos y luz a partir de las fotos del lote 12.
3. Voces, solo con ComfyUI cerrado: `voces_varias.sh dibujo pantallas reproductor letra espalda gorra brillo titulos luz`; armar con `acaba2.sh <reel> "<canción>"`.
4. Escritorio 41 a 59: guiones `<reel>-pc/grabar.py` en prueba; la grabación de verdad, con ComfyUI cerrado: `graba_pc.sh <reel>-pc "es en"`.
5. App: 0.37.1 (6429d compilando, 79a29 por subir) y rehacer al final el paquete Play 0.1.12. Canciones en `E:\FlipStudio\pruebas\virales\canciones-41-59.md`.

**Ideas anotadas para la app de escritorio:** en «Desenfoque gaussiano», una casilla «Repetir los bordes» (como After Effects): hoy el borde del cuadro se oscurece y hay que agrandar el clip (reel 56).
- Efecto «Temperatura» (`adjust.temperature`): el control va de 3000 a 7000 con el neutro en 6500, así que casi no deja calentar la imagen. El sombreado ya admite hasta 10000: basta subir `maxValue` a 10000 (reel 59).
- Un efecto que mueve la imagen (Sacudida, Ondas…) sobre un clip recortado no mueve su recorte: queda un contorno doble (reel 53). El recorte debería ir antes que los efectos, como en CapCut.
- MCP: falta una orden para poner una capa de ajuste suelta con un efecto (la app sí puede: `addAdjustmentClipWithEffect`).
