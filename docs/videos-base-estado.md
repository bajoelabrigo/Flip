# Videos de base — estado para retomar (actualizado 2026-11-24, pausa)

**Pausa del 2026-11-24 (Jorge pasa a otro proyecto):** 25 de 40 videos terminados y comparados (comparaciones en `E:/FlipStudio/tienda/vfx-estudio/videos-base/estudio-<video>/comparacion-original-vs-flip.mp4`). Nada corriendo. Al volver: seguir las tres transiciones en curso desde donde dice su fila (24003182 e17 desde 1242, 24233504 e23 desde 1494, 32173824 e09); después títulos, tercios y redes; al final la electricidad. Ritmo: 2–3 agentes para que el saldo de 5 horas llegue justo al restablecimiento (ver memoria feedback-saldo-eficiente).

**Al 2026-12-02: LOS 40 VIDEOS TERMINADOS Y SUBIDOS.** Últimos: 23555189 = y23 (9 títulos en vfx:titulos, 14 transiciones en categoría transition / vfx:transiciones: build_vfx manda los «Transición» de un paquete y a transiciones), 22809113 = z22 (36 de electricidad; e36 = chispa blanca nueva, e06 rehecho), 58324467 = z58 (4 de electricidad plana; el cierre de marca no se dibujó, como en los demás paquetes). En vivo: 3620 plantillas, 775 fx-*. Ojo: ref_grid/ref_overlay/ref_frames muestran bajo la etiqueta t el cuadro de t+1/30 (un cuadro tarde); dentro de un elemento no importa (todo corre igual), pero las comparaciones de efectos parpadeantes salen desfasadas un cuadro. Pendiente para segundas pasadas: fuente de HIGH QUALITY, trazo de Amatic, salidas que se derriten, huecos de los brazos de E19, ruedas de 22809113 e09 (arcos 3–6 px corridos). Subir: build_vfx --best-thumb --only <prefijo> → publish.py → publish_delta.py <lista> → tar + scp (con apply_fx.sh) + ssh bash /tmp/apply_fx.sh.

**Al cerrar el 2026-11-17 (Jorge: «dale descanso a la máquina»):** 18 de 40 videos terminados. En curso los dos
mixtos (38264631: e01–e14 de 53; 32067681: e01–e08 de 53). Al retomar: seguir 38264631 desde e15 (notas en la fila)
y 32067681 desde la revisión de e05–e08; después transiciones, títulos, tercios y redes; al final la electricidad
(22809113 desde e05, 58324467) y el e08 de 22815458. Para cada mixto falta crear su `ref_<video>.py` de sección
(como `ref_28720706.py`), renderizar y comparar.

**Segundas pasadas del 2026-12-01 (subidas a Stock, 776 fx-*):** x22 e08 dibujado (nave entre asteroides, 92 dibujos; al final de ELEMENTS para no mover semillas); h11 e11 releído dibujo por dibujo; t53 e11 con burbujas redondas y contornos suaves; l50 títulos en Bangers con contorno y sombra al ancho del original (ref_pack: TITLES aceptan "stroke" y "shadow"); l54 con núcleos blancos y brillo en los rayos; t45 e09 con bordes magenta en todos los huecos (`_RIMS` generado por script, regenerar si cambia DRAWINGS); t32 e08 1521–1527, e14 2928 y e22 con las hebras 3369–3381. Después (mismo día, subido): t32 e14 entero releído (±6 px), l54 e04 alas dibujo por dibujo (131 dibujos), l52 con brillos (DRAWINGS_gloss) en los 12. Las 178 transiciones llevan `cutSec` en template.json (build_vfx.cut_moment; en `paquetes/` y publicado): la app 0.32.2 las pone en el corte. Luego (subido): l58 con bordes blancos y halos (DRAWINGS_edge + GLOW_edge) y salpicones que se mueven en la pausa; l39 con brillos (DRAWINGS_gloss*), e07 con su cadencia real, salida de e09 corregida; l57 con salidas de e04/e07 cuadro a cuadro y vetas (DRAWINGS_vein/vlight/glint). Notas que quedan: los brillos son bandas de borde duro (los del original son degradados suaves); ref_overlay._frame_at(f/30) muestra el cuadro (f+1)/30 (todo va un cuadro adelantado, uniforme); cuerpos sueltos en l58 e01 1–5, e03 gotas ~9; l57 e06 corona ~15 px angosta.

