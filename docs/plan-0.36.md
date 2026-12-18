# Plan 0.36 (rama `flip/v0.36`, worktree `codigo\Flip-035`)

Arreglos que salen al hacer los reels de `docs/plan-virales.md` (rama `flip/stock-llt4`, checkout `codigo\Flip`).
**No se publica sola** (Jorge, 2026-12-17): sale cuando se junten varios cambios, junto con el paquete «Música libre»
con «⚠ YouTube» en las canciones de Rafael Krux (`flip-addons` f8bc2).

## Hecho (compilación de prueba lanzada el 2026-12-17; Jorge pidió compilar para seguir los reels con lo corregido)

- MCP `search`: palabras de los tutoriales de CapCut llevan a nuestra op («remove background», «text behind» →
  `segment_clip`; «speed ramp» → `set_speed_curve`; «captions» → `generate_subtitles`; «pexels»/«stock» →
  `market_search`; «music» → `add_music_bed`; «voiceover» → `local_tts_generate`). Prueba en `searchFindsOps`.

- Títulos letra a letra (fx-y34, fx-y92, fx-y23): `set_template_text` con `size` agranda la palabra entera (antes
  fallaba), escribir el mismo texto ya no es un fallo, y un espacio estrecho se lee («QUITA EL», no «QUITAEL»).
  Prueba en `sceneTemplateLetterTitleIsOneField`.
- `list_sounds`: la música libre y los efectos de sonido instalados con su ruta (para `import_media` y
  `add_music_bed`). Antes el agente no tenía forma de llegar a la música.

- El diálogo «Exportación terminada» se cierra solo cuando la exportación la empezó el agente (`mcp.exportByAgent`);
  queda el aviso con «Mostrar en la carpeta». Jorge lo vio abierto tras el reel 1. (Va en la compilación siguiente.)

- `segment_clip` devuelve `job_id`: `get_job {id, wait}` avisa al terminar el recorte (antes había que leer
  `inspect().notice` en bucle y la espera se alargaba; Jorge, 2026-12-17).
- `start_ui_recording` pinta encima los diálogos de la app (Recortar sujeto…): antes salía el editor en gris.

- **Velocidad del recorte** (Jorge: «ningún usuario va a esperar»). Medido el 2026-12-17 con 13,5 s de 1080×1920 (408
  cuadros): RVM tarda 96–118 s; el modelo solo, 204 ms por cuadro con 24 hilos y 118 ms con los núcleos físicos. RVM y
  Restorer pasan a `kPhysicalCores` (lo que la 0.34 hizo con los demás): ~60 s esperados. RVM sigue en el procesador a
  propósito (con WebGPU el recorte sale vacío). La vez de 7 min la causaba el bucle de espera del agente (un proceso
  de Flip nuevo cada 5 s); con `job_id` ya no hace falta. SAM 2 con WebGPU no cabe (449 MiB contiguos) y cae al
  procesador: minutos por segundo de video. La descripción de `segment_clip` lo dice y manda a `rvm` para personas.

- **Exportar un vertical a su tamaño** (2026-12-17): `export_video({width:1080, height:1920})` sacaba 1920×3412 —
  el exportador lee `height` como el lado corto («1080p»)— y la respuesta anunciaba 1080×1920. Ahora el par
  ancho/alto, o el alto largo del propio proyecto, se toman como el cuadro; `output` usa la misma regla que el
  exportador. Prueba `exportVerticalSizeIsTheFrame`.
- **Búsqueda por frases de tutoriales** («remove background», «text behind», «speed ramp», «auto captions»,
  «stock video») va a la operación correcta aunque una palabra suelta coincida con otra.
- Medido en ventana con la compilación de prueba: recorte RVM de 16 s en 1080×1920 = 51–61 s (antes 96–118 s),
  `segment_clip` devuelve `job_id`, la grabación muestra el diálogo «Recortar sujeto».

### Hallado en el reel 2 (rampa de velocidad, 2026-12-18; sin compilar todavía)
- **Velocidad personalizada › Aplicar** ponía la rampa siempre en una pista nueva y dejaba vacía la del clip, mientras la
  ventana decía «Aplicado como una copia… el clip original no se modifica» (falso: lo reemplaza). Ahora, como CapCut,
  queda en su sitio si cabe y solo sube a una pista nueva si choca con el clip siguiente; el aviso dice eso (15
  idiomas). Lo mismo por MCP (`set_speed_curve`). Pruebas `speedCurveOnAudioClipRetimesAndReplaces` (ajustada) y
  `speedCurveApplyMovesUpWhenItRunsIntoTheNextClip`.
