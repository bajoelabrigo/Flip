---
description: Graba la ventana de Flip Studio mientras hace una tarea, para un tutorial o un reel
argument-hint: "[qué mostrar, p. ej. quitar el fondo de un video]"
---
Graba una demostración de Flip Studio haciendo: $ARGUMENTS

1. Prepara el proyecto para que la demostración empiece limpia.
2. `start_ui_recording({fps:30, cursor:true})`.
3. Haz la tarea por MCP, con pausas cortas entre pasos para que se vea cada resultado.
4. `stop_ui_recording()` y comunica la ruta del `.mp4` y la del `.events.json`.

La ventana no debe mostrar datos personales, cuentas ni la cara de nadie.
