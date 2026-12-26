# Plan 0.37.1 — arreglos que salen de los tutoriales horizontales

Rama `flip/v0.37.1` (worktree `codigo\Flip-0371`), desde `main` tras la 0.37.0. Se va llenando mientras se
graban los tutoriales horizontales (`E:\FlipStudio\Tutoriales-Horizontales\LISTA.md`); una sola compilación al final.
Nada se publica sin Jorge.

## Hechos (sin compilar todavía)

- **Seguimiento:** al empezar un seguimiento nuevo sobre un texto sin animación salía el aviso «Los fotogramas clave de
  posición … se reemplazaron» y tapaba «Seguimiento listo». La posición fija (una sola clave) contaba como animación;
  ahora solo cuentan las pistas con más de una clave (`resetTrackedKeys`).
- **Motion Tools › Doblar (es):** «Enderezar al entrar» salía cortado («Enderezar al ent...»); ahora «Enderezar» (la
  ayuda del botón ya explica que se endereza desde el cabezal).

## Pendientes

- **Nombres de las plantillas de Stock ya instaladas:** quien instaló un fx-* antes del 2026-12-20 ve los nombres de
  relleno en inglés («Liquid transition 23-01») en Transiciones › Líquidas y VFX. La app solo vuelve a bajar un paquete
  viejo cuando se usa desde Stock (`MarketClient::stockTemplateOutdated`). Propuesta: al cargar el catálogo de Stock,
  bajar en segundo plano los instalados cuyo `version` cambió (o al menos tomar los nombres del catálogo). Decidir con
  Jorge.
- **Motion Tools › Herramientas, botones de abajo (horizontal):** en una pasada, tras pasar de Transformar (con «Capa 3D»
  recién encendida) a Motion Tools y bajar con la rueda, FOCO, AÑADIR NULO y CENTRAR no hacían nada con clics simulados;
  volviendo a elegir el texto en la línea de tiempo funcionaron siempre. No se pudo repetir a voluntad: mirarlo con el
  ratón real antes de dar por bueno el panel.
- **Luces:** un foco apunta siempre al centro del cuadro, así que moverlo en X apenas desplaza la mancha de luz (el tutorial
  vertical 15 lo hacía así). Lo que barre es «Inclinación Y» con dos claves. Pensar en un punto de interés como en AE.
- **Títulos letra a letra con la misma palabra (hecho):** en una plantilla con dos títulos letra a letra (fx-y34-e04,
  «SMOOOOTH» / «ANIMATION»), escribir en el primero la palabra del segundo los unía como capas de un mismo título: el
  formulario perdía un campo, `set_template_text` decía «The text was not changed» y lo siguiente se escribía en los dos
  («CURVES / CURVES» en el tutorial 21 en inglés, también en el vertical). Ahora cada reescritura numera sus letras en un
  bloque propio de 100000 y `findLetterTitles` solo une líneas del mismo bloque. Prueba
  `sceneTemplateLetterTitlesWithTheSameWordStayTwo`. Falta compilar y verlo en ventana.

- **Colores de una plantilla por MCP:** `template_info` devuelve `colours:[{hex, uses}]` y la llamada nueva
  `set_template_colour({clip, from, to})` cambia un color como el panel Colores (`replaceTemplateColour`). Salió en el
  tutorial horizontal 28: el gancho fx-t40-e09 (texto blanco sobre una mancha blanca) no se leía y no había forma de
  cambiarlo. Falta compilar y probarlo.
- **Pluma (hecho, 8c251):** el primer clic pintaba el cuadro entero con el color del relleno hasta el segundo clic
  (la capa nueva es del tamaño del lienzo y un trazado de un solo punto caía al rectángulo de la caja en `shapePath`).
  Ahora un trazado sin área no dibuja nada; prueba `customPathOfOnePointDrawsNothing`. Se vio grabando el tutorial 35.
- **Texto de plantilla de dos líneas agrandado (pendiente):** `set_template_text size` agranda cada campo desde su ancla
  y no aparta el otro; en fx-l52-e09 «LUZ QUE / CORRE» a 150/170 se montaron. El tutorial 34 se quedó con el tamaño original.

