# Videos de base — estado para retomar (actualizado 2026-11-24, pausa)

**Pausa del 2026-11-24 (Jorge pasa a otro proyecto):** 25 de 40 videos terminados y comparados (comparaciones en `E:/FlipStudio/tienda/vfx-estudio/videos-base/estudio-<video>/comparacion-original-vs-flip.mp4`). Nada corriendo. Al volver: seguir las tres transiciones en curso desde donde dice su fila (24003182 e17 desde 1242, 24233504 e23 desde 1494, 32173824 e09); después títulos, tercios y redes; al final la electricidad. Ritmo: 2–3 agentes para que el saldo de 5 horas llegue justo al restablecimiento (ver memoria feedback-saldo-eficiente).

**Al 2026-11-24: 25 de 40 videos terminados** (21612734, 23506208, 53434525, 45359259 y 50502562 listos). En curso: 24003182, 24233504 y 32173824. Después: títulos, tercios y redes; al final la electricidad.

**Al cerrar el 2026-11-17 (Jorge: «dale descanso a la máquina»):** 18 de 40 videos terminados. En curso los dos
mixtos (38264631: e01–e14 de 53; 32067681: e01–e08 de 53). Al retomar: seguir 38264631 desde e15 (notas en la fila)
y 32067681 desde la revisión de e05–e08; después transiciones, títulos, tercios y redes; al final la electricidad
(22809113 desde e05, 58324467) y el e08 de 22815458. Para cada mixto falta crear su `ref_<video>.py` de sección
(como `ref_28720706.py`), renderizar y comparar.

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
| Transición 21612734 | t21 | **hecho**, 30 + e06p, comparación completa (polvo brillante con emisor propio, aprobado por Jorge); e26 hilos finos con coincidencia 0,45–0,75 | e30: puntas de la estrella algo redondeadas |
| Transición 23506208 | t23 | **hecho**, 23, comparación completa | e06 y e22 aproximados (±5–10 px); en e10 «TWO» queda algo pegado a «EDITABLE» |
| Transición 24003182 | (crear sección) | lista hecha (26 + 14 títulos como texto; 24 fps); e01–e08 hechos (e04 ±8–10 px en 379–392; e05 una sola pasada; e07 624–632 solo revisado a grandes rasgos) | e09 hecho (789–830; ±5–10 px, falta segunda pasada 789–804); e10–e11 hechos, e12 hecho (966–1006, ±10 px; 983–984 mitad derecha pendiente), e13 hecho (1027–1058, una pasada en su mayoría) | e12 983–984 rehacer mitad derecha (ver su docstring); e14–e15 hechos (e15 1177–1180 ±5–10 px), e16 hecho, e17 a medias (1227–1249) | seguir e17 desde el cuadro 1250 (ver su docstring); e18–e26 (lista en `tools/scene_templates/ref_24003182_LIST.txt`); repasar e01 dibujos 14 y 16 (abajo izquierda) y 29–37, e03 cuadro 284 |
| Transición 24233504 | (crear sección) | lista hecha (32 transiciones + 4 títulos; 30 fps); e01–e12 hechos (e10–e11 tinte con OPACITY_tint 0,7; el tinte quieto 809–836 y el texto 27,2–27,9 s no entran en ningún elemento) ; e12–e15 hechos (e15 revisado a 0,8x), e16 hecho (1209–1235; 1213–1218 sin segunda pasada), e17–e23 hechos (e22 una pasada), e24 a medias (1506–1524) | seguir e24 desde el cuadro 1525 (ver su docstring); e25–e32: lista en `tools/scene_templates/ref_24233504_LIST.txt` |
| Transición 45359259 | t45 | **hecho**, 9, comparación completa | e09: faltan los bordes magenta alrededor de los huecos (solo están en las curvas); e08 363–366 y e09 con una sola pasada |
| Transición 50502562 | t50 | **hecho**, 8 + 2 títulos, comparación completa | título «LIQUID TRANSITIONS» algo más angosto que el original (otra fuente); e06–e08 una sola pasada en parte |
| Transición 53434525 | t53 | **hecho**, 11 + 1 título, comparación completa | e11 se ve tosco en la comparación (manchas rosadas angulosas, faltan burbujas redondas): rehacer con segunda pasada; e03–e07 ±5–10 px |
| Transición 32173824 | (crear sección) | lista hecha (24 elementos + 5 títulos; 60 fps, dibujos a doses); e01–e02 hechos (e02: DRAWINGS_win es la ventana a la toma, color de relleno provisional), e03–e05 hechos (e03 819–835 y e04 930–996 a 1,6x; e05 una pasada, 1107–1127 aproximado), e06 hecho (una pasada), e07 hecho (1390–1403 sin segunda pasada), e08 hecho (dedos 1521–1527 por releer), e09 a medias (2393–2531) | seguir e09 desde el cuadro 2533 (ver su docstring); e10 – e24: lista en `tools/scene_templates/ref_32173824_LIST.txt` |
| Títulos, tercios y redes (ver `videos-base.md`) | — | sin empezar | todo |

## Reglas aprendidas (para los ayudantes)
- Formas grandes con `P(contorno)`/`HP`, nunca filas de trazos (bordes en escalera).
- Humo: borde de bultitos (cada bulto) y la sombra como formas propias (`DRAWINGS_shadow`), `STYLE="flat"`.
- Títulos como texto aparte (`ref_pack.title`), no dibujados.
- Comparar desde `TIMES[0]` (lo hace `ref_compare_pack.py`).
