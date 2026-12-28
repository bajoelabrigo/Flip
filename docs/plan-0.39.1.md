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
| 9 | Recortar por la izquierda movía las claves con el borde | — | `slideKeyframesOf` (en `applyTrim` y `setClipTrim`) | como CapCut (Jorge, 2026-12-27), prueba |
| 10 | Categorías de Audio › Música en español con la app en otro idioma | — | `SoundEffectCatalog` lee `labels`; paquete `musica.libre` 1.2.0 | prueba; ver en ventana |

Las claves anteriores al inicio del clip (tras recortar, o un bucle, rebote o expresión cortados) se guardan con tiempo negativo y no se muestran.

## Pruebas locales del núcleo
`python E:\FlipStudio\pruebas\anim-0391\nucleo.py [prueba…]` compila `src/core` y corre `tst_core` en menos de un minuto, sin GitHub.

## Comprobado en ventana (2026-12-27, portable `run-0391a`)
Midiendo la bola en la vista previa cada 0,1 s, con el botón Dividir y Ctrl+Z:
- Arco con salida y llegada a la misma altura: sin pico, 58–61 px por paso; cortado y deshecho, 0,0 px de diferencia.
- Curva suave con clave en pausa y dos cortes, bucle + temblor, rebote y elástico cortados en el aire: 0,0 px. El temblor de Posición va en X y en Y.
- Video con giro, desenfoque y máscara con claves: a 2×, con Velocidad personalizada y al recortar y volver a estirar por la izquierda, la imagen es la misma en el mismo momento del video.

## Falta
**Jorge (2026-12-28): corregir las categorías de música, subir el paquete a Stock y publicar la 0.39.1.**
Las compilaciones 52198772558 y 52208957528 fallaron solo en `retimeKeepsEffectsPinnedAndTheirKeysInStep` (15 de 16 grupos bien): la prueba buscaba el video en la pista 0 y la app pasa la máscara a su propia pista. Corregida, **sin compilar todavía**: se comprueba al compilar la próxima tanda, que tiene que salir en verde. Después, con su «sí»: PR, tag, release, MSIX y notas de la Store.
Aparte: en Audio › Música las categorías salen en español con la app en inglés.