- **Reproducir con la línea de tiempo vacía** corría el cabezal sin fin (01:13 / 00:00). Ahora no hace nada, salvo al
  grabar voz. Prueba `playOnEmptyTimelineDoesNothing`.
- `insert_template` de una plantilla no instalada ahora dice cómo bajarla (`market_download {id, wait:60}`).
- Herramientas: `drag.ps1 -Title` (arrastrar en la ventana de la curva), `esc.ps1` (cierra el arrastre que deja colgado
  arrastrar una tarjeta de Medios); anotado en `tools/e2e/README.md`.
- **Comprobado en ventana (2026-12-18, compilación de prueba run 50241514855, commit a22af, portable en
  `pruebas\run-036c`):** la rampa queda en «Video 1» sin pista vacía y el aviso nuevo se lee; Play con la línea de tiempo
  vacía no se mueve de 00:00; `insert_template` de una plantilla que falta dice cómo bajarla; con el paquete en inglés
  (`DRIFT_TEXT_STYLES_DIR`) Títulos muestra «Faith and verses», «Verse», «Thy word is a lamp…».
- **Pendiente (Stock, no la app):** en Títulos › Trending las tarjetas de las plantillas de Stock son imágenes hechas en
  español («Tu texto aquí», «CHICA LINDA»); con la app en inglés hacen falta sus tarjetas en inglés (como `render_lang.py`
  hace las `*-es` de las plantillas).
- **Títulos en el idioma de la app:** con la app en inglés, las categorías («Fe y versículos»…) y las tarjetas («Tu texto
  aquí») de Títulos salían en español: vienen del paquete de Stock `textos.plantillas`, escrito solo en español. La app
  ahora lee mapas por idioma en los paquetes de estilos de texto (`labels`, `sampleTexts`, `texts` de cada parte) y los
  vuelve a leer al cambiar de idioma; prueba `textStylePackFollowsUiLanguage`. En `flip-addons` (`textstyles_en.py`) va
  el paquete en inglés. **Falta, con la tanda:** rehacer el paquete y subirlo a `packages` antes del `index.json`
  (junto con la música de Krux).

- **Stock subido (2026-12-18, Jorge: «sube solo lo del stock»):** `textos.plantillas` 1.3.0 (inglés) y `musica.libre` 1.1.0
  («⚠ YouTube» en las 10 de Rafael Krux) en `packages`, índice desplegado (flipstudio-web 16da0); firmas comprobadas
  bajándolos de internet. La app 0.36.0 se había quedado para la próxima tanda: el PR #77 está unido a main con la
  versión 0.36.0 y sus notas, pero el tag v0.36.0 se quitó y se cancelaron release y MSIX. **Update (2026-12-18,
  Jorge):** la 0.36.0 sale ya: notas rehechas incluyendo los paquetes de Stock; el tag v0.36.0 sale sobre main tras
  su confirmación por Telegram.

## Pendiente
- Vista previa borrosa tras importar un video 4K (2160×3840): queda en baja calidad hasta reiniciar la app, aun con otro proyecto (2026-12-17, run-036a).
- `export_video` informa `w: 608` con `height:1080` en un proyecto 1080×1920 aunque el archivo sale 1080×1920 (run-036a; revisar con el arreglo del tamaño).

- `insert_template` con `at`/`duration` no devuelve el id del clip (sin ellos da `clip_id`): devolver siempre `id`.
- `set_clip_speed` llega hasta 4×: una espera de 60 s no se puede acelerar a 2 s en un solo clip (se corta en dos).
- `review_timeline({loudness})` dio pico +0,2 dB y el archivo exportado mide -1,7 dBFS: no siempre coincide con lo exportado.
- `mask.expand` en una máscara de recorte (shape media) no cambia nada visible: revisar si se aplica al mate.
- `stop_ui_recording` dice `frames: 0` aunque el video tenga todos sus cuadros.

- SAM 2 en la GPU: partir la atención o usar CUDA/DirectML; hoy en el procesador es inservible para videos de más de
  unos segundos.

- `normalize_volume` decía pico -1 dB y la revisión dio +0,5 dB (música sola, reel 1): no puso el limitador.

- `duplicate_clip` con pista de destino o «encima» (hoy la copia va debajo y hay que crear pista y mover).
- Quizá una op `text_behind_subject` (duplicar + recorte rvm + texto en medio) de una vez.
- `insert_template` con `scale` o `size` para los textos (hoy: `set_transform` de toda la plantilla).
