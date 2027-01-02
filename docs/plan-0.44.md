# Plan 0.44: la voz con VoxCPM2

Jorge (2027-01-01), tras escuchar las muestras: «los de vox suenan mucho mejor que los que tenemos».
Y después: «hay que quitar el que tenemos y incluir el de vox». Qwen3-TTS (`voz.natural` y `voz.descripcion`) sale de la app;
Chatterbox, el de siempre, se queda para quien no baje el extra.
Rama `flip/v0.44`, worktree `codigo\Flip-044`. Pruebas en `E:\FlipStudio\pruebas\voz-vox`.

## Lo medido (RTX 5060 de 8 GB, Ryzen 9 3900X, llama.cpp b13895 Vulkan, modelo Q8)

| Qué | Resultado |
|---|---|
| 7 s de voz, con la carga | 9–14 s en la tarjeta (45 s la primera vez); 31 s en el procesador |
| Voces inventadas en español | 8 de 9 pasan el filtro de acento del 97,5 % |
| Cifras («1628») | mal; en palabras, bien 3 de 3 (ya lo hace `SpeechText`) |
| Memoria de la tarjeta | casi llena (7,6 de 8 GB en total, con unos 0,6 de otros programas) |
| Peso | 3,6 GB (`VoxCPM2-Q8_0.gguf` 1,57 + `mmproj-VoxCPM2-BF16.gguf` 2,0) |

## Ajustes (documentación oficial, leída el 2027-01-01)

- Descripción entre paréntesis delante del texto, en inglés o chino. `designPrompt` hoy mezcla idiomas: rehacerlo.
- Clonar: muestra limpia de 5 a 30 s, sin transcripción (`--tts-speaker-file`). Con la misma muestra, la misma voz.
- `cfg` 2.0 (1.5–1.6 si zumba), 10 pasos. Textos largos en tramos. Frases de menos de un segundo salen flojas.
- llama.cpp no repite la toma mala: lo hace Flip (ya escucha cada frase desde la 0.42). Salida de 48 kHz, no 24.

## Cómo entra

1. `VoxTts` (`src/engine`), con la misma forma que `QwenTts`. Lanza `llama-server` como proceso propio y habla con `/tts`
   en 127.0.0.1, puerto libre y clave por sesión; se cierra con la app y suelta la tarjeta tras un rato sin uso.
2. El programa (Vulkan y procesador) va dentro de la app; el extra lleva solo los pesos. Revisar tamaño del instalador,
   licencia MIT en «Acerca de» y las reglas de la Store sobre programas descargados.
3. Extra nuevo `voz.vox` (3,6 GB). Subir los paquetes antes que el índice.
4. Una voz inventada se guarda como su primera grabación y sigue hablando como clonada: comprobar que no cambia de persona.
5. Las voces que la gente ya tiene (Alex, las suyas clonadas) usan su grabación original: nada que rehacer.
6. Se quitan `QwenTts` y sus dos extras de la lista de la app. Los paquetes siguen en `packages`: las versiones 0.42 y 0.43
   ya instaladas los usan. Una voz inventada en la 0.43 pasa a clonarse de su grabación guardada.
7. Sin el extra `voz.vox`, habla Chatterbox.

## Por comprobar antes de publicar

- [x] Velocidad: diez frases (27 s de audio) en 126 s con la RTX 5060, comprobación incluida; sin tarjeta también habla. Equipos con 4–6 GB: sin probar (no hay uno aquí)
- [x] Con 6 GB de la tarjeta ocupados a propósito: habla bien, más lento
- [ ] macOS (Metal): sin probar, no hay Mac aquí
- [x] Inglés, portugués, francés, italiano y alemán, bien dichos
- [x] Érick, diez frases seguidas: todas bien y la misma voz
- [x] MCP: `local_voice_status`, `local_tts_generate` (diálogo de dos voces con subtítulos), cancelar. `design_local_voice` y `keep_local_voice` solo se probaron desde la ventana
- [x] En ventana: extra (descarga en dos partes, retomar, instalar), Voz, crear una voz con una descripción; al cerrar la app de golpe el motor se apaga

## Estado

- 2027-01-01: modelo y llama.cpp descargados y probados; plan escrito.
- 2027-01-01 (noche): `VoxTts` escrito y Qwen quitado (controlador, biblioteca, MCP, QML, catálogos). El motor en C++ habló con el modelo real en el procesador (clonar, inventar, cancelar, cerrar).
- El programa va en la app (`tools/voice-engine.ps1`, llama.cpp b13895 fijado por huella, 58 MB, carpeta `voice-engine`).
- `voz.vox` es UN extra (Jorge), aunque pese más de los 2 GB que admite GitHub por archivo: la fila del índice lleva `parts: [{url, size}]` y `AddonManager` baja los pedazos seguidos (`flip-addons/build.py`, `cut`). Los `.1` y `.2` se suben antes que el índice.
- Guía de uso de Vox: `E:\FlipStudio\pruebas\voz-vox\GUIA-VOX.md`. Por probar en español: interpretación entre paréntesis con una voz clonada y `[sigh]`/`[laughing]`; si funcionan, un campo «Cómo lo dice» en Voz y `style` en el MCP.
- Compilación de Windows lanzada (run 53241061081). Falta: pruebas de CI, ventana, y lo de la lista de arriba.

## Permiso para publicar (Jorge, 2027-01-02)

Textual: «después que termines y hagas pruebas, correcciones y demás publicas la 0.44 y de una vez la subes al partner, chrome está abierto… comunica de los cambios al otro hilo cuando ya tengas todo claro». Cubre la 0.44: extras (paquetes y luego el índice de la web), PR, tag, release, MSIX y envío en Partner Center. No cubre redes sociales ni otras versiones.

Orden: 1) probar en ventana la compilación definitiva con el extra instalado y la tarjeta gráfica; 2) subir `voz.vox-1.0.0.driftpkg`, `.1` y `.2` al release `packages` (el entero pasa de 2 GB: GitHub no lo acepta, van solo los pedazos); 3) índice en la web desde `web/v0.43`; 4) PR a main y tag v0.44.0; 5) msstore.yml y Partner Center; 6) el TXT `version` solo tras la aprobación.

- 2027-01-02: arreglado lo que salió al probar: Whisper inventaba una frase sobre el silencio final (repeticiones de más y frases fantasma en los subtítulos); «27» contra «vingt-sept» en los idiomas sin números propios; «Downloading» sin traducir. Compilación definitiva: run 53257600944.

- 2027-01-02: **PUBLICADA** (PR #87, tag v0.44.0). Extra en `packages`, página en vivo, MSIX enviado a certificación (envío 45). Falta: TXT `version` = 0.44.0 tras la aprobación (Jorge).
