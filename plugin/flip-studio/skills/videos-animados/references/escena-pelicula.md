---
name: escena-pelicula
description: Película pequeña en 3D hecha solo con código, en una sola toma sin cortes — un personaje, un lugar, una lámpara y una historia con voz. Úsala cuando pidan una película animada en 3D, una historia emotiva con un personaje, «luz de cine», «estilo Pixar» o «una toma sin cortes» dibujada sin modelos descargados ni video de IA.
---

# escena-pelicula — `scene_guide({style:"film"})`

Este estilo sigue sus propios pasos en lugar de los comunes.
Formato: el que pidan (horizontal 1920×1080 o vertical 1080×1920), 24 cuadros por segundo, 20–60 s. Necesita Flip Studio 0.41 o posterior, Edge o Chrome y una tarjeta gráfica con Vulkan. Dibujar 30 s en Full HD tarda de 20 a 40 minutos: dilo antes.
Siete pasos. En cada uno se mira y se corrige antes de seguir.
1. **Guion y voz**, en el idioma del usuario. Tres preguntas: ¿cuál es su tarea?, ¿qué se rompe?, ¿qué elige que le cuesta? Cada frase es algo que la cámara puede ver. Muestra el guion y espera el visto bueno. Otra historia y otro personaje que los del ejemplo, siempre.
   - Voz del usuario, `local_tts_generate` u otra que tenga; una línea por archivo. `transcribe` y `get_transcript({view:"words"})`: compara lo oído con el guion y repite la línea si sobra o falta una palabra. Los tiempos van en `data.cues`.
2. **Guion dibujado**: `scene_guide()` y `scene_guide({style:"film"})`. Una foto por frase con `preview_scene` y `exposures: 8`. Apunta lo que está mal y corrígelo todo junto: algo que tapa la cara, algo que no se reconoce, una acción que no cambia nada. Enséñala y espera el visto bueno: es la parada más importante.
3. **Audición del personaje**: solo su cara y su cuerpo, de frente, de lado, mirando arriba, triste y feliz. Diseño simple, sin dedos. Míralo a tamaño real.
4. **Luz**: una lámpara cálida y todo lo que toca; el resto, frío. La lámpara va entre la cámara y las caras.
5. **Movimiento**: primero los pies (el que pisa no se mueve), después cadera, pecho, cabeza y, al final, lo que cuelga. La mano toca antes de que la cosa se mueva.
6. **Cámara**: una tabla de momentos y una sola curva. `proof(...)` debe volver vacío. Después dibuja todo en pequeño (`exposures: 4`) y busca cuadros negros o saltos.
7. **Sonido**: viento, pasos en su cuadro, silencio antes del momento importante y música que baja bajo cada palabra. Conjunto a −15 LUFS.
Con el visto bueno, `render_scene({code_path, data, at:0, fps:24})` y `get_job({id, wait:600})`. Coloca voz, música y sonidos, `check_safe_zones` si es vertical y `review_timeline`. Nada se publica sin la confirmación del usuario.
El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
