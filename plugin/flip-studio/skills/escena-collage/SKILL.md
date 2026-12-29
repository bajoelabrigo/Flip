---
name: escena-collage
description: Convierte fotos quietas en una película de collage — recortes a distintas distancias, cámara que entra en la escena, papel, grano y palabras que suben con la voz. Úsala cuando pidan animar fotos, un video a partir de fotos, «estilo collage» o contar una historia con fotografías.
---

# escena-collage

Formato: vertical 1080×1920, 15–50 s. Necesita Flip Studio 0.38 o posterior y Microsoft Edge o Chrome instalado.

1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Pide las fotos al usuario, o acuerda con él cómo generarlas. Por escena: fondo, figura recortada y un objeto suelto.
   - Frases que se puedan ver: «sacó la libreta y dibujó», no «tuvo una idea». Texto en pantalla de 2 a 6 palabras.
   - Con personas reales sin permiso: de espaldas, sus manos o sus objetos; lo recreado se rotula como recreación.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Recortes**: figuras en PNG con transparencia (con `segment_clip` en Flip, o croma si vienen sobre verde). Pásalos en `assets` y míralos antes sobre un fondo oscuro.
   **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"collage"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
6. **Música y efectos**: `render_scene` devuelve `events`, los momentos en que pasa algo en la imagen (`t`, `what` y, si dura, `until`); pon cada sonido en el suyo, distinto cada vez y más bajo que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
8. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
