---
name: escena-expediente
description: Expediente impreso — investigación con recortes de periódico en trama, papel cuadriculado, cinta de color, etiquetas negras y cifras enormes que cuentan. Úsala cuando pidan un documental de dinero, negocios, fugas, récords o «cómo lo hicieron», o un video con datos y números.
---

# escena-expediente

Formato: vertical 1080×1920, 15–40 s. Necesita Flip Studio 0.40 o posterior y Microsoft Edge o Chrome instalado.

1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: gancho en los 2 primeros segundos, una idea por plano.
   - Si es una historia real: empieza con alguien haciendo algo (menos de 15 palabras), como mucho tres cifras, el giro al final y una última frase que se pueda citar. Unas 115 palabras para 50 s. Da la fuente de cada dato.
   - Un solo color fuerte en todo el video, además del amarillo del subtítulo.
   - Como mucho tres cifras; cada una es un plano propio, termina de contar cuando la voz la dice y lleva «casi» o «unos» si es aproximada.
   - Cada objeto cae sobre la mesa en la palabra que lo nombra.
   - De una persona real, usa solo fotos que el usuario pueda usar y no afirmes un delito sin sentencia y fuente.
2. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion: si sobra o falta una palabra, repite esa frase. Un nombre mal dicho se escribe como suena («Lisárraga») solo para la voz.
3. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"dossier"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
4. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. Corrige lo cortado, lo que flota, lo que se atraviesa y lo tapado por el texto; vuelve a mirar.
5. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
6. **Música y efectos** (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
7. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.

El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
