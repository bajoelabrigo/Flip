---
name: escena-real
description: Escena con luz real y física real hecha solo con código — madera, vidrio y metal que parecen una foto, objetos que se empujan y caen de verdad y suenan al tocarse. Úsala cuando pidan una reacción en cadena, dominós, una canica, un producto sobre una mesa, un logo o letrero que se enciende, «que parezca real» o «3D fotorrealista» sin video de IA.
---

# escena-real — `scene_guide({style:"real"})`

Formato: el que pidan (horizontal 1920×1080 o vertical 1080×1920), 30 cuadros por segundo, 10–25 s. Necesita Flip Studio 0.42 o posterior, Edge o Chrome y una tarjeta gráfica con Vulkan. Dibujar 18 s en Full HD tarda de 15 a 45 minutos: dilo antes.
1. **Idea**: una pregunta que se responde al final («¿llegará?»). Un empujón pequeño, cada cosa mueve a la siguiente y la última hace algo que importa. Otra máquina y otra historia que las del ejemplo, siempre. Cuéntala en tres frases y espera el visto bueno.
2. **La máquina, sin imagen todavía**: cajas y bolas con `flip/physics.js`. Mira `hits`: tienen que estar todos los golpes de la cadena, en orden. Si falta uno, ahí se corta: mueve esa pieza. Nada se anima a mano.
3. **La imagen**: `scene_guide()` y `scene_guide({style:"real"})`. `preview_scene` con un momento por golpe y `exposures: 10`. Apunta lo que está mal y corrígelo junto: vetas con costura, piezas que se atraviesan, algo que tapa a la canica, un fondo vacío.
4. **Un cuadro a tamaño real** antes de dibujar todo: enséñalo y espera el visto bueno.
5. **Sonido**: sale de los mismos golpes (`flip/sound.js`), cada uno en su cuadro. La escena lo devuelve en `audio`; después de dibujar, `add_scene_sounds({clip})` lo pone en la línea de tiempo.
Con el visto bueno, `render_scene({code_path, data, at:0, fps:30})` y `get_job({id, wait:600})`. Conjunto a −16 LUFS, `check_safe_zones` si es vertical y `review_timeline`. Nada se publica sin la confirmación del usuario.
El código corre aislado: sin internet y sin leer archivos, salvo los que pases en `assets`.
