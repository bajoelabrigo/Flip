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
