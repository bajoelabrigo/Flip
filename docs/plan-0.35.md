# Plan 0.35 — MCP para prédicas largas y publicidad, también con un modelo local

Estado: **propuesta** (2026-12-16), esperando el visto bueno de Jorge. Sin rama ni código todavía; saldría de `main` tras la 0.34.0.

Jorge: «de aquí en adelante vamos a hacer videos de todo tipo para publicidad de la app y edición de mis prédicas, quería contar
también con Hermes porque contigo tengo plan limitado, pero primero mejoremos el MCP».

Sale de los scripts con los que se hizo «LA APOSTASIA» (`E:\FlipStudio\pruebas\apostasia`, `n1.py` → `n6.py`, `subs.py`) y de los
errores que respondió el MCP. Idea: lo que hubo que programar fuera de la app pasa a ser una sola llamada.

## Tanda 1 — Prédicas (lo que más trabajo ahorra)

| # | Qué pasó | Mejora |
|---|---|---|
| 1 | Cada título y foto se colocó calculando a mano dónde quedó cada frase tras los cortes (`tl()` en `lib.py`) | `find_words({text})` devuelve el momento en la línea de tiempo; `at_words:"…"` en `place_clip`, `insert_template`, `add_text` |
| 2 | No hay forma de corregir la transcripción: `subs.py` rehízo palabras, puntuación y 694 subtítulos fuera de la app | `fix_transcript({replace:[{from,to}]})`, conservando tiempos, e insertar una frase que Whisper saltó; `get_transcript` avisa los tramos `unheard` |
| 3 | Reglas de corte de línea hechas a mano (42 letras, no acabar en «de/la/que», sin palabras sueltas) | Comprobar qué hace ya `generate_subtitles` y llevar esas reglas a él (`max_chars`, `min_duration`), con estilo y posición en la misma llamada |
| 4 | Una plantilla pide: mover el cursor, insertar, leer sus textos, cambiarlos uno a uno y llenar fotos. El orden de los textos no es el visible (tabla `ORD`) | `insert_template({id, at, duration, hold, texts, photos})`; `template_info` con los textos en orden de lectura |
| 5 | Cada toma de apoyo fueron 5–12 llamadas (colocar, duración, silenciar, fundidos, movimiento lento) | `place_clip` acepta `duration`, `volume`, `fade_in`, `fade_out`, `motion:"zoom_in/zoom_out"` |
| 6 | El limitador y el zoom alterno se pusieron tramo por tramo en 253 tramos | Las operaciones de efecto, volumen y encuadre aceptan `clips:[…]` o `track`; `add_effect` y `add_audio_effect` aceptan `params` |
| 7 | La música se repitió, recortó y bajó bajo la voz con un bucle | `add_music_bed({asset, volume, duck, fade})` |

## Tanda 2 — Que no falle en silencio

| # | Qué pasó | Mejora |
|---|---|---|
| 8 | Una exportación heredó 640×360 de la anterior | Lo que no se indica sale del proyecto, no de la última exportación; la respuesta dice tamaño, fps y calidad |
| 9 | `cut_silences` responde `started` sin número de trabajo; subtítulos, exportación y descargas se consultan cada uno a su manera | Todo lo que tarda devuelve `job_id` y se sigue con `get_job` (con `wait`) |
| 10 | «No neighbour clip for a transition» por un hueco de 0,07 s | El error dice el hueco y `close_gap` lo cierra |
| 11 | Argumentos casi iguales fallan: `seek` con `seconds`, `get_keyframes`, parámetros de efecto inexistentes | Aceptar los nombres obvios y responder con los parámetros válidos |
| 12 | La revisión final (cuadros, negros, volumen, textos tapados) se hizo con scripts | `review_timeline()`: huecos, cuadros negros, textos fuera del cuadro o encimados, subtítulos muy rápidos o largos, volumen |
| 13 | Los créditos de Pexels y Pixabay se llevaron a mano | `list_credits()`, con autor y enlace de lo usado |
| 14 | Quedan archivos `tts-line-*` en `generated-audio` | Borrarlos al terminar la voz |
| 15 | El aviso de «trabajo sin guardar» se queda al abrir un proyecto por MCP | Cerrarlo |

## Tanda 3 — Hermes y publicidad

- Recetas en el plugin: `/predica` (etapas con revisión: transcribir → cortar → corregir → subtítulos → títulos → tomas → música →
  revisar → exportar) y `/anuncio` (gancho, demostración, cierre; 9:16, 1:1 y 16:9).
- Perfil corto del MCP (`--mcp-profile basic`, unas 25 operaciones) para que un modelo local no se pierda entre cientos.
- Conectar Hermes y medirlo: un trozo de 3–5 minutos de una copia de «La Apostasía» y un anuncio de 20 s. Se anota qué etapas
  hace bien solo y cuáles siguen con Claude.

## Cómo se comprueba

- Pruebas en `tests/tst_mcp.cpp` por cada operación, y el presupuesto de tamaño del catálogo.
- Rehacer un trozo de la prédica solo con MCP, sin scripts de cálculo: es la prueba de que sirve.
- `precheck`, una sola compilación por tanda y comprobación en ventana antes de publicar.

## Estado

- 2026-12-16: Jorge aprobó las tandas 1 y 2. Escritas en la rama `flip/v0.35-mcp`, con sus pruebas.
- Prueba real: en vez de rehacer un trozo de la prédica, un video nuevo sobre la marca de la bestia con el tráiler de
  «Judas» (pedido de Jorge, 2026-12-16), en `E:\FlipStudio\pruebas\judas`.
- Lo que salió al editarlo en ventana y se corrigió (segunda compilación): por la ventana toda llamada de más de 15 s se
  cortaba; la voz pedida más allá del final caía en el final; el cronómetro de un trabajo terminado seguía; una toma
  empujaba a las siguientes sin decirlo (`pushed`); no había cómo ver las plantillas instaladas (`list_templates`) ni
  ponerlas sin sus fotos (`photos:"none"`); «Judas.» quedaba al inicio del subtítulo siguiente y salían puntos dobles.
- La tanda 3 (Hermes) viene después de esa prueba.

### Tras el video de la marca (2026-12-17, en ventana con la compilación e0904b1)

- Hecho: un segundo `add_subtitle_clip` en un momento ya cubierto va a una pista libre (antes caía detrás y todos los textos salían tarde); los clips nuevos dicen `start` y `dur`; `search` pone primero la palabra del nombre (`trim` → `set_trim`, `move clip` → `move_clip`) y pesa poco las palabras comunes (`clip`, `set`); un trabajo terminado dice `progress:1, status:"Done"`.
- Hecho después (Jorge: «primero el MCP al 100»): `normalize_volume` llega al nivel con un limitador cuando el volumen 2 no alcanza (la medición sí veía los efectos: la voz local salía a -27 LUFS); las voces locales salen niveladas a -16 LUFS; `shift_after` corre todo lo que viene después; `move_to_track` acepta `track` y ya no manda a la pista 0 sin avisar; `inspect` con `from/to` y `assets:false`.
- Idea del MCP de DaVinci Resolve (samuelgursky): ellos agrupan 390 funciones en 37 herramientas con `action`; nosotros ya cargamos por partes (`catalog` breve ~11 KB, `search`, `toolbox`). Lo que más gastaba era `inspect` con clips (18 KB en un video de 2 min): ya se puede pedir solo un tramo.
