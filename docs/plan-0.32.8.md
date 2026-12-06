# Plan 0.32.8 — lo que Jorge decidió tras los 100 proyectos

Jorge (2026-12-05), sobre las tres preguntas de la 0.32.7: «1. Rehacerlo, 2. Quita el fondo, 3. 2 líneas», y después:
«prefiero que la caja sea más grande para que entre todo el texto… Sí, hazlo así como recomiendas».

| # | Qué | Cómo | Estado |
|---|---|---|---|
| 1 | fx-y92-e04/e05/e08: título horneado letra a letra | `ref_pack.merge_letter_titles` (worktree `Flip-032-vfx`): cada letra es un clip con su recorrido; el panel lo ve como un título (`letters:<clip>`) y se reescribe con más o menos letras. `set_template_text` por MCP acepta los `letters:` | hecho; en ventana «HOLA» bien, un texto largo amontonaba las letras (ancho tomado de la palabra vieja y tamaño animado sin achicar): arreglado en `retitleLetters` (2366a; además la línea recta va por su cuerda y a nivel si casi lo está, e05 se metía en «THIS»). Probado en ventana corto y largo, horizontal y vertical, y las 36 plantillas con letras sueltas iguales que antes. Tarjeta `thumbnail-wide-es` de e04 rehecha («LINDA SONRIS A») |
| 2 | Títulos de Stock con fondo opaco a pantalla completa | `bgremove.py` quita el «Fondo» (y lo que tapaba) de 111 `tit*`; la tarjeta lleva una foto de ejemplo debajo. Copias en `E:\FlipStudio\pruebas\tit-fondo-antes` | **descartado** (Jorge, 2026-12-05: «déjelas mejor como estaban con su fondo, se ven mejor»). Se probó con placa o sombra en 96; los 111 volvieron a ser idénticos a lo publicado. Scripts en `Flip-032-vfx/tools/scene_templates/sin_fondo` |
| 3 | Título largo en caja fija | Si en una línea queda a menos de 3/4 de su tamaño, va a dos líneas (corte en un espacio) y la caja crece hacia arriba/abajo según su alineación, sin pisar otro texto. No en tercios (el nombre no se parte) ni sobre una placa de una línea (rombo, barra) | hecho y probado en ventana |
| 4 | 200 proyectos de prueba más | Arreglos: copias de un texto en el mismo lugar o en una fase posterior siguen al campo (6ca2c y `phasefix.py` en 28 paquetes, copias en `E:\FlipStudio\pruebas\fases-antes`); caja más grande que el cuadro se queda dentro (d20e2) | hecho |
| 5 | Chequeo en ventana de todos los kits (YouTube, Instagram, TikTok) y los fx-*, horizontal y vertical | Tandas de 60 en una sola ventana (insertar, 8 cuadros, deshacer), hojas por tanda | hecho: h00–h39 y v00–v39 sin errores de la app; lo raro coincide con su miniatura |

