# Plan 0.42: luz real, física y sonido propio

Pedido de Jorge (2026-12-30): revisar Bloodshot (`C:\bs`, MIT) a fondo y pasar a nuestro motor todo lo que ellos tienen y nosotros no, con código propio,
sin que se escape nada; después un video de prueba (el dominó) hecho con nuestro motor.

Inventarios completos, 590 filas: `docs/bloodshot/inv-imagen.md` (254), `inv-movimiento.md` (116), `inv-flujo.md` (220).
Cada módulo anota al final de este archivo qué filas cubre; lo que quede fuera se dice con su motivo.

| Módulo (`scene-kit/kit`) | Qué da | Estado |
|---|---|---|
| `trace.js` | luz real sobre cualquier modelo de three.js: vidrio, metal, lacas, lámparas con tamaño, aire con haces, limpieza de grano | hecho |
| `physics.js` | cuerpos rígidos: cajas, bolas, bisagras, golpes con hora y fuerza | hecho |
| `sim.js` | roturas, telas, chispas, humo, fuego, agua, cámara lenta de lo grabado | hecho |
| `lens.js`, `looks.js` | cámara de fotografía, movimientos, looks de película, efectos de capa | hecho |
| `type.js`, `draw.js`, `check.js` | letras, SVG, gráficos y revisión cuadro a cuadro | hecho |
| `sound.js` + app | sonido creado a partir de los golpes | hecho |

## Estado (2026-12-30)
- Lo que rueda ya no frena y vuelve a arrancar (`physics.js`, `12bf5`): el carrito del dominó aprieta el botón una sola vez. Los tres videos, rehechos en `E:\FlipStudio\pruebas\bloodshot\salida\v2`.
- Prueba en ventana hecha con la portable de `e4420` y el kit al día: galería con la tarjeta 19, `scene_guide`, `preview_scene`, `check_scene`, borrador, render de `real` con su sonido, `review_timeline` y `track` (sigue los fotogramas clave).
- Después de esa prueba (`9cb8f`): el buscador de la guía pone primero la palabra entera, la línea de la tarjeta es más corta y el letrero nombra al asistente que da la orden (decía «hermes-agent» porque Hermes se conectó último). Visto en ventana el 2026-12-30 con la portable de `91d67` (galería con 19 estilos, buscador, ocho saltos en el video con la tarjeta ocupada, sin verde); el letrero solo falla con programas que llaman por HTTP sin dar su nombre.
- Jorge eligió el final «Chispas» (2026-12-30): es el video de muestra (`salida\v2\Muestra-0.42-Un-empujon.mp4`) y el final por defecto de `examples/real.js`; los otros dos quedan guardados y se piden con `data.ending`.
- Sin comprobar: el sonido, de oído. Menor: `lone_frame` da un aviso falso en `motion` a 960×540.
- Las 590 filas tienen respuesta en `docs/bloodshot/cubre-*.md` (`python docs/bloodshot/falta.py` no encuentra ninguna sin contestar). Lo que se dejó fuera, con su motivo, dice OUT.
- En la app: `preview_scene` con `around`, `crop`, `draft`, `beside`, `slice`; `check_scene` con `inspect`; `render_scene` con `from`, `draft`, `track`; `scene_guide` con `search`; sonidos en `assets` (`song()`); `analyze_loudness` y `review_timeline` avisan de cortes, chasquidos y voz tapada.
- Fallos encontrados al mirar los cuadros y corregidos: objetos transparentes un cuadro cuando hay muchos juntos (la lista de cajas se llenaba), la luz del cielo un cuadro tarde, el mar con una malla que no fuera potencia de dos.
- Los 18 estilos de la 0.41 dibujan igual que antes (comparados en cuatro momentos cada uno); los 19 pasan `check_scene`.
- El video del dominó tiene tres finales (`ending`: `dark`, `letters`, `sparks`); el ejemplo `real` sale con `dark`.

Pruebas: `E:\FlipStudio\pruebas\estilos-3d\render-42.mjs <escena>` con las escenas en `E:\FlipStudio\pruebas\bloodshot\escenas`.

