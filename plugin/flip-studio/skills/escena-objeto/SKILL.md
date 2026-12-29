---
name: escena-objeto
description: Primer plano realista de un objeto cotidiano que revela un dato escondido, con cortes por dentro. Úsala cuando pidan «por qué X tiene Y», un objeto en 3D realista o un producto en macro.
---

# escena-objeto

Formato: vertical 1080×1920, 10–25 s. Necesita Flip Studio 0.38 o posterior y Microsoft Edge o Chrome instalado.

1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Si explica algo: abre con lo que contradice lo que uno espera, sigue con la pregunta que deja, la causa paso a paso («pero», «entonces») y cierra con la consecuencia u otra pregunta.
   - Un objeto, una pregunta, una respuesta que se ve.
   - Texturas reales y un .hdr de estudio en `assets` mejoran mucho el resultado; pregunta al usuario si tiene.
   - Cámara lenta; lo que pasa es el corte o el detalle.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"object"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
6. **Música y efectos**: `render_scene` devuelve `events`, los momentos en que pasa algo en la imagen (`t`, `what` y, si dura, `until`); pon cada sonido en el suyo, distinto cada vez y más bajo que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
8. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