**2026-12-02 (cierre): degradados y brillos suaves subidos.** `ref_pack` acepta `GRADIENT` (cuerpo), `GRADIENT_<lista>` y `"gradient"` en TITLES: `([(pos, color[, alfa]), ...], ángulo[, "screen"])`; con `"screen"` el degradado queda fijo a la pantalla (vfx_liquid_gen estira la caja con dos motas invisibles en las esquinas). Hechos: brillos de l52/l39 con bordes que se desvanecen; t32 e01 e06 e07 e10–e22 (las tres franjas planas pasan a un degradado medido); m38 e32; l50 e04 (título); c26 e25b; h28 e11; y92 e02/e07/e08. Radiales (GRADIENT con dict {"kind": "radial", "center", "scale"}): m38 e08 y e19 hechos. Queda solo f21 e20 (el halo naranja que abraza al amarillo sobre el rojo: un brillo recortado al rojo, no se pudo con GLOW) y detalles bajo 1 px. **VIDEOS DE BASE CERRADOS.** Nota: en las comparaciones los colores se ven algo corridos (verdes más claros, rojos más oscuros) también en los planos: es de la conversión del video, no de los dibujos.

**2026-12-02: TODAS LAS SEGUNDAS PASADAS TERMINADAS Y SUBIDAS (776 fx-*).** Además de lo de la pausa: t23 e06, t53 e03/e05, t50 e04 (Titan One), t42 entero (e01 e02 e03 e16 e22), z22 e09 (arcos), l58 e01/e03, l57 e04/e06/e07, l50 (chispas en e01 e02 e07 e10 e11 e12; e01 arco 138), l54 e01/e02 (chisporroteo), m38 (e18 redibujado, e14 redibujado con letras que se queman una a una, e26/e27 un cuadro antes y lenguas releídas, brillo más fuerte en todas las llamas). f26 e10: los 8 ciclos repiten la forma (bien así). z24 30,9–31,67 s: es e13 en el catálogo (nada que añadir). Lo que queda son detalles finos anotados en cada docstring («Not captured»): degradados de brillo (motor), motas de menos de 1 px, sombreado interior de llamas.

**Pausa 2026-12-01 noche (límite de uso):** subidos hoy además: humo h78 (e03 e04 e06 e09 e13), h28 (e02 e03 e06 e08), h11 e12; t40 (e01 e12 e15 e26 entero), t45 e08, t21 e30, t42 (e18 e30); títulos y92 e08, y34 e09, y23 e19, y63 (9); t23 e10 e22, t53 e04, t50 e01 e02. **Hechos pero SIN subir** (renderizar con vfx_water, comparar, build_vfx --best-thumb, publish, publish_delta): t23 e06, t53 e03 e05, t50 e04, t42 e16 e22 (y lo que deje el ayudante de t42: e01 e02 e03), tercios l58/l57/l50/l54 y fuego/electricidad/mixto (f26 e10, z24, z22 e09, m38) según sus commits. Al retomar: `git log --oneline -40` y subir esos.

Rama `flip/v0.32-vfx` (worktree `codigo\Flip-032-vfx`). Método: `tools/scene_templates/DRAWING_BRIEF.md`.
Jorge: «hazme todos los videos y al final me mandas» — nada se manda ni se publica hasta terminar.

## Cómo retomar (siempre igual)
1. `git log --oneline -5` en el worktree: todo lo dibujado está en commits (módulos `ref_<video>_<clave>.py`).
2. Mirar la tabla de abajo: cada fila dice qué falta. Un módulo que importa ya cuenta como hecho; «falta» es solo lo
   que dice la columna.
