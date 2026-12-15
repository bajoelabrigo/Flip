# Plan 0.33.1 — La voz de la app, también por MCP

Rama `flip/v0.33.1` (worktree `codigo\Flip-033`), salida de `main` tras la 0.33.0 (PR #73).

## Qué trae
- Ops nuevas (`src/mcp/McpLocalVoice.cpp`): `local_voice_status`, `list_local_voices`, `local_tts_generate`,
  `local_tts_place`, `local_tts_discard`. Usan `TtsController` (Chatterbox Multilingual, local y gratis), las mismas
  voces de Audio › Voz, incluidas las clonadas. `tts_generate` (nube, de pago) sigue igual.
- `get_job` de una toma de voz devuelve `result: {seconds, path, sentences}` (antes `{}`).
- Plugin 0.2.0: la skill `reel-flip` hace la voz en off con `local_tts_generate`.
- Prueba `McpTest::localVoiceWithoutTheModel`; topes del catálogo 10600 / 22100.

## Estado
- CI verde (49401871249 y 49426120437).
- Probado en la sesión de reels de la semana 1 (4 reels con la voz «Lucía», subtítulos con el texto exacto) y en
  ventana con la portable 850fc (`E:\FlipStudio\pruebas\run-0331`): toma de 1,97 s colocada en Audio 1 con su
  subtítulo; `get_job` informa duración y ruta. Registro y autoguardado restaurados idénticos.
- Pendiente: el «sí» de Jorge para publicar (merge, tag v0.33.1, MSIX).

## Notas
- La primera toma tarda ~160 s en CPU (carga el modelo); las siguientes, 20–40 s. Con varias frases quedan archivos `tts-line-*` en `generated-audio` (pendiente). `get_job` queda en `progress:0.97` con el estado
  «Putting the take together…» aunque ya terminó: lo que vale es `active:false` y `ok:true`.
