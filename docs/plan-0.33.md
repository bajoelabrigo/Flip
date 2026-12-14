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

## Falta

1. Compilación de Windows en CI en verde (`gh run view <id> --json conclusion`).
2. **Prueba en ventana** con la portable en `pruebas\`: grabar una demo de 10 s y abrir el `.mp4`
   (que se vea solo la ventana, cursor y anillos en su sitio), `check_safe_zones` con un texto
   abajo en un proyecto vertical, un `apply` con `$ref`.
3. Probar el plugin en local: `claude --plugin-dir ./plugin/flip-studio` con la portable en el PATH.
4. El alias del MSIX solo se puede probar con el paquete instalado (después de `msstore.yml`).
5. PR a `main`, notas `release-notes/0.33.0.md`, versión en `CMakeLists.txt`.

Ideas de los videos de referencia que quedan para después: comparar un render con un video de
referencia (paleta y ritmo) y un storyboard en JSON que se convierta en un lote de `apply`.
