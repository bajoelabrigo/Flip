# Plan 0.43

## Crear una voz con una descripción (pedido de Jorge, 2026-12-31)
La persona escribe cómo quiere la voz («hombre mayor, tono cálido, habla despacio») y Flip inventa una nueva, sin grabar a nadie.

- Modelo: Qwen3-TTS 1.7B VoiceDesign (Apache 2.0), ya descargado en ComfyUI (`models/qwen-tts`). Prueba en ONNX: `E:\FlipStudio\pruebas\voz-qwen\onnx-vd` y `vd-onnx.wav`.
- Idea: VoiceDesign dice una frase de muestra, se guarda como una voz más de la biblioteca y desde ahí la usa el motor Natural (`voz.natural`). Así suena igual en todas las frases.
- Panel de voz: botón «Crear una voz», descripción, ejemplos listos para tocar, idioma, tres propuestas para escuchar, nombre y guardar.
- También por MCP, junto a `local_tts_generate`.

Decidido y medido (2026-12-31):
- Extra aparte `voz.descripcion` (tipo `qwen-design-model`): solo el decodificador es igual al de `voz.natural`; sirve también con la voz expresiva.
- Cerca de un minuto por propuesta y 2,4 GB de memoria; antes suelta el otro motor.
- En español solo, a veces falla la edad o el sexo (niña 238–343 Hz; con la guía delante en inglés, 421–444; hombre mayor 72–76 Hz). Por eso `VoiceLibrary::designPrompt` pone delante «Native Latin American Spanish. Male, elderly. Perfect audio quality.» con lo que se elige en los botones.
- Panel `VoiceDesignDialog.qml` con el orden del diseñador de ElevenLabs (pedido de Jorge): descripción, quién habla, texto de prueba, tres voces, nombre.
- MCP: `design_local_voice`, `keep_local_voice`, `designs_voices` en el estado.
- Falta: verlo en la app compilada, publicar el extra (después de la 0.43, `minAppVersion` 0.43.0).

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

### Mejor calidad (pedido de Jorge, 2026-12-31: «que suenen nativas»)
- Elegido por Jorge de oído entre cuatro formas de describir: mujer en inglés con país y ciudad, niña en español «real, sin sonar a dibujo animado», y el anciano como estaba. Sin país sonaban a extranjero que aprendió español.
- La voz guardada sigue hablando con el modelo que la inventó, desde sus propios sonidos, su texto y su descripción (`QwenVoice::madeUp`, `voice-described.bin`). Copiarla con el modelo `voz.natural` bajaba a la niña de 421 a 308–338 Hz, también con la grabación y su texto.
- Leer cada frase solo desde la descripción cambia de persona en cada frase (333, 273, 224 Hz): descartado.
- Si una frase sale 15 % más aguda o más grave que la voz, se repite una vez y queda la más cercana (`speechPitch`).
- El «parecido» por huella no distingue personas (0,97 entre la mujer y la niña): no usarlo para decidir.
- **Filtro de acento:** cada voz inventada se escucha con Whisper; si está seguro de su idioma en menos del 97,5 %, o no se entiende la frase, queda para el final y se inventa otra (hasta seis). De 18 voces juzgadas por Jorge, las 10 buenas dieron 94–99,5 % y las 8 malas 2–96 % (`idioma.py`). La mitad de las tomas suena extranjera aunque la descripción sea la misma. Confirmado por Jorge con ocho voces nuevas: las seis que pasan suenan nativas; de las dos rechazadas, una mala y una buena.
  Con Whisper mediano (el que usa la app si está instalado) el mismo límite deja pasar 2 de 9 malas; con el pequeño, ninguna (`idioma_onnx.py`).
- **Suspiros al inicio** (Jorge): el jadeo suelto antes de la primera palabra se corta (hasta tres sonidos), solo si la frase se sigue oyendo entera, y también se borra de los sonidos que la voz guarda, para que no lo repita al leer. Necesita el modelo de transcripción.
- La respiración suave antes de cada frase leída (30 dB bajo la voz, medio segundo) también se quita (`findSpeechStart`), sin tocar una consonante suave pegada a la palabra. Prueba suelta: `pruebas\prueba-043\cc\ini.cpp`.
- Voces de la app aprobadas por Jorge (2026-12-31). Oyó «vizio» por «video»: el transcriptor no lo nota, pero el silbido sí se mide. En español, si se oyen más silbidos que eses, zetas, ch, ce y ci escritas, la frase se dice otra vez (`countHisses`, `writtenHisses`): de 43 grabaciones marca esa y una ya descartada.
- «video» salía «vidio» en las voces descritas en español: el modelo lo lee escrito «vidéeo» (`spelledForVoice`; solo lo ve la voz). Jorge aprobó de oído las cuatro tomas (2026-12-31); con «video» normal, ninguna de tres. Medida: `pruebas\prueba-043\rank.py`.
- Panel: idioma y acento (países) con quién habla; frase de prueba cotidiana. MCP: `country`; `keep_local_voice` responde enseguida.
- Pruebas en `E:\FlipStudio\pruebas\voz-qwen` (`acento.py`, `sigue.py`, `zh.py`, `app43.py`). Alternativa sin probar: VoxCPM2 (Apache 2.0, 48 kHz, unos 8 GB de tarjeta).

## Mejoras del MCP del 19 de diciembre (Jorge, 2026-12-31: entran en la 0.43, junto con la voz a partir de una descripción; escritas a mano ese día, con pruebas en `tst_mcp`)

Quedaron sin guardar en `codigo\Flip` (rama `flip/stock-llt4`); copia en `E:\FlipStudio\pruebas\mcp-19dic.patch`. Informe del hilo de los tutoriales de Holy App; sin compilar ni probar. No entra directo en 6 de 9 archivos: pasarlo a mano.

| Qué | Nota |
|---|---|
| `move_clip` con overlap apagado: mover solo un clip | `moveClipMakingRoom`; pasar `movedId` a `snapTime` como `excludeClipId` |
| `set_ui_preferences`: `language` | rechazar los que no estén en `uiLanguages()` |
| `add_text`: align, color, fontFamily, fontSize sueltos | atajo; `style` ya lo hace |
| Orden sin clip | decidido por Jorge (2026-12-31): no actúa; el error dice cuál está seleccionado (`selected`) |

### Vista en ventana (2026-12-31, 0.43.0 compilada)
- Voces en inglés (mujer) y español (hombre mayor de Perú, locutor), barra que avanza, panel en el idioma de la voz guardada, ventana de 1100 × 640 con la lista que se desplaza, voz propia y diálogo de dos voces por MCP (`voices`), «video» bien dicho.
- `move_clip`, `add_text`, `set_ui_preferences` y orden sin clip; un render de luz real detenido al 4,7 % siguió en el 4,7 %.
- Extra `voz.descripcion` 1.0.0: 1,42 GB de descarga, 1,79 GB instalado.
