# Videos de base (Jorge, 2026-11-16)

40 videos en `OneDrive\FlipStudio\Videos de base` (copia de trabajo en `E:\FlipStudio\tienda\vfx-estudio\videos-base`,
hojas de vista en `_vistas\vista-01…10.png`). Son videos de presentación de paquetes de efectos 2D dibujados a mano:
cada uno muestra los efectos sueltos, sobre videos y en una cuadrícula de catálogo.

**Criterio (Jorge: «el mismo que ya tenemos para los lowerthirds»):** casi iguales al original, cuadro por cuadro,
transiciones incluidas, sin inventar. Cada efecto se estudia en hojas de cuadros (10 cps, con número de cuadro) antes de
escribirlo, se rehace a mano con nuestro generador (nada calcado de los píxeles), se renderiza con la app y se compara
lado a lado con el original (`comparacion-original-vs-flip.mp4`); se corrige y se pasa al siguiente sin esperar. Al
final, todas las comparaciones juntas a Jorge. Nada se publica. Donde el original muestra el logo de su marca, va el
hueco del logo (logo de Flip).

**Colores (Jorge, 2026-11-16):** todo efecto tiene que dejar cambiar sus colores. Cada color va como relleno, trazo,
brillo o parada de degradado de las formas (nunca dentro de una imagen), así la sección «Colores» del panel Plantilla
(0.32) los muestra y los cambia. Falta comprobarlo en ventana con estos efectos.

## Inventario por familia

| Familia | Videos | Qué traen |
|---|---|---|
| Agua y líquidos | 36189143 (25 de agua), 4498638, 21114145, 37498543, 38665455, 50287364, 26206919 (salpicones) | gotas, chorros, salpicones, ondas, charcos, líquidos de anime |
| Transiciones líquidas | 21612734, 23506208, 24003182, 24233504, 32173824, 45359259, 50502562, 53434525 | barridos y manchas que tapan la pantalla |
| Títulos líquidos | 23555189, 34240753, 39634167, 52923002 | textos que entran y salen con líquido |
| Tercios y redes | 39880637, 52059047, 52076951, 52589536, 54600799, 57009305 | tercios inferiores líquidos y de redes sociales |
| Humo | 7808697 (26 de humo), 21114231, 21241950, 28430177 | bocanadas, columnas, «puf», polvo |
| Fuego | 21798952 (= 22806113, el mismo video), 26467463 | llamas, bolas de fuego, rastros |
| Electricidad y energía | 1908013, 24055788, 22809113, 58324467 | rayos, arcos, energía |
| Explosiones | 22815458, 28720706 | explosiones con humo y chispas |
| Mixtos (fuego, energía, acción) | 38264631, 32067681 | de todo un poco |

## Orden
1. Agua (sigue lo que ya está hecho): 36189143 primero (su catálogo muestra cada efecto solo y limpio).
2. Humo: 7808697, después los otros tres.
3. Fuego, electricidad y energía, explosiones.
4. Transiciones, títulos, tercios y redes.

## Estado
| Video | Efectos | Rehechos | Comparación | Notas |
|---|---|---|---|---|
| 36189143 (agua, Pixflow) | 25 | 25 (`a36_01`…`a36_25`, `ref_36189143.py`) | `estudio-36189143/comparacion-original-vs-flip.mp4` | 14 salen solos (10–19 s); 11 solo en el catálogo 3x3 (21,6–33,3 s, cada celda pasa 3 efectos) |
| 4498638 (líquidos planos, MFX Monster) | 22 | 22 (`b44_01`…`b44_22`, `ref_4498638.py`; desde el 2026-11-17 todos menos M2 **dibujo por dibujo** a mano en `ref_4498638_mNN/vNN.py`, método en `tools/scene_templates/DRAWING_BRIEF.md`) | `estudio-4498638/comparacion-original-vs-flip.mp4` | M1–M14 sueltos (38–52 s): remolino, nube, taza, cometa, arcos, anillo, cúpula que gotea, uve, gota, rizo, barrido con degradado, títulos; V1–V11 sobre video (7–24 s): abanicos, anillos, título que gotea, hebras, pétalos, chorreado, título rosa, multicolor. La zona de colores (24,5–38 s) repite M1/M4 con otros colores. **No hecho:** el remolino con glitch de 21 s (es una distorsión de la imagen, no un líquido) y la entrada 3D del título de 7,3 s (un movimiento de cámara) |

**Método aprobado (Jorge, 2026-11-16, M1 y M3):** cada dibujo del original se lee a ojo sobre una cuadrícula (`ref_grid.py`, `ref_frames.py`) y se escribe a mano como trazos y gotas (`ref_draw.py`); `ref_overlay.py` pone el contorno nuestro en rojo sobre el original para corregir. Nada se copia del video. Jorge: «hazme todos los videos y al final me mandas».

**Generador:** `Sim.body_paint` (un degradado en el cuerpo, `scene.gradient`) y `Sim.foam_palette` (la segunda capa de otro color que el blanco) se sumaron para este video.
