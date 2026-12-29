# Flip Studio 0.41: motion graphics y película pequeña

Rama `flip/v0.41-motion` (worktree `codigo\Flip-041`). Sin publicar: espera el sí de Jorge y sale con un grupo de cambios.

## De dónde sale
Jorge pidió (2026-12-29) analizar un video de motion graphics, decir si cabe en la app, investigar a fondo y crear un skill. Cabe: `render_scene` ya
dibuja cuadro a cuadro con código; faltaban el kit, la guía y el método.

Estudiado: cinco videos (v2_P83zZmtY, exDMmwHpd7Q, 0N0NHlvMEWs, vpnVit-AJLs, 5j4HmfgPCDI), el de los cinco repositorios (WgAKivcTL7w) y sus repositorios,
**solo leídos**: nada se descargó, instaló ni ejecutó.

| Repositorio | Licencia | Qué tiene | Qué se tomó (idea, no código) |
|---|---|---|---|
| heygen-com/hyperframes | Apache-2.0 | HTML a MP4, el mejor método de cortes | misma dirección y velocidad a los dos lados del corte; sin vaivén de relleno; pausa antes del clímax |
| lemomo-ai/lemo-opuscar | mixta: código MIT, guías **no comerciales** | 99 estilos | nada copiado; confirma: música primero, revisión en una sola tanda |
| GovinduSasanka/opus-motion-library | MIT | 615 piezas para Remotion | datos: mostrar la cantidad además de la cifra |
| Vincentwei1021/video-shotcraft | Apache-2.0 | 124 planos de tarjetas | montón → abanico → elegida; reparto cada vez más rápido |
| artemnovitckii/claude-animation-skills | MIT | 16 estilos | cifra que acompaña a la línea; nunca inventar datos |

No conviene instalarlos en Flip: casi todos piden Remotion (de pago para empresas de más de 3 personas) o su propio Chrome y Node, y nuestro dibujador ya lo hace dentro de la app.

## Hecho
- `scene-kit/kit/motion.js`, `examples/motion.js`, `guides/motion.md`, `guides/index.md`, skill `escena-motion`, README, catálogo del MCP, galería
  (tarjeta, video y español; los demás idiomas, sin traducir como los otros estilos), prueba `styles.size()` = 16.
- Skill personal `motion-graphics` (`~/.claude/skills`), con revisión automática `scripts/revisa.py`.
- Muestras: `E:\FlipStudio\pruebas\motion` (`motion_h/v.mp4`, `motion_fh/fv.mp4`; escenas en `escenas/`, sonido `sonido.py`).

## Falta
- El visto bueno de Jorge a las muestras.
- Compilar, `precheck`, abrir la galería en ventana y dibujar el ejemplo con `render_scene` dentro de la app.
- Página `/claude/` (es y en) y tutorial del estilo, con otra historia.
- Subir la versión de la app (el plugin ya está en 0.5.0).

## Segundo estilo: película pequeña (`film`, skill `escena-pelicula`)
Del video lVBzG0PYHow y su repositorio `nocodehack/film-director` (Apache-2.0, solo leído: método, no código). Un mundo de fórmulas con luz calculada
por rayos, una sola toma, siete pasos revisados. Gana a lo nuestro en luz, niebla y toma única; es mucho más lento. Los otros estilos se quedan como están.

Hecho: `kit/film.js`, `examples/film.js` («Dos luces», dos robots propios, sin palabras; Jorge pidió cambiar la oveja), `guides/film.md`, índice, skill, README, catálogo, galería, español, prueba `styles.size()` = 17.
`SceneRenderer.cpp` usa **Vulkan** solo cuando la escena importa `flip/film.js`: con Direct3D el mundo no termina de compilar.
Muestra y sonido en `E:\FlipStudio\pruebas\pelicula`. Skill personal `pelicula-3d-codigo`; tutorial en `pelicula\TUTORIAL.md`.

Falta, además de lo de arriba:
- Visto bueno de Jorge a la muestra.
- Probar dentro de la app: que Vulkan arranque con Edge y con Chrome, y qué se ve en un equipo sin Vulkan (debe dar un error claro, no una espera).
- `frameTimeoutMs` es 60 s: comprobar que un cuadro a 1080p con 28 exposiciones cabe en una tarjeta modesta.
- Valorar `proof`, la hoja de guion y la audición en las guías de los demás estilos.

