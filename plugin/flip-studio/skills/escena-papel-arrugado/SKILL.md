---
name: escena-papel-arrugado
description: Papel arrugado — documental sobre papel rasgado y arrugado, con mapa en relieve, fotos en blanco y negro recortadas a tijera, resaltador que cruza la palabra clave y páginas que se hacen bola. Úsala cuando pidan un documental de un lugar, un mapa, un río, una frontera, una ruta, un invento o «por qué esto es así».
---

# escena-papel-arrugado

Formato: vertical 1080×1920, 15–40 s. Necesita Flip Studio 0.40 o posterior y Microsoft Edge o Chrome instalado.

1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - **Que suene contado, no leído**: háblale a una persona («¿Sabías que…?», «Aquí viene lo curioso», «¿Y te acuerdas de…?»), frases enlazadas con «pero», «entonces», «o sea que», un detalle concreto por frase y una pregunta que se responde más adelante. Nada de frases sueltas de tráiler («No hay oro. Hay vasijas.»): eso es lo que suena a IA.
   - Si el usuario quiere la historia completa, un Short admite hasta 3 minutos: unas 430 palabras.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Para 25–40 s, 60 a 90 palabras: algo que contradice lo que uno espera, la pregunta que deja, la causa paso a paso y otra pregunta al final.
   - Antes de dibujar, una lista: lo que se dice → lo que se ve → lo que pasa en esa palabra. Se muestra la cosa nombrada, no un símbolo.
   - Un titular por plano, de tres palabras, con una resaltada en el momento en que la voz la dice.
   - El mapa lleva coordenadas reales. Si una superficie crece o se encoge, las dos formas deben medir lo que dice la cifra.
   - Dos fuentes por cifra; «cerca de» o «casi» cuando es aproximada.
   - Fotos del usuario o de archivos libres (NASA, Biblioteca del Congreso, Wikimedia Commons, archive.org): lee la licencia de cada una, guarda el crédito y pide permiso antes de descargar.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis; para que no suene plana, una voz nativa del idioma, `exaggeration` .7–.8 y dos tomas de las frases importantes), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"crumple"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
6. **Música y efectos**: `render_scene` devuelve `events`, los momentos en que pasa algo en la imagen (`t`, `what` y, si dura, `until`); pon cada sonido en el suyo, distinto cada vez y más bajo que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
8. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
