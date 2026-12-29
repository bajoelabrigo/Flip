---
name: escena-cine-oscuro
description: Cine oscuro — documental de misterio casi en negro: siluetas con borde de luz, haces, niebla, multitudes y alguien que se deshace en chispas. Úsala cuando pidan un documental oscuro, un misterio, un caso, una desaparición, un hallazgo o una historia bíblica con ambiente de cine.
---

# escena-cine-oscuro

Formato: vertical 1080×1920, 15–40 s. Necesita Flip Studio 0.40 o posterior y Microsoft Edge o Chrome instalado.

1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - **Que suene contado, no leído**: háblale a una persona («¿Sabías que…?», «Aquí viene lo curioso», «¿Y te acuerdas de…?»), frases enlazadas con «pero», «entonces», «o sea que», un detalle concreto por frase y una pregunta que se responde más adelante. Nada de frases sueltas de tráiler («No hay oro. Hay vasijas.»): eso es lo que suena a IA.
   - Si el usuario quiere la historia completa, un Short admite hasta 3 minutos: unas 430 palabras.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Material: personas y objetos recortados y uno o dos fondos por historia. Las fotos del usuario se recortan en Flip (`segment_clip`); si tiene ComfyUI, se generan sobre fondo verde liso. Pide permiso antes de descargar nada.
   - Un solo rostro en todo el video, grande, en el giro de la historia. Antes, espaldas, manos y siluetas.
   - Si la voz nombra a varias personas, la cámara llega a cada una en su palabra (`data`).
   - Una imagen generada es una recreación: escríbelo en pantalla si puede pasar por un documento real.
   - Si cuenta un pasaje, cita el texto y su referencia sin cambiarlo.
   - Antes de dibujar, una lista: lo que se dice → lo que se ve → lo que pasa en esa palabra. Se muestra la cosa nombrada, no un símbolo, y ningún plano es una foto quieta con zoom.
   - Fotos del usuario o de archivos libres (NASA, Biblioteca del Congreso, Wikimedia Commons, archive.org): lee la licencia de cada una, guarda el crédito y pide permiso antes de descargar.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis; para que no suene plana, una voz nativa del idioma, `exaggeration` .7–.8 y dos tomas de las frases importantes), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"noir"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
6. **Música y efectos**: `render_scene` devuelve `events`, los momentos en que pasa algo en la imagen (`t`, `what` y, si dura, `until`); pon cada sonido en el suyo, distinto cada vez y más bajo que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
8. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