3. Integrar = el módulo de sección `ref_<video>.py` (usa `ref_pack.register_pack`) + `SECTIONS` en `vfx_water.py`.
4. Renderizar: `VFX_HEIGHT=1080 py vfx_water.py --exe "E:/FlipStudio/pruebas/FlipStudio-0.32-pasar/Flip Studio/flipstudio.exe" --only <prefijo>_<clave>,...`
5. Comparar: `py ref_compare_pack.py <video> <prefijo>` (saca los tiempos de TIMES; arma `comparacion-original-vs-flip.mp4`).
6. Commit después de cada video o de cada tanda (nunca dejar dibujos sin commit al cerrar).

## Subida a Stock (Jorge, 2026-11-25)
Jorge revisó las comparaciones y está de acuerdo: **al terminar los lower thirds se sube todo a Stock** (los videos terminados hasta ese momento). El resto (títulos, redes, electricidad, repasos) se sigue haciendo poco a poco y se sube después.
**En el mismo paso se publica la 0.32** (los elementos usan su motor): unir `flip/v0.32-vfx` a `flip/v0.32`, precheck, compilación en GitHub, prueba en ventana, PR/tag 0.32.0/release/MSIX; los elementos en Stock piden 0.32. Jorge: MSIX a Partner Center y TXT `version` (aprobado 2026-11-25).

### Cómo se suben (investigado 2026-11-26)
- Stock › Stickers › VFX solo acepta Lottie: estos elementos van como **plantillas nativas** (Stock › Plantillas, entrega
  «scene-template»: zip con template.json + project.json + media/), como decía `plan-vfx.md`.
- No existe todavía el paso elemento → paquete. Camino corto: `build.py` (build_package + render de miniatura y vista
  previa con la portable 0.32) con un modo que recorra las secciones `ref_*` de `vfx_water.SECTIONS`
  (`vfx_liquid_gen.build(name, seed)` ya da un `scene.Template`, id `vfx-liquido-propio-<name>-<seed>`, categoría «vfx»);
  luego `publish.py` (añadir categorías en CATEGORY_NAMES y la regla minAppVersion **0.32.0** para estos ids, antes de
  la de 0.31) y `publish_delta.py` / `apply_delta.sh` para el servidor, al mismo tiempo que sale la 0.32.
- Licencia: Jorge confirmó el 2026-11-26 «sí, los subes todos».

## Orden (Jorge, 2026-11-24)
Terminar las tres transiciones en curso (24003182, 24233504, 32173824) y después los tercios (lower thirds); luego títulos y redes; al final la electricidad. Ritmo repartido para que el límite semanal dure hasta el restablecimiento: un agente a la vez.

## Orden anterior (Jorge, 2026-11-17)
La electricidad que falta (22809113 desde e05, y 58324467) va **al final de todo**: es la que más saldo gasta. Antes: explosiones, mixtos, transiciones, títulos, tercios y redes.

