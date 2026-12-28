# Plan 0.39.1 — Fallos de animación

Rama `flip/v0.39.1`, worktree `codigo\Flip-0391`. Pedido de Jorge (2026-12-27): corregir el pico del arco de Posición y revisar más
funciones de animación antes de armar la versión. Nada se publica sin verlo en ventana y sin su «sí».

| # | Fallo | Medida antes → ahora | Dónde | Estado |
|---|---|---|---|---|
| 1 | Arco con salida y llegada a la misma altura (o misma X): pico | giro de 65–80° en la clave → 2–3° | `PositionPath.cpp`, `Keyframe.h` (`evaluateAlongPath`) | corregido, prueba |
| 2 | Velocidad despareja en todo recorrido curvo | 2 a 22 px por cuadro → pareja (<1 %) | `pathArc` + `pathRate`, `pathParameter` | corregido, prueba |
| 3 | Cortar en mitad de una curva suave cambiaba el movimiento | hasta 209 de 1000 → 0 | `splitSegmentAt` (de Casteljau) | corregido, prueba |
| 4 | Cortar una clave en pausa la volvía rampa | — | igual | corregido, prueba |
| 5 | Tras un corte, bucle, rebote, elástico, temblor, velocidad constante y expresiones empezaban de nuevo o se perdían | — | `rebaseForTail`, `TrackBehavior::elapsedUs` | corregido, prueba |
| 6 | Cambiar la velocidad no movía las claves | — | `retimeKeyframesOf` | corregido, prueba |
| 7 | «Velocidad personalizada» soltaba efectos y máscaras, y no movía ancla, paneo ni máscaras | — | `SpeedCurveController::apply` conserva el id | corregido, prueba |
| 8 | Temblor de Posición solo en diagonal (misma semilla en X e Y) | — | `PropertyBehaviorDialog.qml` | corregido, ver en ventana |

Las claves de un bucle, rebote o expresión anteriores al corte se guardan con tiempo negativo y no se muestran.

## Por decidir (Jorge)
- **Recortar arrastrando el borde izquierdo:** las claves se mueven con el borde; en CapCut se quedan con la imagen. «Eliminar a la izquierda»
  sí las deja en su sitio. Es un cambio de comportamiento, no se tocó.

## Pruebas locales del núcleo
`python E:\FlipStudio\pruebas\anim-0391\nucleo.py [prueba…]` compila `src/core` y corre `tst_core` en menos de un minuto, sin GitHub.

## Falta
Compilar en GitHub, comprobar en ventana, PR, tag, release, MSIX y notas de la Store.
