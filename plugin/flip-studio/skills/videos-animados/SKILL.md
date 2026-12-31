---
name: videos-animados
description: Hace videos animados dibujados por código en Flip Studio, en 19 estilos - muñecos de cubos, película en una toma, motion graphics, personaje que habla, cuento, collage con fotos, papel, sombras, mapa, documental, pixel art y más. Úsala cuando pidan un video animado, un corto, una historia con personajes, animar fotos, un título, una cifra o un logo, explicar cómo funciona algo o un mini documental, aunque no nombren el estilo.
---

# videos-animados

Un solo método y 19 estilos. Necesita Flip Studio al día y Microsoft Edge o Chrome instalado.

## 1. Elige el estilo

Si el usuario ya lo dijo, ese. Si no, propón uno o dos en una frase cada uno, según lo que quiere contar, y sigue con el que elija.
Después lee **su ficha** en `references/` (o con `how_to({topic})`): trae el formato y lo propio de ese estilo, y manda sobre estos pasos.

| Quiere… | Ficha | `style` |
|---|---|---|
| Dos personajes que discuten, una anécdota con humor, muñecos de cubos, una foto que se vuelve cubos | `escena-bloques` | `cubes` |
| Una película pequeña y emotiva: un personaje, un lugar, una luz, una sola toma | `escena-pelicula` | `film` |
| Objetos de madera, vidrio y metal que se empujan y caen de verdad, con luz de foto: dominós, una canica, un letrero que se enciende | `escena-real` | `real` |
| Títulos, cifras, un producto o una app, un logo, algo al ritmo de la música | `escena-motion` | `motion` |
| Un personaje que habla al público, con la boca siguiendo la voz | `escena-personaje` | `host` |
| Un cuento ilustrado en 2D | `escena-cuento` | `story` |
| Fotos quietas que se vuelven película | `escena-collage` | `collage` |
| Una anécdota con un monigote en un mundo 3D | `escena-tinta` | `ink` |
| Un cuento o pasaje en capas de papel | `escena-papel` | `paper` |
| Una historia contada solo con siluetas | `escena-sombras` | `shadow` |
| Un viaje o una ruta sobre el mapa | `escena-mapa` | `map` |
| Cómo funciona una máquina por dentro | `escena-corte` | `cutaway` |
| Cómo funciona algo, en pixel art y al ritmo | `escena-pixel` | `pixel` |
| Por qué un objeto tiene eso: macro realista | `escena-objeto` | `object` |
| Un hecho real recreado con maniquíes sin rostro | `escena-maniqui` | `mannequin` |
| Una investigación con mapa, chinchetas e hilo rojo | `escena-documental` | `board` |
| Documental grave, en penumbra, con un rostro | `escena-cine-oscuro` | `noir` |
| Documental de documentos, cifras y objetos sobre la mesa | `escena-expediente` | `dossier` |
| Documental de titulares en papel arrugado | `escena-papel-arrugado` | `crumple` |

## 2. Pasos comunes

Las operaciones de abajo (`scene_guide`, `preview_scene`, `check_scene`, `render_scene`, `set_project_setup`…) no son herramientas sueltas: van dentro de `apply`. También `get_job`. Sueltas solo se llaman `inspect`, `capture`, `frames`, `activity` y `search`.

0. **Marca**: `get_brand`. Si hay una guardada, la escena recibe sus colores, su letra y su logo: úsalos, y escribe con su tono. Si el usuario nombra otra, `set_brand({name})`; si te da sus colores o su logo, guárdalos ahí para la próxima.
1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Si explica algo: abre con lo que contradice lo que uno espera, sigue con la pregunta que deja, la causa paso a paso («pero», «entonces») y cierra con la consecuencia u otra pregunta.
   - **Que suene contado, no leído**: háblale a una persona («¿Sabías que…?», «Aquí viene lo curioso», «¿Y te acuerdas de…?»), frases enlazadas con «pero», «entonces», «o sea que», un detalle concreto por frase y una pregunta que se responde más adelante. Nada de frases sueltas de tráiler («No hay oro. Hay vasijas.»): eso es lo que suena a IA.
   - Si el usuario quiere la historia completa, un Short admite hasta 3 minutos: unas 430 palabras.
   - Cada video, otra historia: nunca la del ejemplo con otras palabras.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Escena**: `scene_guide()` (reglas) y `scene_guide({style})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar. Después `check_scene`: encuentra textos cortados, chicos, pálidos o que duran poco, y momentos en que nada se mueve. Corrige y repite hasta que no quede nada sin motivo.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
   - `transparent:true` para ponerla encima de un video (la escena no pinta su fondo).
   - `formats:["9:16","1:1","16:9"]` la dibuja en varios tamaños de una vez.
   - `voice:<clip>` si un personaje habla: su boca sigue esa voz. Transcríbela antes.
6. **Música y efectos**: `add_scene_sounds({clip})` pone un sonido en cada momento en que pasa algo en la imagen; `without_sound` dice cuáles quedaron sin ninguno: dáselos en `sounds`. Después la música, más baja que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
8. **Cambios**: para otro texto u otro color, `edit_scene({clip})` enseña sus datos y `edit_scene({clip, data})` la vuelve a dibujar en su sitio; no escribas la escena otra vez. El usuario también puede hacerlo en Propiedades › Escena.
9. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
