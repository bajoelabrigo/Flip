# Plan 0.43 (sin empezar)

## Crear una voz con una descripción (pedido de Jorge, 2026-12-31)
La persona escribe cómo quiere la voz («hombre mayor, tono cálido, habla despacio») y Flip inventa una nueva, sin grabar a nadie.

- Modelo: Qwen3-TTS 1.7B VoiceDesign (Apache 2.0), ya descargado en ComfyUI (`models/qwen-tts`). Prueba en ONNX: `E:\FlipStudio\pruebas\voz-qwen\onnx-vd` y `vd-onnx.wav`.
- Idea: VoiceDesign dice una frase de muestra, se guarda como una voz más de la biblioteca y desde ahí la usa el motor Natural (`voz.natural`). Así suena igual en todas las frases.
- Panel de voz: botón «Crear una voz», descripción, ejemplos listos para tocar, idioma, tres propuestas para escuchar, nombre y guardar.
- También por MCP, junto a `local_tts_generate`.

Por decidir o medir: si va dentro de `voz.natural` o como extra aparte (peso de la descarga), tiempo por propuesta, memoria con 8 GB, y si obedece descripciones en español o hay que pasarlas al inglés.

## Estilo «Cómo funciona» (pedido de Jorge, 2026-12-31): objetos por dentro
Referencias, patente, mecanismo y guion en `E:\FlipStudio\pruebas\candado`; escena en `pruebas\bloodshot\escenas\candado*.js`.

| Pieza | Estado |
|---|---|
| `kit/mechanism.js`: `spring` (se acorta de verdad), `ride` (el pin recorre los dientes), `lean` (la bola se apoya en la leva), `clashes` (mide cuánto entra una pieza en otra) | hecho; en el candado, 0 choques en 263 momentos |
| Borrador del candado sin luz real, 26 s | hecho, lo mira Jorge |
| Corte que se desliza dentro de `trace.js` (hoy solo en el borrador, sin tapa en la mitad que se va) | falta |
| Luz real, voz, sonidos de metal, subtítulos por palabra, tiempo del video final medido | falta |

`clashes` encontró la leva con los huecos al revés (1,7 mm dentro de las bolas). Calcular los sólidos tarda 12 s con cinco hilos (52 s con uno): guardarlos o hacerlo en hilos antes de darlo en la app.
