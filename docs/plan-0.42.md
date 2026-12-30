# Plan 0.42: luz real, física y sonido propio

Pedido de Jorge (2026-12-30): revisar Bloodshot (`C:\bs`, MIT) a fondo y pasar a nuestro motor todo lo que ellos tienen y nosotros no, con código propio,
sin que se escape nada; después un video de prueba (el dominó) hecho con nuestro motor.

Inventarios completos, 590 filas: `docs/bloodshot/inv-imagen.md` (254), `inv-movimiento.md` (116), `inv-flujo.md` (220).
Cada módulo anota al final de este archivo qué filas cubre; lo que quede fuera se dice con su motivo.

| Módulo (`scene-kit/kit`) | Qué da | Estado |
|---|---|---|
| `trace.js` | luz real sobre cualquier modelo de three.js: vidrio, metal, lacas, lámparas con tamaño, aire con haces, limpieza de grano | hecho |
| `physics.js` | cuerpos rígidos: cajas, bolas, bisagras, golpes con hora y fuerza | hecho |
| `sim.js` | roturas, telas, chispas, humo, fuego, agua, cámara lenta de lo grabado | en curso |
| `lens.js`, `looks.js` | cámara de fotografía, movimientos, looks de película, efectos de capa | en curso |
| `type.js`, `draw.js`, `check.js` | letras, SVG, gráficos y revisión cuadro a cuadro | en curso |
| `sound.js` + app | sonido creado a partir de los golpes | en curso |

Pruebas: `E:\FlipStudio\pruebas\estilos-3d\render-42.mjs <escena>` con las escenas en `E:\FlipStudio\pruebas\bloodshot\escenas`.
