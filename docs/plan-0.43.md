# Plan 0.43 (sin empezar)

## Crear una voz con una descripción (pedido de Jorge, 2026-12-31)
La persona escribe cómo quiere la voz («hombre mayor, tono cálido, habla despacio») y Flip inventa una nueva, sin grabar a nadie.

- Modelo: Qwen3-TTS 1.7B VoiceDesign (Apache 2.0), ya descargado en ComfyUI (`models/qwen-tts`). Prueba en ONNX: `E:\FlipStudio\pruebas\voz-qwen\onnx-vd` y `vd-onnx.wav`.
- Idea: VoiceDesign dice una frase de muestra, se guarda como una voz más de la biblioteca y desde ahí la usa el motor Natural (`voz.natural`). Así suena igual en todas las frases.
- Panel de voz: botón «Crear una voz», descripción, ejemplos listos para tocar, idioma, tres propuestas para escuchar, nombre y guardar.
- También por MCP, junto a `local_tts_generate`.

Por decidir o medir: si va dentro de `voz.natural` o como extra aparte (peso de la descarga), tiempo por propuesta, memoria con 8 GB, y si obedece descripciones en español o hay que pasarlas al inglés.