## Tabla
| Video | Prefijo | Estado | Falta |
|---|---|---|---|
| 36189143 agua | a36 | hecho (antes del método a mano) | — |
| 4498638 líquidos planos | b44 | **hecho**, 22, comparación completa | — |
| 21114145 líquido blanco | c21 | **hecho**, 28, comparación completa | — |
| 37498543 líquidos de colores | c37 | **hecho**, 21 (e12/e19 = repeticiones de e01), comparación completa | — |
| 50287364 líquidos verdes | c50 | **hecho**, 12, comparación completa | — |
| 26206919 salpicones | c26 | **hecho**, 39 (con e25b, e27b), comparación completa | — |
| 38665455 agua | c38 | **hecho**, 18, comparación completa | — |
| 7808697 humo | h78 | **hecho**, 20 (14 solos + 6 del catálogo), sombra a mano, comparación completa | mejorar si Jorge lo pide: siluetas de e06/e09/e13 y más sombra en e03/e04/e06 |
| 21114231 humo | h11 | **hecho**, 33, con borde de bultitos (`ref_pack.scallop`), comparación completa | e11 desplazado 20–40 px (rehacer); e12 muestreado cada 6 cuadros |
| 21241950 humo | h21 | **hecho**, 10, borde de bultitos, comparación completa | — |
| 28430177 humo | h28 | **hecho**, 12, comparación completa | bultitos del borde algo lisos (e06), sombras aproximadas (e02, e03, e08) |
| Fuego 21798952 (=22806113) | f21 | **hecho**, 24 rehechos dibujo por dibujo, comparación completa | — |
| Fuego 26467463 | f26 | **hecho**, 10, comparación completa | e10: dibujado un ciclo de las alas; los otros 7 ciclos solo cambian colores y brillo |
| Electricidad 1908013 | z19 | **hecho**, 13, comparación completa | — |
| Electricidad 24055788 | z24 | **hecho**, 22 (e06 = catálogo; los pares de brillo/pixelado repiten), comparación completa | quizá un contorno chispeante 30,9–31,67 (parece e13) |
| Electricidad 22809113 | (crear sección) | e01–e04 hechos | e05 (empieza en 18,13) – e35: lista y ventanas en `tools/scene_templates/ref_22809113_LIST.txt` |
| Electricidad 58324467 | — | sin empezar | todo |
| Explosiones 22815458 | x22 | **hecho**, 26 de 27, comparación completa | e08 (escombros que flotan, ~115 cuadros) va al final junto con la electricidad |
| Explosiones 28720706 | x28 | **hecho**, 13 + 5 títulos (texto como clip, desde `TITLE`), comparación completa | — |
| Mixto 38264631 | m38 | **hecho**, 56 (53 + 3 extra del catálogo), comparación completa | llamas algo simplificadas y el brillo más suave que en el original lista en `tools/scene_templates/ref_38264631_LIST.txt` |
| Mixto 32067681 | m32 | **hecho**, 55 (53 + 2 extra), comparación completa | — |
| Transición 21612734 | t21 | **hecho**, 30 + e06p, comparación completa (polvo brillante con emisor propio, aprobado por Jorge); e26 hilos finos con coincidencia 0,45–0,75 | e30: puntas de la estrella afiladas (2026-12-01; esquinas de los P duplicadas) |
| Transición 23506208 | t23 | **hecho**, 23, comparación completa | e06 y e22 aproximados (±5–10 px); en e10 «TWO» queda algo pegado a «EDITABLE» |
| Transición 24003182 | `ref_24003182.py` (t40) | **hecho**: 26 elementos, renderizados y comparados (`estudio-24003182/comparacion-original-vs-flip.mp4`) | 2026-12-01: e12 983–984 mitad derecha, e01 14/16 abajo a la izquierda y el SOUND FX de e15 hechos. e26 #15 y #16 redibujados (2026-12-01); faltan #17–#24 (remolino de ~12 bandas negras con bordes azules, 10–40 px corridas): redibujarlas enteras con recortes de 2,2–4x |
| Transición 24233504 | t42 | **hecho**, 32, comparación completa | muchos bordes ±4–8 px; e22 y algunos con una sola pasada |
| Transición 45359259 | t45 | **hecho**, 9, comparación completa | e09: faltan los bordes magenta alrededor de los huecos (solo están en las curvas); e09 con una sola pasada; e08 363–366 redibujados (2026-12-01; 363 trazos del remolino y lámina cian, 364–366 cada media luna); el magenta de 363–366 sigue de primera pasada |
| Transición 50502562 | t50 | **hecho**, 8 + 2 títulos, comparación completa | título «LIQUID TRANSITIONS» algo más angosto que el original (otra fuente); e06–e08 una sola pasada en parte |
| Transición 53434525 | t53 | **hecho**, 11 + 1 título, comparación completa | e11 se ve tosco en la comparación (manchas rosadas angulosas, faltan burbujas redondas): rehacer con segunda pasada; e03–e07 ±5–10 px |
| Transición 32173824 | `ref_32173824.py` (t32) | **hecho**: 24 elementos + 5 títulos, renderizados y comparados (`estudio-32173824/comparacion-original-vs-flip.mp4`) | segunda pasada: e08 dedos 1521–1527, e14 2920–2932 (±15 px), e22 hebras 3369–3381; los degradados son tres franjas planas (se notan los escalones en e13–e22) |
| Tercio 39880637 | `ref_39880637.py` (l39) | **hecho**: 10 tercios + 19 títulos, renderizados y comparados (`estudio-39880637/comparacion-original-vs-flip.mp4`) | segunda pasada: e01 con lector nuevo por cuadro, e07 cadencia 24/s, e09 salida unos cuadros antes que el original; brillos de las barras en la pausa no dibujados |
| Tercio 52059047 | `ref_52059047.py` (l52) | **hecho**: 12 elementos (tercios y círculos de redes, logos = huecos) + títulos, renderizados y comparados (`estudio-52059047/comparacion-original-vs-flip.mp4`) | segunda pasada: brillos (gloss) no dibujados, textos no escalan en la salida |
| Tercio 52076951 | `ref_52076951.py` (l50) | **hecho**: 12 tercios tipo plumón + títulos (2 en coreano), renderizados y comparados (`estudio-52076951/comparacion-original-vs-flip.mp4`) | segunda pasada: nuestra letra no tiene contorno ni sombra y es más ancha que la de plumón (los títulos se salen de la barra); las letras crecen con la barra en el original y aquí salen ya grandes; destellos eléctricos y brillos no dibujados |
| Tercio 52589536 | `ref_52589536.py` (l58) | **hecho**: 8 placas de redes con entrada en llamas (íconos y envato = huecos) + 16 títulos, renderizados y comparados (`estudio-52589536/comparacion-original-vs-flip.mp4`) | segunda pasada: bordes blancos brillantes y halos no dibujados; salpicaduras que siguen en la pausa = un dibujo |
| Tercio 54600799 | `ref_54600799.py` (l54) | **hecho**: 4 tercios eléctricos de redes (íconos = huecos) + 6 títulos, renderizados y comparados (`estudio-54600799/comparacion-original-vs-flip.mp4`) | segunda pasada: núcleos blancos y brillo de los rayos no dibujados (rayos como trazo de color); alas de e04 = bucle de 4 dibujos |
| Tercio 57009305 | `ref_57009305.py` (l57) | **hecho**: 7 redes con agua de dibujos animados (íconos = huecos) + 7 títulos, renderizados y comparados (`estudio-57009305/comparacion-original-vs-flip.mp4`) | segunda pasada: salidas de e04/e07 a dos; vetas internas no dibujadas |
| Títulos, tercios y redes (ver `videos-base.md`) | — | sin empezar | todo |

