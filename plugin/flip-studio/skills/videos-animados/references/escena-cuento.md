---
name: escena-cuento
description: Crea un cuento corto en 2D con aspecto de película animada — un personaje, una luz que cuenta la historia, planos pintados a varias distancias y un giro al final. Úsala cuando pidan un cuento, una historia animada en 2D, «estilo Zelva», una fábula o animar ilustraciones propias.
---

# escena-cuento — `scene_guide({style:"story"})`

Este estilo sigue sus propios pasos en lugar de los comunes.
Formato: vertical 1080×1920, 15–40 s. Necesita Flip Studio 0.38 o posterior y Microsoft Edge o Chrome instalado.
1. **Guion** en el idioma del usuario y muéstralo antes de dibujar. Cinco o seis frases: algo le pasa al personaje, actúa, alguien paga la consecuencia, lo entiende y lo arregla. La última frase, corta, cambia el sentido de lo anterior. Sin moraleja dicha en voz alta. Personajes y nombres propios, nunca los de una película o un canal.
2. **Elige con el usuario cómo se hacen los dibujos:**
   - **A. Dibujado por Flip** (gratis, sin nada más): la escena pinta el personaje, las casas, el cielo y la luz.
   - **B. Ilustraciones suyas o de un generador de imágenes**: una por plano, se pasan en `assets` y la escena les da cámara, aire y luz.
   - **C. ComfyUI en su equipo**: ilustración por plano y después video corto a partir de cada una (ver abajo).
3. **Proyecto**: `set_project_setup` con el formato. **Sonido primero**: voz con `local_tts_generate` (gratis), `transcribe` y `get_transcript({view:"words"})`; esos tiempos van en `data`. Compara la transcripción con el guion y repite la frase que no coincida.
4. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"story"})` (receta y ejemplo completo). Parte del ejemplo y guarda el código en un `.js` del usuario para pasarlo con `code_path`.
5. **Mira antes de dibujar todo**: `preview_scene` con un instante por plano. ¿Es el mismo personaje en todos? ¿Se ve quién lleva la luz? ¿Tapa el texto una cara? Corrige y vuelve a mirar.
6. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
7. **Música y efectos**: `render_scene` devuelve `events`, los momentos en que pasa algo en la imagen (`t`, `what` y, si dura, `until`); pon cada sonido en el suyo, distinto cada vez y más bajo que la voz (`add_music_bed`, sin canciones marcadas «⚠ YouTube»; o una canción nueva con `music_generate` si `music_status` dice `ready`), `check_safe_zones` si es vertical, `review_timeline` y `frames`.
8. **Revisa antes de entregar**, un fotograma por plano: ¿se ve lo que dice la voz en ese momento? ¿se entiende sin sonido? ¿hay algo cortado, flotando, diminuto o imposible? ¿lo que se compara está a la misma escala? Corrige cada «no» y vuelve a mirar.
9. Exporta solo cuando el usuario lo apruebe. Nada se publica sin su confirmación.
## Con ComfyUI (opcional)
Solo si el usuario ya lo tiene abierto y puedes ejecutar comandos. No instales nada ni descargues modelos sin su permiso.
- Pide que guarde su flujo con «Exportar (API)». `scripts/comfy.py` lo ejecuta cambiando textos, tamaño, semilla o foto:
  `python comfy.py flujo.json carpeta/plano1 --set 6.text=@plano1.txt --set 3.seed=7 --upload 10.image=plano1.png`
- Aprueba primero una ilustración del personaje y úsala como imagen de referencia en todas las demás (FLUX y otros modelos la aceptan): así sale igual en todos los planos. Si la referencia arrastra su lugar, recórtala al personaje.
- Mismo párrafo de personaje y mismo párrafo de estilo en todos los planos, palabra por palabra. Sin letras en la imagen.
- Enseña todas las ilustraciones juntas y espera el visto bueno antes de animarlas: el video es lo que más tarda, y copia los defectos de la foto.
- En el texto del video pide solo el movimiento, uno por plano, y el de la cámara. Mira manos, cara y el último segundo antes de aceptarlo.
- ComfyUI y Flip comparten la tarjeta gráfica: genera primero y monta después. Los videos entran con `import_media` y `add_clip`.