- **Subtítulos automáticos: palabras inventadas sobre un final en silencio** (6c252, con prueba): en el viral 6 horizontal en inglés Whisper escribió «You you» sobre 2,8 s de silencio después de la voz; el alineador no las ubicaba y `dropUnheardTail` las dejaba. `dropSilentTail` quita las palabras finales que empiezan después de la última voz del mapa de habla. Comprobar en ventana con `hv06/media/receta-en.mp4`.

## Prueba en ventana de la compilación 51086131193 (2026-12-22)

- `set_template_colour`: bien (fx-t40-e09, blanco → rosa; el panel Colores muestra el color nuevo).
- Títulos letra a letra con la misma palabra (fx-y34-e04): bien, quedan dos campos («ANIMATION / CURVES»).
- Pluma: bien, el primer clic ya no pinta el cuadro.
- Subtítulos: **seguía «You you»** en `receta-en.mp4`. Dos causas: en este equipo (y en casi todos) no está el modelo de voz
  Silero (es un extra), así que `dropSilentTail` no corría; y las palabras inventadas empiezan donde termina la última real
  (el tramo se reparte), dentro del margen. Arreglo: sin el modelo, `lastLoudUs` (último momento por encima de -40 dBFS)
  hace de mapa de habla, y se mira la mitad de la palabra, no su comienzo. Con pruebas; falta otra compilación.

- **Compilación 51117148693 (2026-12-22):** probado en ventana con `receta-en.mp4` (copia nueva, sin transcripción guardada): 6 subtítulos, el último «Enjoy!»; ya no sale «You you». Las cuatro cosas de la 0.37.1 están bien en ventana. Portable en `E:\FlipStudio\pruebas\run-0371b`. Nada publicado: esperar el «sí» de Jorge.

- **Voz local: frase que acaba en murmullo** (2026-12-23): una frase salió con 2,6 s de voz y 13 s de zumbido a -33 dB; el recorte solo miraba silencio. `src/engine/SpeechTail.h` lo detecta (20 dB bajo la voz por más de 1 s), lo corta y repite la frase. Prueba `speechTailCutsAMurmur`. **Sin compilar ni oír en la app todavía.**

## Stock: contadores con textos sueltos (pendiente, decidir con Jorge)
- El paquete publicado de `yt-reto-premio-gigante` es de antes de `count_fn` con el contador del motor: lleva 49 textos («$3.161», «$6.182»…) y solo el último es editable. Si se cambia el premio, la cuenta sigue yendo a 50.000.
- `templates_c1.py` ya lo hace bien: hay que rehacer y subir los paquetes de `count_up`/`count_fn` (sin `cuts=True`). En los instalados aquí solo aparece este; falta mirar los demás en el servidor.

## Ocultar un rostro u objeto: fuerza según su tamaño (hecho, sin compilar)
- El desenfoque era fijo (40): cuando la persona se acercaba, al final se la reconocía. Ahora usa un tercio del ancho del rostro en su momento más grande (40–100), y los bloques del pixelado también salen de ese ancho, no del promedio. Igual en Android (`src/tracking/hide.ts`).
- Probar en ventana: `pruebas/android/tut/caras/media/camina.mp4`, Seguimiento › Ocultar › Un rostro › Desenfocar.

## Del reel 25 «Portal» (2026-12-23, sin compilar)
- **Máscara de rectángulo hasta 150 %** (Ancho y Alto, y en el MCP hasta 2): con esquinas redondas al 100 % quedaban las cuatro puntas negras. Igual en Android.
- **La voz local suelta su memoria tras 5 minutos sin usarse** (`TtsController::releaseIdleModel`): Flip se quedaba con 8–11 GB. Comprobar en ventana: generar, esperar 5 min, mirar la memoria y volver a generar.
- **Miniaturas de la línea de tiempo en su momento exacto:** mostraban el fotograma clave anterior; en videos con pocos (exportados, descargados, pantalla) salía la misma imagen repetida o una de otro momento. Ahora decodifica hasta el cuadro (1,2 s como máximo) y la caché mira también la fecha del archivo. Prueba `filmstripTilesShowTheirOwnTime`. Ver en ventana con `pruebas/virales/portal/corredor.mp4`: el dedo tapa el lente en el segundo 3.

