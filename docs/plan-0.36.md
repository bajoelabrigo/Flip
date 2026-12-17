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

## Pendiente

- SAM 2 en la GPU: partir la atención o usar CUDA/DirectML; hoy en el procesador es inservible para videos de más de
  unos segundos.

- `normalize_volume` decía pico -1 dB y la revisión dio +0,5 dB (música sola, reel 1): no puso el limitador.

- `duplicate_clip` con pista de destino o «encima» (hoy la copia va debajo y hay que crear pista y mover).
- Quizá una op `text_behind_subject` (duplicar + recorte rvm + texto en medio) de una vez.
- `insert_template` con `scale` o `size` para los textos (hoy: `set_transform` de toda la plantilla).