## Tercer cambio: muñecos de cubos (`cubes`, guía `escena-bloques`)
Jorge pidió un estilo propio igual o mejor que el del skill de bloques que compartió (ese paquete no trae licencia: solo se usa para sus videos y
**ninguna línea entró en Flip**). `kit/cubes.js` es nuestro: personas de cubos pequeños con cejas, párpados y boca, manos que llegan, pies que no
resbalan, y fotos que se deshacen en cubos y forman a la persona. Reemplaza al estilo `blocks` (se quitaron su guía y su ejemplo; `kit/blocks.js` se
queda para las escenas que alguien ya guardó). En la galería sigue la tarjeta «Bloques», con foto y video nuevos.
Muestra «La gotera» y su sonido en `E:\FlipStudio\pruebas\cubos`.

## Cuarto cambio: un solo skill para todos los estilos
Antes, 17 skills con los mismos pasos repetidos. Ahora `skills/videos-animados/SKILL.md` (tabla «lo que quiere → estilo» y pasos comunes) y una ficha por
estilo en `references/escena-*.md`. `how_to` y los prompts siguen respondiendo a los nombres `escena-*` (ficha + pasos comunes): galería, página y
tutoriales grabados no cambian. Al agregar un estilo: ficha nueva, fila en la tabla y nombre en `guidesShipAndRead`.

Falta comprobar en ventana: que la galería abra, que Claude reciba la ficha con los pasos y que al actualizar se borren los 17 skills viejos de
`~/.flip-studio/claude/plugin`.

## Quinto cambio: siete técnicas más en `motion.js`
Del video Dx6c5isxnN0 (diez repositorios para HyperFrames), **solo leídos**; Jorge pidió sumarlas (2026-12-29). Código propio:
cámara con muelles y zoom proporcional (`chain`, `camera`), estirón por dos bordes (`stretch`), cambio de palabras (`swap`, `swapWidth`), cifras que
ruedan (`odometer`), cursor (`pointer`), escritura a mano con cualquier letra (`handwriting`: saca la línea media de cada letra y ordena los trazos)
y diagrama que se dibuja solo (`diagram`). Entra la fuente Caveat Bold (OFL, la misma del paquete de fuentes) en `scene-kit/fonts`.
Muestra «Quitar silencios» (17 s, dos formatos): `E:\FlipStudio\pruebas\motion`, escena `escenas/silencios.js`, sonido `sonido_sil.py`.
**Regla de Jorge:** las pruebas de motion graphics son siempre sobre Flip Studio o Holy App.
Falta probarlas dentro de la app con `render_scene`, como todo lo de la 0.41.

## Sexto cambio: ocho herramientas y personajes que hablan (Jorge, 2026-12-29: «haz las 8… todo debe salir en esta versión»)
Salen juntas con las siete técnicas de arriba. Estado de cada una: [ ] por hacer, [c] en código, [p] probada en ventana.
- [p] 1 Sonido automático: `add_scene_sounds` pone un sonido del paquete en cada `event`, con su golpe en el instante y varía (`McpScene.cpp`).
- [p] 2 Fondo transparente: `render_scene({transparent:true})` → VP9 con alfa (.webm).
- [p] 3 Revisión: `check_scene` avisa de textos cortados, chicos, tapados o con poco contraste, partes quietas, final corto y cuadros vacíos.
- [p] 4 Marca: la de «Marca» de las plantillas (BrandKitDialog) llega a la escena como `brand`; `get_brand`/`set_brand` por MCP.
- [p] 5 Figuras propias: `kit/figures.js` (iconos y reacciones).
- [p] 6 Varios formatos: `render_scene({formats:["9:16","1:1","16:9"]})`.
- [p] 7 Cambiar textos sin código: ficha `.scene.json` junto al video, `edit_scene` y panel «Escena» en Propiedades.
- [p] 8 Pantallas de la app: `kit/screen.js` sobre una captura real.
- [p] 9 Personajes que hablan: `render_scene({voice})` da a la escena palabras y volumen; `kit/speech.js` los vuelve bocas; ejemplo `host`.
  Aspecto: Jorge rechazó dos veces las personas dibujadas con código. Ahora son **pinturas** (FLUX 3 local, estilo de sus tres imágenes, personas
  nuevas) y `kit/puppet.js` las mueve: bocas pintadas sobre la cara ampliada, parpadeo, cabeza, respiración. `kit/host.js` y `kit/tall.js` se quitan
  cuando apruebe la muestra. Trabajo en `E:\FlipStudio\pruebas\personajes` (`pinta2/3.py`, `bocas2.py`, `pega.py`, `corta.py`, escena `habla.js`).

