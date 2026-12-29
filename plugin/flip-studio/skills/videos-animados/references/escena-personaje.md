---
name: escena-personaje
description: Una persona dibujada que habla al público con la boca sincronizada con la voz. Úsala cuando pidan un personaje que hable, un presentador animado, un avatar propio, explicar una función o contar algo «con un muñeco que lo diga».
---

# escena-personaje — `scene_guide({style:"host"})`

Este estilo sigue sus propios pasos en lugar de los comunes.
Formato: el que pidan (vertical 1080×1920 u horizontal 1920×1080), 10–40 s. Necesita Flip Studio 0.41 o posterior y Microsoft Edge o Chrome instalado.
1. **Guion** en el idioma del usuario y muéstralo antes de dibujar: una persona hablándole a otra, frases cortas, una sola idea. De 25 a 80 palabras. Lo que diga de una app o un producto tiene que ser verdad.
2. **Personaje**: enséñale los siete que trae Flip (Estrella, Nico, Vera, Bruno, Olga, Samuel y Lucía; la guía los describe) y que elija uno o varios, o usa una ilustración suya (paso 7).
3. **Proyecto**: `set_project_setup` con el formato. **Voz**: `list_local_voices` y `local_tts_generate` (gratis, sin internet) o la grabación del usuario. Si están instaladas, Nico, Vera, Bruno, Samuel y Lucía van bien con `pack-nicolas`, `pack-valeria`, `pack-bruno`, `pack-samuel` y `pack-lucia`, Olga con `pack-beatriz` y Estrella con `pack-luana`; `transcribe` y compara con el guion. Sin transcribir, la boca se abre con el volumen pero no hace cada letra.
4. **Escena**: `scene_guide()` (reglas) y `scene_guide({style:"host"})` (receta y ejemplo). Los textos y los momentos van en `data`; lo que aparece junto al personaje cae en su palabra. Guarda el código en un `.js` del usuario.
5. **Mira antes de dibujar todo**: `preview_scene({voice, …})` en varias palabras. ¿Se ve la boca entera? ¿Algún texto tapa la cara? ¿Se entiende sin sonido? Después `check_scene`.
6. `render_scene({code_path, data, voice, at:0})`, `get_job({id, wait:600})`, la voz en la línea de tiempo en el mismo segundo (o `data.lead` segundos después, si primero saluda), `add_scene_sounds` y música muy baja. Con `transparent:true` el personaje va encima de un video del usuario. Exporta solo cuando lo apruebe.
7. **Un personaje del usuario**: hace falta la misma imagen con la boca pintada en varias formas y con los ojos cerrados; la guía dice cuáles. Un editor de imágenes con IA las hace a partir de una. Solo ilustraciones suyas o con permiso: nunca la cara de una persona real sin que ella lo pida, ni personajes de otros.
El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
