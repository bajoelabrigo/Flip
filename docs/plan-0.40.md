# Flip Studio 0.40: dos estilos de documental

Rama `flip/v0.40-documentales` (worktree `codigo\Flip-040`). Sin publicar: sale con el siguiente grupo de cambios.

## De dónde sale
Jorge pasó cinco documentales de YouTube (2026-12-28) y pidió un estilo para ese tipo de video. Vistos cuadro a cuadro son dos, más uno que ya teníamos (Maniquí):

| Estilo | `style` | Skill | Qué tiene |
|---|---|---|---|
| Cine oscuro | `noir` | `escena-cine-oscuro` | casi negro, siluetas con borde de luz, haces, niebla, cámara entre figuras, multitudes, cuerpo que pasa a chispas |
| Expediente impreso | `dossier` | `escena-expediente` | recortes en trama, papel cuadriculado, cinta de un color, etiquetas negras, cifras que cuentan, latigazo entre planos |

## Hecho
- `scene-kit/kit/noir.js`, `scene-kit/kit/dossier.js`, letra Anton (OFL) en `scene-kit/fonts`.
- Ejemplo y guía de cada uno, `guides/index.md`, skills, README del plugin, catálogo del MCP, galería «¿Qué quieres crear?» (español traducido), prueba `guidesShipAndRead`.
- Primer uso real: short de Enoc (`E:\FlipStudio\pruebas\enoc`, escena `escenas/corto.js`).
- Versión larga (2:46, aprobada por Jorge el 2026-12-28, sin publicar): `arma_largo.py` + `nuevos.js` → `escenas/largo.js`; voz `voces.py`, tiempos `tiempos_largo.py`, mezcla `sonido_largo.py`.
- Lo aprendido: las figuras que hacen algo (lanzar, caminar) no se arman girando un recorte: Wan sobre verde → RIFE a 30 cuadros → recorte (`anima.py`, `procesa.py`). La voz plana suena a IA: medir el recorrido del tono (el narrador de referencia da 5,8 semitonos; Santiago con `exaggeration` .8, 5–6) y comparar la transcripción, porque a veces mete palabras entre frases. «Enoc. La más…» se oye «a la más»: evitar vocal o «la» tras una consonante final.

## Falta
- `tools/precheck.ps1`, compilar en GitHub y abrir la galería en ventana.
- Subir la versión en `CMakeLists.txt`, notas y ficha de la Store.
- Muestras en la página `/claude/` (es y en) cuando Jorge lo apruebe.

## Para después (vistos, sin hacer)
- Dos copias de Flip abiertas pisan el `.mcp.json` del plugin de Claude.
- `scene-kit/examples/cutaway.js`: las compuertas apuntan hacia el agua baja.
- Las categorías de Stock que vienen del servidor cambian de idioma solo al reabrir.