## Reglas aprendidas (para los ayudantes)
- Formas grandes con `P(contorno)`/`HP`, nunca filas de trazos (bordes en escalera).
- Humo: borde de bultitos (cada bulto) y la sombra como formas propias (`DRAWINGS_shadow`), `STYLE="flat"`.
- Títulos como texto aparte (`ref_pack.title`), no dibujados.
- Comparar desde `TIMES[0]` (lo hace `ref_compare_pack.py`).

## Prueba en ventana de las 775 con la 0.32.3 (2026-12-03)
Horizontal y Short, una por una (`mcp_e2e.py --window`, `insert_template`, 8 cuadros cada una; 0 errores). Arreglado:
- Títulos, marcadores y nombres que seguían en inglés (c26, c37, c38, b44, l39/l50/l52/l54/l57/l58, nombres de y23/y34/y92/m38).
- c26 e01–e10 estaban dibujados del tamaño de una celda de la cuadrícula del original: `ref_cell.py` los amplía (transición = cubre el cuadro; salpicón = 60 % del alto, centrado).
- Todo elemento «Transición: …» es categoría transición aunque su pack no sea `t` (b44, c21, c26, c37, c38, c50, h11): en un Short cubre en vez de quedar en una franja 16:9, y cae en el corte.
- c21 w23 con su título («ÚSALO EN TU / VIDEO»); z22 e15 palabras separadas; a36/b44 vuelven a armarse (art_box sin módulo).
Quedan (detalles finos, dibujo a mano): c21 w14 bordes en escalera; m32 e08 dibujos 0–8 toscos (borde recto); c37 e16 agua en columnas rectas; t32 e08/e09/e14, t40 e02, h11 e14, f26 e03 bordes rectos sueltos; m38 chispas muy pequeñas (fieles al original). Las transiciones que no tapan todo (t42 e02/e07/e08/e09, t32 e03/e05…) son así en el original.
