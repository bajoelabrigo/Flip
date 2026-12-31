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
| Borrador del candado sin luz real, 26 s | visto por Jorge (2026-12-31: «pasa a luz real») |
| `trace.js`: corte que se mueve (`scene.userData.cut`, en esquina con `also`, `'own'` gira con la pieza) con cara aserrada | hecho; sin corte, imagen idéntica a la de antes (0 de 2 073 600 valores) |
| `trace.js`: sube a la tarjeta solo las formas que cambian; `shape.js`: cuerpo de 13 s a 4 s, misma malla | hecho |
| `inside.js` (banco de luces, cámara de dron, corte que se desliza, metales) y guía `inside.md` con un botón de 20 líneas | hecho; el botón salió de la guía sin tocar nada más |
| Candado con luz real | prueba de 5 s; 1080x1920 a 40 exposiciones midió unos 13 s por cuadro; bastan 24 |
| Voz, sonidos de metal, subtítulos por palabra, video final | falta |

`clashes` encontró la leva con los huecos al revés (1,7 mm dentro de las bolas).

Segunda revisión de Bloodshot (2026-12-31): añadidos líquido en vidrio, pieza abierta, choques con modelos de archivo, biela, cuatro barras y rosca (`docs/bloodshot/cubre-motor.md`). Falta en la app: seguir un render detenido donde quedó.

Correcciones al mirar la prueba del candado a tamaño completo (2026-12-31): cantos con dientes y cilindros con facetas (`shape.js`), grietas en piezas delgadas y metal áspero apagado (`trace.js`), bordes del cromo que se perdían (`inside.js`), agujeros de la cinta que saltaban en el ejemplo `motion` (el aviso `lone_frame` tenía razón) y aviso falso `text_hidden` (`check.js`). Un video detenido sigue donde quedó: probado suelto con Edge (`pruebas\escena-suelta`); falta verlo en la app compilada.

## Mejoras del MCP del 19 de diciembre (Jorge, 2026-12-31: entran en la 0.43, junto con la voz a partir de una descripción; sin empezar)

Quedaron sin guardar en `codigo\Flip` (rama `flip/stock-llt4`); copia en `E:\FlipStudio\pruebas\mcp-19dic.patch`. Informe del hilo de los tutoriales de Holy App; sin compilar ni probar. No entra directo en 6 de 9 archivos: pasarlo a mano.

| Qué | Nota |
|---|---|
| `move_clip` con overlap apagado: mover solo un clip | `moveClipMakingRoom`; pasar `movedId` a `snapTime` como `excludeClipId` |
| `set_ui_preferences`: `language` | rechazar los que no estén en `uiLanguages()` |
| `add_text`: align, color, fontFamily, fontSize sueltos | atajo; `style` ya lo hace |
| Usar el clip seleccionado si no se nombra ninguno | choca con «never fall back to the selection» y alcanza a `delete_clip`: por decidir con Jorge. Alternativa: que `bad_args` diga cuál está seleccionado |
