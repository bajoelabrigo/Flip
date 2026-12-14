# Plan 0.33 — MCP para videos de promoción y plugin para Claude

Rama `flip/v0.33-mcp` (worktree `codigo\Flip-033`), salida de `main` en 15f7a. Nace del plan de
promoción (`Flip/docs/plan-promocion.md`): reels verticales sin cara hechos con Claude sobre Flip.

## Hecho (2026-12-14)

| Commit | Qué |
|---|---|
| e9d23 | `check_safe_zones({platform, start, end, tolerance})`: textos, subtítulos y gráficos que quedan bajo los botones de TikTok / Reels / Shorts (márgenes de 1080×1920 escalados al lienzo; `all` = el más estricto). Mide la tinta de las letras, no la caja |
| d78a5 | `start_ui_recording` / `stop_ui_recording` / `ui_recording_status`: graba la ventana del editor (solo la ventana, `grabWindow`) a MP4 con cursor y anillos de clic opcionales, y un `.events.json` con clics, rueda y ops del MCP en píxeles de la grabación |
| c2a60 | `apply` resuelve `{"$ref":"N.path"}` con valores que devolvieron ops anteriores del mismo lote (crear un texto y animarlo en una sola llamada) |
| c6187 | MSIX: alias `flipstudio.exe`, para que un cliente MCP arranque `flipstudio --mcp-stdio` sin la ruta de WindowsApps |
| 436bd | Plugin de Claude Code `plugin/flip-studio` (skills `reel-flip`, `guia-de-estilo`; comandos `/reel`, `/gancho`, `/subtitulos`, `/quitar-fondo`, `/antes-despues`, `/zonas-seguras`, `/grabar-demo`) y catálogo `.claude-plugin/marketplace.json`. `claude plugin validate` pasa |

Pruebas nuevas en `tst_mcp`: `checkSafeZonesFlagsTextUnderButtons`, `uiRecordingNeedsTheWindow`,
`applyResolvesBatchRefs`.

## Probado en ventana (2026-12-14, portable 436bd en `E:\FlipStudio\pruebas\FlipStudio-0.33-prueba`)

- `apply` con `$ref`: crea el texto y lo baja a y=1700 en una llamada.
- `check_safe_zones` (tiktok): marca ese texto por el borde de abajo; un `platform` desconocido da `bad_args`.
- Grabación: MP4 1920×1010 a 30 fps (197 fotogramas en 6,56 s, 0 perdidos), solo la ventana; flecha y
  anillo justo en cada clic; `.events.json` con clics en píxeles de la grabación y las ops del MCP.
- Detalle menor: `ui_recording_status` después de parar sigue diciendo los `frames` de la última grabación.
- CI 49375154973: todo bien salvo el tope de tamaño del catálogo corto (subido en 93d64).

## Falta

1. ~~Compilación de Windows en CI~~: en verde (run 49384707907, 93d64), todas las pruebas pasan.
2. Probar el plugin en local: `claude --plugin-dir ./plugin/flip-studio` con la portable en el PATH.
3. El alias del MSIX solo se puede probar con el paquete instalado (después de `msstore.yml`).
4. PR a `main`, notas `release-notes/0.33.0.md`, versión en `CMakeLists.txt`.

Ideas de los videos de referencia que quedan para después: comparar un render con un video de
referencia (paleta y ritmo) y un storyboard en JSON que se convierta en un lote de `apply`.
