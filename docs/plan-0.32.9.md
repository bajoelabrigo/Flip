# Plan 0.32.9 — chequeo de edición en ventana de todas las demás plantillas

Jorge (2026-12-07): «Ok, ahora vas a chequear una por una todas las demás plantillas que están en el stock, chequea que
se puedan editar sin problemas en ventana, y corriges lo que sea necesario».

Alcance: las 1221 plantillas de Stock que no son kit ni fx-* (los kits y los 775 fx-* se pasaron en la 0.32.8).

| # | Qué | Cómo | Estado |
|---|---|---|---|
| 1 | Pasada en ventana, horizontal | `edit.py` (scratchpad): insertar, video en cada hueco, cada texto 1,5 veces más largo, comprobar que el panel lo muestra, 4 cuadros, deshacer hasta dejar la línea de tiempo como estaba | hecho, 1221 |
| 2 | Pasada en ventana, vertical | lo mismo en 1080×1920 con la portable 0.32.9-a | hecho, 1221, sin errores de la app |
| 3 | Título a dos líneas que se salía por arriba (h-texto-receta y 16 más) | d477f: la caja crecida se corre dentro del cuadro y sus claves de Y con ella | hecho y visto en ventana |
| 4 | Campo que desaparecía del panel al escribirle el texto de otro campo encimado (ad-v-evento y 4 más) | 1c6ed + prueba 43f2a: una copia lo es solo si la plantilla los hizo iguales | hecho y visto en ventana |
| 5 | Título que crecía por debajo de la foto de al lado (r-unboxing) | 3f5a4 + prueba: los huecos de foto/video que no tienen el título encima cuentan como «otros» para crecer | compilado; falta verlo en ventana |
| 6 | Sospechas vistas en hojas con etiqueta (26) | capturas a tamaño completo sin etiqueta (`edit-cap.py`) | 25 eran la etiqueta o una animación (entrada, zoom final, máquina de escribir); real solo r-unboxing |

Casos de diseño que no son fallos: el título glitch de cyber-monday, los créditos de h-texto-creditos, plantillas
horizontales con bandas en vertical, cuadros a mitad de una animación de entrada o salida, st-flores (letra cursiva en
mayúsculas, así es la fuente).