**Personajes, segunda parte (2026-12-29).** Jorge pidió actuación «como animador de Disney» y pasó hojas de gestos: el gesto lo hacen cara y manos juntas.
`acting()` decide cejas, mirada, párpados, cabeza y acentos a partir de lo que se dice; `cues` con `pose` trae un gesto pintado entero. Vera ya va con la
app (`scene-kit/people/vera`, cinco gestos). Muestra en `E:\FlipStudio\pruebas\personajes\entrega`; Jorge aprobó el estilo de Vera como base.
**Los siete (2026-12-29):** Estrella, Nico, Vera, Bruno, Olga, Samuel y Lucía en `scene-kit/people` (3,6 MB), los cinco gestos cada uno. Video en
`E:\FlipStudio\pruebas\personajes\entrega\los_siete.mp4`. Para hacer otro: `todo.py` (pintar), `elige.json`, `arma.py`, `ve.py`. Los guiños se repintan con
`guino3.py`: a la primera salen con rayas alrededor del ojo (lo notó Jorge en Bruno).

## Tutoriales pendientes (Jorge, 2026-12-29), con la 0.41 ya publicada
Para `/claude/`: el corto del robot (**aprobado**, `E:\FlipStudio\Peliculas\robot-nieve\entrega`), los personajes de cubos y motion graphics.

## Prueba en ventana (2026-12-29, portable de la compilación 52573334168)
Visto en la app: marcas (varias, y «cómo habla»), galería con 18 estilos, voz con boca y subtítulos, 9:16 + 1:1 + 16:9, pestaña «Escena», `edit_scene`, sonidos, cubos, figuras, pantallas, revisión y las siete técnicas.
Fallos encontrados y corregidos después de esa compilación (**mirarlos en ventana en la siguiente**):
- `film` perdía la tarjeta un segundo después de abrir el navegador (Edge 8 de 10, Chrome 6 de 6). No era potencia: con `--disable-gpu-compositing`, 20 de 20 y 10 de 10. Prueba: `estilos-3d\repite.mjs`.
- Una escena transparente empujaba el video en vez de ir encima: ahora va en su propia pista, arriba. Y avisa en `log` si la escena pinta todo el fondo.
- El ejemplo `host` ponía los subtítulos de Vera con una voz sin transcribir.
- Los segundos de la hoja de vista previa salían cortados; el texto de «Personaje que habla» no cabía en la galería.
Vistos en la compilación 52597451630: película 8 de 8, transparente en su pista, textos completos.

### «Conectar con Claude» (2026-12-29)
Se prueba sin tocar la configuración de Jorge: abrir la portable con `CLAUDE_CONFIG_DIR` en una carpeta vacía y copiar antes `~/.flip-studio`. Tres avisos en verde; se quitan las guías viejas.
Un asistente nuevo, solo con las guías, hizo un video con Lucía. De sus tropiezos salió: `[pausa]` al inicio, un punto suelto como palabra, aviso falso de `check_scene`, `remove_asset` dice el nombre, `voice` anuncia las voces gratis, `data.lead`, lista de íconos y voz sugerida por personaje.
Compilación 52602524879: `[pausa 1s]` al inicio visto en ventana (voz y subtítulos). `check_scene` con `film` no terminaba (300 cuadros con toda la calidad): ahora 2 exposiciones y aviso de que sigue viva; 30 s con la tarjeta ocupada, visto en la app.
Sin probar: un equipo sin Vulkan. **Falta: el sí de Jorge para PR, tag v0.41.0 y MSIX**, y después los tres tutoriales.