## De los reels 26 y 27 (2026-12-24, sin compilar)
- **Filtros en blanco y negro como en Android:** Blanco y negro intenso, Cine negro, Blanco y negro suave, Plata y Sepia (`kFactoryLooks`, `make_luts.py`, 16 idiomas).
- **Recortar un sujeto: «Dejar lo marcado / Quitar lo marcado»** (`removeSelection`): para quitar el cielo sin pasar después por Máscara › Invertir. Como en Android.
- **Pendiente: el recorte por clics (SAM2) va a 3 s por cuadro en este equipo** (7–9 min un clip de 5,6 s): corre en el procesador, la tarjeta queda en 0 % aunque está instalado `onnxruntime.webgpu`. Mirar por qué no la usa (`providerToTry`, `memory_attention` de 449 MiB) y soltar después la memoria (Flip quedó en 12 GB).
- **Clic en la parte escondida por una máscara** (`maskHidesPoint`): agarraba el clip de arriba aunque ahí fuera transparente (en el reel 27 no se podía mover el cuadro blanco). Ahora el clic pasa a la capa de abajo. Prueba `previewClipAtCanvasPointSkipsMaskedOutParts`. Un recorte con IA (matte) sigue tomando su caja entera.
- **Curvas (color): los extremos también se deslizan de lado** (`dragged` en `AdjustInspector.qml`): llevar el de arriba a la esquina superior izquierda deja todo blanco, como en otros editores. Antes había que subir los cinco puntos uno por uno. Igual en Android (`curveEnds.ts`). Ver en ventana.
- **«Dividir» con la fila de Máscara o Curvas elegida** (queda así justo después de ponerlas) no hacía nada; ahora corta su clip. Prueba `splitWithTheEffectRowPickedCutsItsClip`.

## Aceleración con la tarjeta gráfica (2026-12-24, sin compilar)
- **El extra «Aceleración con tarjeta gráfica» nunca se usaba:** el paquete guarda `onnxruntime-ep/webgpu/ep.json` y la app solo miraba en
  `onnxruntime-ep/`. `installedPluginEps` mira ahora una carpeta más adentro (prueba `accelerationAddonIsFoundOneFolderIn`). Medido fuera de la
  app en la RTX 5060: SAM2 pasa de 3,4 s a 0,35 s por cuadro. `probeMemoryAttention` corre una vez el grafo más pesado al cargar: si la tarjeta
  no puede, `buildSessions` vuelve al procesador.
- **Solo SAM2 y profundidad usan la tarjeta** (`pluginEpHelps`), medidos en ventana (compilación 51615216478): SAM2 170 → 42 s, profundidad 60 → 10 s;
  transcribir iba de 21 a **69 s** y el recorte de personas quedaba igual. Con dos modelos a la vez en la tarjeta la app **se cerraba** («Command
  encoding already finished»): `GpuTurn` los pone por turnos. Mejorar video y cámara lenta siguen en el procesador, sin medir.
- **Repetir «Recortar personas» reemplaza el recorte anterior** (prueba `peopleCutoutDoneAgainReplacesItself`); un segundo «Quitar lo marcado» intersecta.
- `lupdate` desde fuera del repo: `bash E:/FlipStudio/pruebas/lupdate-fuera/revisa.sh <repo>`.

## Revisado en ventana (2026-12-24, compilación 51622908496)
- Recortar sujeto, profundidad, transcribir y caras **a la vez**: 60 s y sin cerrarse. «Quitar lo marcado» sobre el cielo: 33 s.
- Recortar personas dos veces deja una sola máscara; rectángulo al 150 %; clic en la parte tapada elige la capa de abajo; Dividir con la fila LUT
  elegida; extremo de la curva; Blanco y negro intenso; miniaturas; nombres del menú de propiedades enteros.
- Salió cortado «Quitar lo marca…»: los dos botones van ahora uno debajo del otro.

## De los reels 32 y 34 (2026-12-24)
- **«Sacudida al ritmo»** venía con la fuerza en 0: ahora 0,6 (revisado en ventana).
- **«Eco temporal / estela» no hacía nada en un video opaco** (venía así de Drift): el cuadro actual se pintaba entero encima de los anteriores. Ahora
  se promedian con su peso (`blendTimeEcho`, `applyTimeEcho`; prueba `timeEchoShowsItsTrailOnOpaqueVideo`). En Android era una imitación que emborronaba
  también lo quieto; ahora guarda los cuadros anteriores (`gl.ts › bindPast`). Falta ver en ventana con `pruebas/virales/multitud/gente.mp4`.
