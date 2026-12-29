# Flip Studio 0.41: motion graphics

Rama `flip/v0.41-motion` (worktree `codigo\Flip-041`). Sin publicar: espera el sí de Jorge y sale con un grupo de cambios.

## De dónde sale
Jorge pidió (2026-12-29) analizar un video de motion graphics, decir si cabe en la app, investigar a fondo y crear un skill. Cabe: `render_scene` ya
dibuja cuadro a cuadro con código; faltaban el kit, la guía y el método.

Estudiado: cinco videos (v2_P83zZmtY, exDMmwHpd7Q, 0N0NHlvMEWs, vpnVit-AJLs, 5j4HmfgPCDI), el de los cinco repositorios (WgAKivcTL7w) y sus repositorios,
**solo leídos**: nada se descargó, instaló ni ejecutó.

| Repositorio | Licencia | Qué tiene | Qué se tomó (idea, no código) |
|---|---|---|---|
| heygen-com/hyperframes | Apache-2.0 | HTML a MP4, el mejor método de cortes | misma dirección y velocidad a los dos lados del corte; sin vaivén de relleno; pausa antes del clímax |
| lemomo-ai/lemo-opuscar | mixta: código MIT, guías **no comerciales** | 99 estilos | nada copiado; confirma: música primero, revisión en una sola tanda |
| GovinduSasanka/opus-motion-library | MIT | 615 piezas para Remotion | datos: mostrar la cantidad además de la cifra |
| Vincentwei1021/video-shotcraft | Apache-2.0 | 124 planos de tarjetas | montón → abanico → elegida; reparto cada vez más rápido |
| artemnovitckii/claude-animation-skills | MIT | 16 estilos | cifra que acompaña a la línea; nunca inventar datos |

No conviene instalarlos en Flip: casi todos piden Remotion (de pago para empresas de más de 3 personas) o su propio Chrome y Node, y nuestro dibujador ya lo hace dentro de la app.

## Hecho
- `scene-kit/kit/motion.js`, `examples/motion.js`, `guides/motion.md`, `guides/index.md`, skill `escena-motion`, README, catálogo del MCP, galería
  (tarjeta, video y español; los demás idiomas, sin traducir como los otros estilos), prueba `styles.size()` = 16.
- Skill personal `motion-graphics` (`~/.claude/skills`), con revisión automática `scripts/revisa.py`.
- Muestras: `E:\FlipStudio\pruebas\motion` (`motion_h/v.mp4`, `motion_fh/fv.mp4`; escenas en `escenas/`, sonido `sonido.py`).

## Falta
- El visto bueno de Jorge a las muestras.
- Compilar, `precheck`, abrir la galería en ventana y dibujar el ejemplo con `render_scene` dentro de la app.
- Página `/claude/` (es y en) y tutorial del estilo, con otra historia.
- Subir la versión del plugin y de la app.
