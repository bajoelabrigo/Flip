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
| 21114145 líquido blanco | c21 | 28 dibujados | w24 y w25: pasar los agujeros elípticos a contorno P/HP; renderizar todo y `ref_compare_pack.py 21114145 c21` |
| 37498543 líquidos de colores | c37 | **hecho**, 21 (e12/e19 = repeticiones de e01) | comparación completa con `ref_compare_pack.py 37498543 c37` |
| 50287364 líquidos verdes | c50 | **hecho**, 12 | comparación completa |
| 26206919 salpicones | c26 | e01–e33, e35–e37 dibujados | e30–e33 revisión final; e34 sin dibujar (barrido rojo y gris a negro, ~33.1–34.0 s); e36 le faltan 43.87–44.6 s; renderizar y comparar |
| 38665455 agua | (crear `ref_38665455.py`) | 15 módulos en disco | ver qué falta del video (hoja de contactos), sección, render, comparación |
| 7808697 humo | h78 | e01–e14 con borde de bultitos | `DRAWINGS_shadow` a mano (formas celestes) en e02–e09, e12–e14 y `STYLE="flat"`; e08 dibujos copiados → leerlos; piezas solo del catálogo (e15+: anillo de bocanadas, remolino morado, puf lila, anillo punteado) |
| 21114231 humo | (crear sección) | 13 módulos en disco | terminar video, sección, render |
| 21241950 humo | (crear sección) | 9 módulos en disco | terminar video, sección, render |
| 28430177 humo | (crear sección) | 7 módulos en disco | terminar video, sección, render |
| Fuego 21798952 (=22806113), 26467463 | — | sin empezar | todo |
| Electricidad 1908013, 24055788, 22809113, 58324467 | — | sin empezar | todo |
| Explosiones 22815458, 28720706; mixtos 38264631, 32067681 | — | sin empezar | todo |
| Transiciones, títulos, tercios y redes (ver `videos-base.md`) | — | sin empezar | todo |

## Reglas aprendidas (para los ayudantes)
- Formas grandes con `P(contorno)`/`HP`, nunca filas de trazos (bordes en escalera).
- Humo: borde de bultitos (cada bulto) y la sombra como formas propias (`DRAWINGS_shadow`), `STYLE="flat"`.
- Títulos como texto aparte (`ref_pack.title`), no dibujados.
- Comparar desde `TIMES[0]` (lo hace `ref_compare_pack.py`).
