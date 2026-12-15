# Plan 0.34 — Plantillas para videos largos

Rama `flip/v0.34-plantillas` (worktree `codigo\Flip-034`), salida de `main` tras la 0.33.1 (PR #74).

Jorge (2026-12-15): «he visto plantillas que quisiera que duren más, pero cuando las alargo se alargan en loop, lo cual me
gusta, pero quisiera que se le pudiera poner un tiempo de duración antes del ease out; hay plantillas que tienen audio,
debería poderse desconectar; cuando entro a la plantilla por dentro no es fácil volver a la principal; la vista previa de
las plantillas salen 3, debería salir solo una y en tamaño horizontal».

## Qué trae
1. **Mantener en pantalla** (junto a Repetir, que sigue siendo lo de siempre): `Clip::holdAtUs` / `holdUs`,
   `core/TemplateHold`. La plantilla entra, se queda `holdUs` y después sale. `templateExitUs` busca sola dónde empieza la
   salida (último momento quieto con las capas en pantalla); se puede cambiar con «Detener en el cabezal». Los videos de
   dentro siguen corriendo y la música sigue sonando mientras espera, hasta donde alcance su archivo. Estirar el borde del
   clip cambia la espera y la salida queda siempre al final.
2. **Sonido de la plantilla**: casilla para apagarlo y «Separar audio» (panel Plantilla y clic derecho). Sale suelto, sin
   enlazar: borrarlo no borra la plantilla. No se ofrece en las que no tienen sonido.
3. **Volver al video**: franja propia arriba de la línea de tiempo y botón en el panel; al volver queda seleccionada la
   plantilla. El botón «Principal» de antes desaparecía con la barra angosta.
4. **Vista previa de Stock**: las horizontales usan `preview_wide_url` (una sola imagen, a todo el ancho del panel).
5. **Huecos de foto o video encendidos o apagados** (Jorge, 2026-12-15): ojo en cada hueco y casilla para todos
   (`setTemplateSlotShown`, usa `Clip::disabled`). Apagado no se dibuja; llenarlo lo enciende.

## Estado
- Visto en ventana con la primera compilación (1, 2, 3 y 4). Corregido de ahí: el campo «Tiempo extra» no seguía al borde del clip.
- Si la música de la plantilla dura justo lo que ella, se acaba en su final y la espera queda en silencio.
- Detección probada en Python con las 2399 plantillas (hoja de 48 títulos y tercios: todas se detienen completas).
- Pruebas: `sceneTemplateStaysBeforeItsExit`, `sceneTemplateSoundComesOutLoose`.
- Falta: compilar con el punto 5, probar en ventana y el «sí» de Jorge para publicar.

## Pendiente
- Lo mismo en la app de Android y el editor web.