## Hallazgos del 2026-12-30 (tarde)
- **AAC con chasquidos:** el codificador de FFmpeg, en su modo por defecto (`twoloop`), metió un pico de 0,98 en un sonido que no pasa de 0,75. Flip exporta ahora con `fast` (`src/engine/AacCoder.h`). Falta comprobarlo en la app compilada.
- **`EditorState` puede cerrarse sola en GitHub** (0xc000041d, `DrvRealizeLayerPalette`, al destruir la superficie gráfica en una máquina sin tarjeta). Compilación 52840611890: cayó a la primera y pasó 16/16 a la segunda con el mismo código. Si vuelve, `gh run rerun <id> --failed` y anotarlo.
- **Mancha verde, resuelta:** NVDEC (CUDA) entrega cuadros a medio decodificar cuando la tarjeta está muy ocupada; ffmpeg puro falla igual (controlador 610.88). Medido a la vez y con el mismo archivo: 78 malos de 727 por NVDEC, 0 de 1883 por Direct3D 11. En Windows, Direct3D 11 va ahora primero (`decodeBackendOrderFor`); en Flip, 48 de 48 capturas bien donde antes fallaban 3. Prueba: `pruebas/mano/caza.py` y `par.py`.
- **Comprobado en la app compilada (1fdb6):** `check_scene` dentro de `apply` responde, y el AAC exportado ya no tiene el chasquido (pico .841 frente a .977).

## Voz (pedido de Jorge, 2026-12-31: tres mejoras en esta versión)
| Mejora | Dónde | Estado |
|---|---|---|
| Lee bien números, unidades, dinero, fechas, horas, citas bíblicas, siglas y abreviaturas (es, en, pt); palabras enseñadas por la persona («Cómo se dicen las palabras…») | `src/engine/SpeechText.*`, `tests/tst_speechtext.cpp` (90 casos), `PronunciationDialog.qml`, `local_tts_pronounce` | listo, visto en ventana |
| Comprueba cada frase: la oye con Whisper, la compara por el sonido y la repite hasta tres veces; la que queda dudosa se marca y sale en `doubtful` de `get_job` | `TtsController::speakSentence`, `compareSpeech` | listo, visto en ventana |
| Segundo motor, Qwen3-TTS 1.7B Base (Apache 2.0), como extra `voz.natural` (1,8 GB) | `src/engine/QwenTts.*`, `QwenTokenizer.*`; `flip-addons/qwen_export.py`, `qwen_export_audio.py`, `qwen_halve.py` y receta `voz.natural` | listo, visto en ventana; falta publicar el extra |

- **En ventana (2026-12-31, portable de `4a958`):** panel, forma de hablar, lista de palabras (añadir y borrar), números y avance de cada frase, bien. De ahí salieron dos arreglos: la natural empezaba con 0,35 s de silencio, y la expresiva a veces dice una sílaba suelta antes de la frase que Whisper no oye (`findAfterStraySound`: se quita si el resto se entiende igual). Vistos en la portable de `361b2` (compilación 52925572843, pruebas en verde): tres tomas sin silencio inicial ni sonidos sueltos, rehacer una sola frase, idioma del panel y el botón «Descargar la voz natural». Sin comprobar: de oído, con 8 GB de memoria y con el equipo libre.
- La voz se copia solo con la huella de quien habla. Seguir desde la grabación (con su texto) se perdía en 3 de 5 pruebas y no se parecía más (0,98 en los dos casos).
- La red exportada a 4 bits da casi lo mismo que la oficial (0,993); el decodificador a media precisión añade ruido 61 dB por debajo de la voz.
- Prueba en Python, igual que el C++: `E:\FlipStudio\pruebas\voz-qwen\habla.py`. El modelo de prueba de la app: `DRIFT_QWEN_TTS_MODEL_DIR`.
- El extra se sube a `packages` antes que el índice, y solo con el «sí» de Jorge.

## Tutoriales de la 0.42 (2026-12-31)
- Carro y mano, dominó gigante y rally, es y en, vertical y horizontal: `E:\FlipStudio\Tutoriales-Claude\{carro,domino,rally}`. Grabados con la portable de `361b2`: plan, borrador y reproducción por MCP sin errores.
- También vistos en esa ventana: las 19 tarjetas de «¿Qué quieres crear?», `scene_guide` con `search` y el letrero «Claude está trabajando».
- Una escena no acepta `.json` a propósito (`assetKindAllowed`): los datos van en `data` o dentro del `.js`.
- Falta el «sí» de Jorge: PR, tag, release y MSIX; el extra `voz.natural` (paquete antes que índice); la página (`web/v0.42`, tarjetas de los tres).
