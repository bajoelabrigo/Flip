---
name: escena-motion
description: Motion graphics al ritmo de la música — títulos que se mueven, formas que se transforman, cifras que cuentan, tarjetas y logos. Úsala cuando pidan motion graphics, animar un texto, un dato, un logo, una intro o una presentación, o algo «estilo After Effects».
---

# escena-motion — `scene_guide({style:"motion"})`

Este estilo sigue sus propios pasos en lugar de los comunes.
Formato: el que pidan (vertical 1080×1920 u horizontal 1920×1080), 10–40 s. Necesita Flip Studio 0.41 o posterior y Microsoft Edge o Chrome instalado.
1. **Idea** en el idioma del usuario y muéstrala antes de dibujar: una frase con sujeto («un clip cae, lo cortan y termina siendo un video»). El mismo objeto sigue en pantalla de principio a fin y se transforma.
   - Pide o propone la marca: una letra, tres tamaños, 4 a 6 colores planos, cómo entra y sale lo suyo y qué no se usa nunca.
   - Cifras solo reales, con su fuente, o cuentas que cualquiera puede repetir.
   - Cada encargo, otra idea: no repitas la del ejemplo con otras palabras.
2. **Proyecto**: `set_project_setup` con el formato. **Música primero** (`music_generate` si `music_status` dice `ready`, o una de Stock sin la marca «⚠ YouTube»): su tempo va en `data.bpm` y el segundo del primer golpe en `data.offset`. Si hay voz, `transcribe` y `get_transcript({view:"words"})`: cada cosa aparece con su palabra.
3. **Hoja de golpes**, una fila por momento: golpe, qué se ve, qué lo causa, cómo pasa a lo siguiente, qué suena. Si no hay causa, cambia la idea.
   - Recursos para lo que se usa o se explica: cursor que causa todo, selección que se estira, texto que cambia dentro de un botón, cifras que ruedan, una línea escrita a mano, un diagrama que se dibuja mientras la cámara lo recorre. Dos o tres por pieza, no todos.
   - Una app o una página se enseña con su captura real, animada: `flip/screen.js` levanta un botón, escribe en un campo, oscurece lo demás y rodea lo importante. Nunca un botón que la app no tenga.
   - Nunca el mismo cambio dos veces seguidas ni la misma entrada en tres títulos.
4. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"motion"})` (receta y ejemplo completo). Guarda el código en un `.js` del usuario para pasarlo con `code_path`.
5. **Mira antes de dibujar todo**: `preview_scene` con un instante por momento y otros dos pegados a cada cambio. Corrige todo junto: contraste del título con su fondo, márgenes del 8 %, dos cosas que se tapan, dos títulos que entran igual, un cambio sin causa. Después `check_scene`.
6. `render_scene({code_path, data, at:0})` y `get_job({id, wait:600})`: el video queda en la línea de tiempo.
7. **Sonido**: `add_scene_sounds({clip})` pone uno por acción. Baja la música justo antes del golpe más grande. `check_safe_zones` si es vertical y `review_timeline`.
8. **Revisa antes de entregar**: ¿se entiende sin sonido? ¿cada cambio tiene causa? ¿lo que entra sigue la dirección de lo que sale? ¿los títulos se quedan quietos al llegar? ¿el final se sostiene un segundo? Corrige cada «no». Exporta solo cuando el usuario lo apruebe; nada se publica sin su confirmación.
El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
