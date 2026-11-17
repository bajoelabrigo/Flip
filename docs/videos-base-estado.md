# Videos de base — estado para retomar (actualizado 2026-11-17)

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
| Fuego 21798952 (=22806113) | f21 | 24 módulos de una primera pasada MUESTREADA (no sirve) | **hecho**, 24 rehechos dibujo por dibujo, comparación completa | — |
| Fuego 26467463 | f26 | **hecho**, 10, comparación completa | e10: dibujado un ciclo de las alas; los otros 7 ciclos solo cambian colores y brillo |
| Electricidad 1908013 | z19 | **hecho**, 13, comparación completa | — |
| Electricidad 24055788 | (crear sección) | e01, e02 hechos | e03 chispa y anillo 1,5–2,3; e04 barrido 2,6–3,7; e05 rayo 3,7–3,9; e06 catálogo 4–9; e07 barrido blanco 9,2–9,5; e08 bola 9,9–10,3; e09 rayos tenista 10,2–12; e10 barrido bici 12,2–13; e11 contornos bici 13–16,1; e12 anillo oval 16,2–16,5; e13 chispas portátil 16,7–18,6; e14 círculo radial 18,7–19,1; e15 remolinos texto 19,2–21,9; e16 gran barrido 21,9–22,4; e17 contorno ícono 22,7–25,1; e18 estallido de rayos 25,2–25,5; e19 masa en texto 25,9–27,4; e20 anillo y trazos 27,4–28,1; e21 lento/no lento 28,4–40,2; e22 burbujas y anillos 41–42,3; e23 arcos en texto 42,5–43 |
| Electricidad 22809113, 58324467 | — | sin empezar | todo |
| Explosiones 22815458, 28720706; mixtos 38264631, 32067681 | — | sin empezar | todo |
| Transiciones, títulos, tercios y redes (ver `videos-base.md`) | — | sin empezar | todo |

## Reglas aprendidas (para los ayudantes)
- Formas grandes con `P(contorno)`/`HP`, nunca filas de trazos (bordes en escalera).
- Humo: borde de bultitos (cada bulto) y la sombra como formas propias (`DRAWINGS_shadow`), `STYLE="flat"`.
- Títulos como texto aparte (`ref_pack.title`), no dibujados.
- Comparar desde `TIMES[0]` (lo hace `ref_compare_pack.py`).
