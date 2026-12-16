# Plan 0.34 — Plantillas para videos largos

Rama `flip/v0.34-plantillas` (worktree `codigo\Flip-034`), salida de `main` tras la 0.33.1 (PR #74).

Jorge (2026-12-15): «he visto plantillas que quisiera que duren más, pero cuando las alargo se alargan en loop, lo cual me
gusta, pero quisiera que se le pudiera poner un tiempo de duración antes del ease out; hay plantillas que tienen audio,
debería poderse desconectar; cuando entro a la plantilla por dentro no es fácil volver a la principal; la vista previa de
las plantillas salen 3, debería salir solo una y en tamaño horizontal».

## Qué trae
1. **Mantener en pantalla** (junto a Repetir, que sigue siendo lo de siempre): `Clip::holdAtUs` / `holdUs`,
   `core/TemplateHold`. La plantilla entra, se queda `holdUs` y después sale. `templateExitUs` busca sola dónde empieza la
   salida (último momento quieto con las capas en pantalla); se puede cambiar con «Detener en el cabezal». Los videos de
   dentro siguen corriendo y la música sigue sonando mientras espera, hasta donde alcance su archivo. Estirar el borde del
   clip cambia la espera y la salida queda siempre al final.
2. **Sonido de la plantilla**: casilla para apagarlo y «Separar audio» (panel Plantilla y clic derecho). Sale suelto, sin
   enlazar: borrarlo no borra la plantilla. No se ofrece en las que no tienen sonido.
3. **Volver al video**: franja propia arriba de la línea de tiempo y botón en el panel; al volver queda seleccionada la
   plantilla. El botón «Principal» de antes desaparecía con la barra angosta.
4. **Vista previa de Stock**: las horizontales usan `preview_wide_url` (una sola imagen, a todo el ancho del panel).
5. **Huecos de foto o video encendidos o apagados** (Jorge, 2026-12-15): ojo en cada hueco y casilla para todos
   (`setTemplateSlotShown`, usa `Clip::disabled`). Apagado no se dibuja; llenarlo lo enciende.

## Estado
- Visto en ventana con la primera compilación (1, 2, 3 y 4). Corregido de ahí: el campo «Tiempo extra» no seguía al borde del clip.
- Si la música de la plantilla dura justo lo que ella, se acaba en su final y la espera queda en silencio.
- Detección probada en Python con las 2399 plantillas (hoja de 48 títulos y tercios: todas se detienen completas).
- Pruebas: `sceneTemplateStaysBeforeItsExit`, `sceneTemplateSoundComesOutLoose`.
- Falta: compilar con el punto 5, probar en ventana y el «sí» de Jorge para publicar.

## Pendiente
- Lo mismo en la app de Android y el editor web.

## Prueba con un video largo (2026-12-15, «LA APOSTASIA», 30:41)

Editado en la ventana: 304 cortes de silencios, 10 títulos y tercios, 10 transiciones, 9 fotos y videos, música y efectos.
Errores encontrados y corregidos:

- Cada título nuevo abría una fila: diez títulos, diez filas, y el video quedaba escondido abajo. Ahora comparten fila si
  en ese momento está libre (`insertSceneTemplate`, prueba `sceneTemplatesShareARow`).
- Con «Fotogramas clave automáticos», mover una foto con el cursor fuera de ella le creaba una animación y se iba
  deslizando (`AppController::autoKeyAt`, prueba `autoKeyframesNeedThePlayheadOnTheClip`).
- Bajar la música bajo la voz (`duck_under`) analizaba los 304 cortes para cada música: 30 s sin responder y las claves de
  fuera se amontonaban al final. Ahora solo analiza lo que suena con esa música, de una vez, y no sube entre frases seguidas.
- Mezclador en una línea de tiempo baja: los números de la escala se montaban y el control de volumen no se podía arrastrar.
- `set_template_text` con el mismo texto respondía «error».

- Campos de número: el doble clic marcaba solo el decimal («0.0» → escribir 4 daba 0.4); ahora marca el número entero.
- **Transcripción local lentísima** (31 min para 30:41): Whisper corría sin ninguna optimización y con un hilo por núcleo
  lógico. Ahora se apaga solo la fusión que fallaba (`SimplifiedLayerNormFusion`) y se usa un hilo por núcleo físico
  (`kPhysicalCores`, para todos los modelos): de 237 a ~50 ms por palabra, mismo texto con los modelos small y medium.
- **Cerrar huecos** (visto bueno de Jorge, 2026-12-15): borrar, dividir izquierda/derecha o recortar un pedazo del video principal
  solo corría su pista; los títulos, fotos, sonidos y subtítulos de las otras perdían su frase (3,58 s en la prueba). Ahora lo siguen
  (`closeOnOtherTracks` / `openOnOtherTracks`), sin que una música en pedazos se monte sobre sí misma; el corte de silencios usa lo
  mismo. Las pistas bloqueadas no se mueven, y borrar un título no mueve nada más. Prueba `rippleKeepsTitlesOnTheirPhrase`.

Anotado, sin tocar:

- El extra «Aceleración con tarjeta gráfica» (`onnxruntime.webgpu`) nunca se usa: el paquete guarda `ep.json` en
  `onnxruntime-ep/webgpu/` y la app lo busca en `onnxruntime-ep/`. Arreglar solo la carpeta no sirve: Whisper por WebGPU va más
  lento que por el procesador (la memoria del decodificador va y viene). Hay que medir modelo por modelo cuál gana.
- Una exportación por MCP sin `height`/`crf` hereda los de la anterior (salió en 640×360): pasar siempre el tamaño.

## Para seguir (2026-12-15, tope de uso)
- Compilación 49679066372 en verde (commit con «Cerrar huecos»). Portable en `E:\FlipStudio\pruebas\run-034c`.
- En `E:\FlipStudio\pruebas\apostasia`: abrir la portable con un proyecto vacío y Acceso de agente, poner su pid en `pid.txt`, `python master.py`
  (transcribe, corta y edita el máster `Videos\2026-12-15 14-02-46.mp4`), `python onda.py` (Cerrar huecos), exportar en 1080p con tamaño
  explícito y revisar con `hojas.py` y `sync.py`. Al final: registro desde `respaldo\`, y el «sí» de Jorge para publicar.

## Fotos dentro de su forma (Jorge, 2026-12-15)
- Con «JOEL 2:28» (`fx-l54-e01`) la foto salía cuadrada por encima del círculo. Revisadas las 710 plantillas con huecos de foto
  sin máscara: 93 tenían el defecto (círculos, tarjetas redondeadas, marcos inclinados). Ahora cada hueco lleva su máscara dentro de la
  plantilla, así que sirve igual en la app, el celular y la web. Corrector: `tools/scene_templates/fit_photos.py write` (lee las medidas de
  `E:\FlipStudio\pruebas\fotos-forma\ver.py`); originales en `E:\FlipStudio\pruebas\paquetes-antes-fotos-forma`.
- **Sin bordes negros (2026-12-15):** en las 25 líquidas (VFX) el hueco lo hace el dibujo, que se mueve cuadro a cuadro. Se midió cada
  hueco a 30 fps (`fit_photos_track.py`) y la foto lo sigue **por debajo del dibujo**, que la recorta (`fit_photos_liquid.py`); en los
  huecos con forma rara (nota, gota) va un círculo encima. Las 661 de los packs que ya traían máscara se miraron con foto: bien.
- App: el logo de «Mi marca» entra entero dentro del círculo, también si el hueco se mueve (`containInBox`, prueba
  `brandLogoFitsInsideItsCircle`). Compilación 49700370813.
- **Falta, con el «sí» de Jorge:** subir esos 93 paquetes a Stock (`publish.py`, `publish_delta.py`). Quien ya los tenga los recibe solo al
  volver a usarlos (`stockTemplateOutdated`).

## Frases que Whisper se salta (2026-12-15)
- En el video de 27 min, Whisper saltó de «verso 11 dice» a «¿qué es apostasía?»: 13 s con la cita de Amós 8:11, y «Quitar silencios»
  la borró como pausa. Ahora la transcripción vuelve a escuchar, por separado, los huecos de más de 2,5 s que suenan como la voz
  (`voicedGaps`, `LocalTranscription.cpp` 3b); lo que siga sin entenderse queda en `Transcript::unheard` y el corte lo respeta.
- MCP: `transcribe` y `get_transcript` aceptan el nombre del archivo, como las demás herramientas.

## Segunda edición del video largo (2026-12-15)

Rehecho desde el máster (`E:\FlipStudio\pruebas\apostasia`, scripts `n1.py` → `n6.py`, `subs.py`, proyecto `n6.drift`): corte de pausas
con el versículo de Amós, 51 planos de Pexels/Pixabay (créditos en `stock\creditos.json`), 15 plantillas con foto, transiciones, efectos, subtítulos y música.
Errores encontrados y corregidos en la app:

- `add_effect` y `add_audio_effect` devolvían en `index` el lugar del clip en su pista, no el del efecto en su pila (solo se veía con más de un clip).
- `set_subtitle_cues` dejaba el clip en 30 s: los subtítulos siguientes se guardaban y no se veían. Ahora el clip crece.
- Transiciones «Empujar» y «Acercar»: a mitad del cambio las dos imágenes se volvían transparentes y se veía la pista de abajo (o se oscurecía). Ahora quedan sólidas.
- MCP: tras `load_project` de otra copia del mismo proyecto, el id de un clip seguía apuntando a su lugar anterior («No such clip»).

## Estado (2026-12-16)

- Video v3 aprobado por Jorge: `E:\FlipStudio\pruebas\apostasia\LA APOSTASIA editado v3.mp4` (proyecto .drift, .srt y texto para YouTube al lado).
- Compilación final: Actions 49747191606, en verde (portable en `E:\FlipStudio\pruebas\run-034h`). Comprobado en ventana: versículo de Amós transcrito y conservado al quitar silencios, índice de efectos, subtítulos largos, «Empujar», id de clip tras abrir otro proyecto.
- Detalle menor sin arreglar: si está abierto el aviso de «trabajo sin guardar» y se abre un proyecto por MCP, el aviso se queda en pantalla y dice «Proyecto sin título».
- **Publicada la 0.34.0** (2026-12-16, PR 75) y **subidos a Stock los 93 paquetes** con las fotos dentro de su forma. Se cambió solo `project.json` sobre los paquetes en vivo (`E:\FlipStudio\pruebas\stock-93\arma.py`); la carpeta anterior queda en el VPS como `flipstudio-templates.antes-fotos`. Probadas ocho bajándolas de Stock con la versión publicada.
