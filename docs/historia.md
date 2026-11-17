# Historia de Flip Studio

Bloques que salieron de `CLAUDE.md` por espacio (2026-10-17). Se conservan tal cual: sirven
para entender por qué el código está como está, no como instrucciones del día a día.

---

## Estado de CLAUDE.md hasta el 2026-11-16 (movido el 2026-11-17)

## Estado (actualizado 2026-11-10)

### 0.31.0 PUBLICADA (2026-11-10) — kits de YouTube, TikTok, Instagram y logos en Stock, 3D más fiel
- PR #57 (`flip/stock-llt4` → `main`), tag `v0.31.0`, release (run 42854143614); copia en `versiones\FlipStudio-0.31.0`
  (hashes comprobados). MSIX: `msstore.yml` run 42854218829 → `tienda\FlipStudio-Store\paquete-0.31.0` y copia en
  `OneDrive\FlipStudio\tienda\FlipStudio-Store\paquete-0.31.0`. Novedades en la web (`flipstudio-web` `166d9`, desplegado).
- **Jorge subió el MSIX de la 0.31.0 a la Store (2026-11-10).** TXT `version` = 0.31.0 (Jorge, comprobado en DNS el 2026-11-10).
- **2026-11-14, Jorge: «no aparece nada de lo nuevo en Stock».** Estaba, pero al final: sin búsqueda la lista iba en el orden del
  índice y el Kit de YouTube nuevo empezaba en la página 15. `flipstudio-api` rama `traduccion` `cb97f` (desplegado): sin
  palabras, lo más nuevo primero (`newestFirst`, por `addedAt`); y Plantillas (lista y categorías) también oculta a una app
  vieja lo que pide una versión mayor (TikTok e Instagram se colaban en la 0.30). Comprobado: 886 piezas con sus archivos,
  hashes y 13 idiomas; Novedades da 1015 a la 0.31.0 y 129 a la 0.30.2.
- **2026-11-14, Jorge: «Kit de Instagram y TikTok deberían aparecer abajo de Kit de YouTube… y los dejas ahí donde están también».**
  `flipstudio-api` `1e0c5` (desplegado, `src/services/socialkits.ts`): tipos `tiktok` (Historias/Aperturas/Reels) e `instagram`
  (Historias/Tipografía/Presentaciones/Elementos) justo después de `ytkit`, secciones por el número de tanda del id; siguen
  también en Plantillas. Solo los ve la 0.31.0 o más nueva. Una tanda nueva `tkN`/`igN` hay que sumarla a `BATCHES`.
- **2026-11-15, reparto de Stock ordenado** (`flipstudio-api` `30505`, desplegado): las 230 Historias de Instagram se
  reparten por etiquetas (`instagramStory`): Historias con fotos 113, Frases 31, Moda 23, Ofertas 13, Perfiles 9, Fondos y
  títulos 24, Fechas especiales 5, y los «Swipe up» van a Elementos (27). VFX › Electricidad (1 pieza) entra en Energía
  (`MERGED_CATEGORIES` en `templates.ts`). Plantillas › «Estilo youtuber» se llama «Ideas para videos» en los 15 idiomas
  (`RENAMED_CATEGORIES` en `i18n.ts`, gana a los `categoryNames` del índice).
- **2026-11-15, editor web:** los kits (YouTube, TikTok, Instagram) se ven en Stock con la insignia «app» pero solo se
  usan en el escritorio (y en la APK cuando exista): `DESKTOP_ONLY` en `flipstudio-app/src/stock/stock.ts`, rama
  `web/kits-escritorio` (sale de `web/auditoria`), **desplegada**. Es la rama viva de la web desde ahora.
- **0.32 en curso** (`flip/v0.32`, worktree `codigo\Flip-032`, `docs/plan-0.32.md`): Colores en el panel Plantilla,
  «Instalar todo» de extras en segundo plano (sigue al cerrar la app), ventana de inicio de sesión de Stock, y el
  desenfoque del cristal (máscara de capa de ajuste) en el ajuste Short/Video.
- **Al cerrar el 2026-11-16 (madrugada):** `flip/v0.32` = `ff569` (todo unido: motor de líquidos, Goteo, VFX A–E y H,
  grupos de recorte, tono por pieza; CI en verde), portable `pruebas\FlipStudio-0.32-todo2`. VFX en `flip/v0.32-vfx`
  (`docs/plan-vfx.md` › Estado): Jorge aprobó los líquidos v2 («me convenció»); sigue la próxima familia (humo). Nada de
  VFX en Stock: licencia y entrega las decide Jorge. yp10 v3 aprobado (`28c44`).
- **(Hecho el 2026-11-16, ver abajo)** Falta, en orden: probar la 0.32 en ventana con `-todo2` (Colores, ventana de sesión de Stock, «Instalar todo» con
  los 4 extras y cerrando la app a mitad —Jorge lo autorizó—, paneles nuevos de formas); renderizar de nuevo yp15/yp16
  con `GLASS_BLUR=True` con la 0.32; mirar muestras de yp8–yp17 en ventana; traducir las 299 piezas a 13 idiomas y
  subir (yp10/15/16 solo los ve la 0.32).
- **2026-11-16: los 4 puntos.** (1) 0.32 probada en ventana (`docs/plan-0.32.md` › Compilación y pruebas): todo bien;
  arreglo de etiquetas del Goteo en `flip/v0.32` `c9b8b`, **sin compilar**. (2) yp15/yp16 con `GLASS_BLUR = True`
  renderizadas con la 0.32. (3) Muestras de yp8–yp17 en un Short con foto detrás: bien. (4) **yp8–yp17 PUBLICADAS en
  Stock** (299, 13 idiomas, delta de 102 MB; 2845 en vivo): la 0.30.2 sigue viendo 129 novedades, la 0.31 1276 y la
  0.32 1314 (yp10/15/16 piden 0.32.0). **Pendiente (Jorge):** el cristal de yp15/yp16 NO desenfoca el video de abajo:
  la plantilla entra como composición y su capa de ajuste solo alcanza lo de dentro. Propuesta: modo «Pasar a
  través» de las composiciones en la 0.32 (como los grupos de Photoshop).
- **2026-11-16 (tarde): «Pasar a través» HECHO** en `flip/v0.32` (`docs/plan-0.32.md` § 8), probado en ventana con
  `pruebas\FlipStudio-0.32-pasar`: el cristal de yp15/yp16 ya esmerila el video; yp15/yp16 vueltas a subir con
  `passThrough` en `template.json`. VFX: Jorge rechazó publicar los calcados de RTFX; se hacen propios con
  `vfx_liquid_gen.py` (`flip/v0.32-vfx`, `docs/plan-vfx.md` › Líquidos propios): chorro y goteo APROBADOS; faltan
  salpicadura, racimo, anillo y gota. **Al final del 2026-11-16 las seis APROBADAS** (regla de Jorge: cada efecto
  cuenta una historia, causa → efecto → se apaga). Falta: cómo entran en Stock y la próxima familia (humo).
- **Trampa nueva:** `X-Cutwire-App` tiene que decir `FlipStudio/0.31.0`, no solo `0.31.0` (si no, el servidor no
  filtra por versión). Y `build.py` daba por fallado un video de vista previa de menos de 10 kB: ahora 2 kB.
- **Segundo grupo del Kit de YouTube** (yp8–yp17, `docs/plan-youtube-pack-2.md`): publicado el 2026-11-16.
- **Trampa nueva:** al subir una tanda grande a Stock, mirar la **primera página** de su tipo con la versión nueva.

### Kits de LOGO, TikTok e Instagram PUBLICADOS en Stock (2026-11-10)
- 392 piezas (`lg0`–`lg3` 19 en Kit de YouTube, `tk0`–`tk9` 96 en «Kit de TikTok», `ig0`–`ig14` 277 en «Kit de
  Instagram»), renderizadas con `pruebas\FlipStudio-motor-0109f` (run 42684960594, commit c8b157f: el ajuste mide el
  diseño en su tramo quieto), 13 idiomas, `minAppVersion` 0.31.0. En vivo: 2546 plantillas. Planes en
  `docs/plan-logo.md`, `plan-tiktok.md`, `plan-instagram.md`.
- Revisado en ventana con la 0109f: historias de Instagram en 16:9 (ig1, ig4, ig7, ig10, ig14), botones ig11 e ig13 en
  un Short; antes, TikTok en 16:9 y LOGO en Short.
- **Trampa nueva:** la regla de `minAppVersion` de `publish.py` era `ig\d-` y dejó fuera ig10–ig14: usar `\d+`.
- **Trampa nueva:** las plantillas están en la fila de categorías después de Stickers; en una ventana angosta hay que
  correr la fila con la rueda (`click.ps1 -Wheel -120`, que usa coordenadas de pantalla).
- Jorge: «vamos a terminar otras carpetas y subimos todo junto» → con LOGO, TIKTOK e INSTAGRAM terminadas se publica
  la 0.31.0 (PR #57).

### Stock: títulos tit1–tit7, llt16, YouTube Pack yp0–yp7 y llt11 rehecho PUBLICADOS (2026-11-09)
- Jorge: «al terminar ya subes todo». 494 piezas nuevas + las 20 de `llt11` rehechas, renderizadas con la portable
  `pruebas\FlipStudio-motor-0109c` (run 42599880672, rama `flip/stock-llt4`), 13 idiomas, delta subido (2154 en vivo).
  Las nuevas llevan **`minAppVersion` 0.31.0** (`publish.py`): usan el motor posterior a la 0.30.2 (Remolino, desenfoque
  gaussiano real, orden de profundidad y **emparentado 3D**, contador lineal, roles Short/Video). **Nadie las ve hasta
  publicar la app 0.31.0**. Versión 0.31.0, `release-notes/0.31.0.md`, CHANGELOG y notas de la Store ya en la rama; PR
  [#57](https://github.com/bajoelabrigo/Flip/pull/57) en **borrador**. Jorge (2026-11-09): «mejor vamos a terminar otras
  carpetas y subimos todo junto»: sin tag, sin MSIX y sin web hasta entonces. La sección de novedades de la web está en
  `docs/novedades-0.31.0-web.patch` (aplicarla en `flipstudio-web` al publicar; ampliar notas con lo que se sume).
- Revisado en ventana (0109b y 0109c): contador, desenfoque, Remolino, ajuste Short/Video de títulos, tercios, yp2 (triángulo
  hijo 3D de la caja), fondos `cover`, y yp4 vertical en un video horizontal (los discos quedan algo cortados, es el diseño).
- **Arreglos del motor en esta tanda:** rol `cover` (un fondo entero crece parejo hasta cubrir); emparentado 3D
  (`clipParentWorld3d`, `GpuLayer::parentWorld`); al insertar una plantilla los ids de mate, carril y padre se remapean en
  **todas** las pistas (antes por pista: un mate de otra pista quedaba apuntando al id viejo); el ajuste Short/Video mueve
  `parentRest` con el padre.
- **Trampa nueva:** `merge.py` de `stock_i18n` salta (y mueve a `merged/`) las claves que todavía no están en los índices de
  `publicar`: traducir antes de publicar obliga a guardar las tandas aparte y fusionarlas después de `publish.py`.
- **Trampa nueva:** la plantilla se cataloga al arrancar la app: una copiada a `scene-templates` con la app abierta no sale.

### Stock: 129 tercios nuevos llt4–llt15 PUBLICADOS (2026-11-07, noche)
- Todos los videos de `Downloads\EDITAR PARA STOCK\LOWERTHIRDS` rehechos «casi iguales» (`templates_llt_d.py` … `_o.py`,
  rama `flip/stock-llt4`), renderizados de nuevo en `tienda\plantillas\render-llt-final`, copiados a `paquetes`, con
  `minAppVersion` 0.30.0 y los 13 idiomas. Subidos con `publish.py` + `publish_delta.py` + `apply_delta.sh` (1660 plantillas).
- Jorge revisó los 12 videos de comparación; corrigió solo Aleix Richard nº 8 (`llt11-8`): palabras en escalera que salen
  en el mismo orden en que entran (`StepPiece`) y 2,2 s como el original. En todo `llt11` el cargo asomaba una franja al
  estar fuera: ahora baja `alto + 26` px.
- **2026-11-08, `llt11` rehecho entero** (Jorge: «eran todas las de esa serie»): cajas que nacen como línea con panel
  blanco delante, marcos y líneas con punta blanca, foto descubierta por una franja, nombres desde atrás o con fundido, y
  cada una con la duración del original (`wipe`, `frame`, `words(how=…)`, `photo` en `templates_llt_k.py`). Ya está en
  `paquetes`, **sin subir**: Jorge quiere subirla junto con el próximo grupo nuevo (en Stock sigue la versión vieja).
  Comparación: `prototipos-degradado-11\comparacion-serie-corregida.mp4`.
- **Falta:** ver el formato vertical (Short) de los tercios en la ventana de la app.
- **Trampa nueva:** varios agentes de traducción en paralelo escriben su script con el mismo nombre en el scratchpad y se
  pisan: pedir nombres únicos.
- **2026-11-08, carpeta TITLE entera hecha (Jorge: «al final yo reviso todo»), SIN SUBIR:** `tit1`–`tit7` (`templates_tit_a`…`_g`,
  126 títulos, orden 8800–8941) y `llt16` (`templates_llt_p`, 9 tercios de 38277673, orden 8760–). Aprobados tit1–tit3;
  falta que Jorge revise tit4–tit7 y llt16 (`prototipos-titulos-4`…`-8\comparacion-*.mp4`). 3547929 es el logo del
  sitio de stock: no se hizo. Notas en `estudio-<video>\NOTAS.md`.

### 0.30.2 PUBLICADA (2026-11-07) — curvas iguales a After Effects (arreglos)
- PR #56 (`flip/v0.30.2` → `main`), tag `v0.30.2`, release (run 42331235247), MSIX `msstore.yml` run 42331254692 →
  `tienda\FlipStudio-Store\paquete-0.30.2` **y copia en `OneDrive\FlipStudio\tienda\FlipStudio-Store\paquete-0.30.2`**
  (Jorge trabaja desde la tableta y sube el MSIX desde ahí). La 0.30.1 **no se subió** a la Store: las notas «0.30.2,
  combinadas con la 0.30.1» de `docs/store-listing.md` cubren las dos. Falta (Jorge): subir el MSIX y, al aprobarse, TXT `version`.
- Hecho a mano en ventana contra 6 capturas de AE (comparaciones en `E:\FlipStudio\pruebas\v031\comparar`, aprobadas por
  Jorge): EASY OUT, pelota lanzada separada y con Continua, caja con Alt, rebote suave, billar con Itinerante.
- **Trampa nueva:** las formas de AE se miden por píxeles, no a ojo: la pelota con Continua da 0,50/0,20/0,05 de la
  velocidad inicial a ¼, ½ y ¾ del tramo (influencias ~33 % y velocidad inicial ≈ 3,2 × la media).
- **Trampa nueva:** en AE Ctrl+clic sobre una clave cambia su interpolación (aquí igual); para sumar a la selección, Mayús+clic.
- **Trampa nueva:** una clave recta no es «Continua»: al sacar el tirador de un lado el otro conserva su velocidad
  (`straightOther` en `speedDrag`). Desplazar en el tiempo parte la cúbica del recorrido con de Casteljau en cada clave
  (`roveJoinedPosition`); con tercios del tiempo hacía un quiebre.
- **Trampa nueva:** un trayecto unido curvo se mide en octavos de arco: la velocidad de un eje salta un poco en las
  claves aunque el tiempo sea suave. Las pruebas de suavidad del tiempo van con «Trayecto recto».

### 0.30.1 PUBLICADA (2026-11-05) — arreglos (Jorge: «es una corrección, no son novedades») — **detalle en `docs/plan-0.30.1.md`**
- PR #55 (`flip/v0.30.1` → `main`), tag `v0.30.1`, release (run 41992980133); copia en `versiones\FlipStudio-0.30.1` (hashes
  comprobados). MSIX: `msstore.yml` run 41993039969 → `tienda\FlipStudio-Store\paquete-0.30.1`. Notas de la Store: «Notas para la
  Store (0.30.1)» en `docs/store-listing.md`. Novedades en la web (`flipstudio-web` `fc458`, desplegado).
- Gráfico de velocidad como AE (tiradores amarillos solo en claves elegidas, el tirador cambia solo su clave), Squash: su capa
  de ajuste sigue elegida al marcar claves, Stock: la rueda recorre las categorías del tipo y la lista empieza arriba.
  Probado en ventana (r1–r4). **No se subió a la Store** (va junto con la 0.30.2).
- **Regla (Jorge):** los arreglos después de publicar van como versión de parche (0.30.1), no como la siguiente.
- **Trampa nueva:** la capa de ajuste de Squash vive en **su propia pista** (hija de la del clip, `scope: parentTrack`): para saber
  si un ajuste es «de» un clip usar `adjustmentTargetState`, no comparar la pista.
- **Trampa nueva:** la rueda de un `Flickable` de Qt 6 deja un flick andando: al cambiar de lista con la rueda hay que llamar
  `cancelFlick()` antes de subirla, o la lista nueva baja sola.
- **Trampa nueva:** `flipstudio-web/tools/make_novedades.py` reescribe la página entera distinto a la publicada (rompe «m*****»
  y quita «Editar en línea»): para una versión, insertar solo su sección a mano.

### 0.30.0 PUBLICADA (2026-11-05) — fotogramas clave, nulos y formas como AE, Academia — **detalle en `docs/plan-0.30.md`**
- PR #54 (`flip/subtitulos` → `main`), tag `v0.30.0`, release (run 41957455028, 2 h 10 min: el tag no tenía caché de `main`
  y compiló Skia/ICU desde cero); copia en `versiones\FlipStudio-0.30.0` (hashes comprobados). MSIX: `msstore.yml` run
  41957495499 → `tienda\FlipStudio-Store\paquete-0.30.0`. Web `flipstudio-web` `main` 78e67 (Academia + novedades + índice
  de extras) **desplegada**. **Jorge subió el MSIX (2026-11-05).** Falta: cuando la aprueben, TXT `version` = 0.30.0.
- Lo de abajo es la historia de antes de publicar.
- PR #52 unido a `main`; el tag `v0.30.0` se **borró** y el release se canceló antes de salir (Jorge encontró que
  Clonar/pegar claves perdía el Rebote). Arreglado en `flip/subtitulos` (`pasteKeyframes`), compilación r16
  (run 41798607082) **sin probar en ventana**. Después: PR nuevo, tag, release, MSIX, web.
- Ya hecho y en vivo: Kit de YouTube sin el fondo «Tu video» y con la pregunta Short/Video (`fitOverlayLayout`),
  310 plantillas subidas a Stock; extras `voces.ia` y `traduccion.local` en el release `packages` (el índice de la
  web va en `flipstudio-web` `80cca`, sin desplegar).
- **2026-11-04 (mañana):** Jorge pidió que todo el curso de fotogramas clave de AE (`docs/tutorial-keyframes-ae.md`)
  se pueda hacer en Flip antes de publicar. Hecho y **probado en ventana en la r20** (run 41833162993). Falta su sí
  para publicar (tag `v0.30.0`, release, MSIX, web `80cca`).
- **Trampa nueva:** un color animado de un efecto se arma desde sus canales; si sale `#rrggbbaa` y el shader declara
  `uniform vec3`, no se aplica y queda el color de antes (sin error). Solo los colores con alfa llevan 8 dígitos.
- **Trampa nueva:** `mcp_e2e.py` acepta `"mods": "ctrl,shift,alt"` en click/key/drag/wheel (los sostiene solo para la
  ventana de prueba con `AttachThreadInput` + `SetKeyboardState`); `pruebas	utorial-aeentana\middrag.py` toma una
  captura con el botón todavía apretado.
- **Trampa nueva:** el permiso del mouse va por ruta del ejecutable; un portable abierto desde
  `Downloads\FlipStudio\pruebas` (la unión) no es el mismo que desde `E:\FlipStudio\pruebas`.
- **Trampa nueva:** Rebote/Elástico solo actúan donde el valor se queda quieto (`settleOffset`): cualquier cosa que
  ponga claves después de una caída tiene que dejar una clave quieta antes.


- **2026-11-05:** Jorge dijo «pruebas todo y si está todo bien, ya desplegamos la 0.30 y la web» (y «corrige todo»).
  Arreglos de última hora en `flip/subtitulos` (curvas fluidas, trazo del movimiento, clave nueva al mover, nulo, Stock en
  árbol con flechas, Ctrl+[ por posición). **Trampa nueva:** en QML no calcular el `visible` de un padre con el `visible` de
  sus hijos (un hijo de un padre oculto se lee oculto y el padre no vuelve). **Trampa nueva:** el teclado de Jorge es
  latinoamericano (0x080A): [ ] salen con Mayús; los atajos con [ ] van por código de tecla (`AltGrShortcutFilter` en `main.cpp`);
  para simularlos, `vk` 0xBA/0xBB (códigos 0x1A/0x1B). **Trampa nueva:** cada movimiento de un arrastre que llame
  `notifyTracksChanged` rehace la línea de tiempo y los paneles: dentro de un arrastre usar `emitPreviewEdit`.

### Academia de la web (2026-11-04, noche) — **detalle en `docs/plan-academia.md` › Estado**
- 26 lecciones (3 niveles × 6 temas; Texto tiene 3, 4 y 3 lecciones) con capturas reales, en `flipstudio-web` rama `academia`, **sin desplegar**. Un tema admite `<tema>-2.json`, `-3.json`…
  Generador `flipstudio-web/tools/academia/build.py`; originales en `E:\FlipStudio\academia\capturas`.
- Al capturar salieron fallos de la app, arreglados en `flip/subtitulos` (lista en `release-notes/0.30.0.md` ›
  Arreglos). El último (caja de selección de una Escala por expresión) está en la compilación siguiente a la nf5.
- **Trampa nueva:** `anchorShift` solo se aplicaba si la capa tenía claves de anclaje (`FrameCompositor`
  `layoutRectForClip`, `TransformLayer`, y `restW/restH` de `PreviewController`): todo lo que mueva el tamaño
  sin claves (una expresión) tiene que pasar por esos tres.
- **Trampa nueva:** el panel General de un clip de audio muestra la ruta con el usuario de Windows: no capturarlo.
- **Trampa nueva:** las opciones de un menú contextual de QML salen donde está el mouse real de Jorge, y un clic
  simulado justo después de cargar un modelo puede caer en otro control: capturar antes de cada clic.

### Cursos de nulos y formas (2026-11-04, tarde) — **detalle en `docs/tutorial-nulos-formas-ae.md`**
- Controles de expresión, látigo a efectos, renombrar efectos, expresión activa, buscar propiedades; formas y pluma
  como AE (polígono con rueda, Alt+clic, guiones en px, menú del trazado, Ctrl+T, formas desde texto/SVG, combinar);
  `.ai` como PDF. Visto en ventana en la r3 (run 41874630576). **No publicar** hasta que Jorge diga.
- **Siguiente:** Academia de la web (`docs/plan-academia.md`).
- **Trampa nueva:** `AppController.cpp` no ve las cabeceras de Skia (compila también en las pruebas sin ellas): lo
  que necesite Skia va en `src/engine` con una función sin tipos de Skia (`text::characterOutlines`).
- **Trampa nueva:** al valor que muestra una fila (`propertyValueAt`) hay que darle la hora en `expressionContext()`:
  sin ella, una expresión que lee otra capa la lee en su inicio.
- **Trampa nueva:** el doble clic simulado le llega a un `AbstractButton` como dos clics: medir el tiempo entre clics.

### 0.29.0 PUBLICADA (2026-11-01) — tercios inferiores fáciles y animación a mano como AE — **detalle en `docs/plan-0.29.md`**
- PRs #49 y #50 (`flip/v0.29-tutorial` → `main`), tag `v0.29.0`, release (run 41288201475); copia en `versiones\FlipStudio-0.29.0`;
  MSIX `msstore.yml` run 41294173565 → `tienda\FlipStudio-Store\paquete-0.29.0`. Notas de la Store: «Notas para la Store
  (0.29.0, combinadas)» (la 0.28.0 no se subió; cubren 0.27 + 0.28 + 0.29). Novedades en la web.
- **Jorge subió el MSIX de la 0.29.0 a la Store (2026-11-01).** Falta: cuando la aprueben, TXT `version` = 0.29.0.
- **Stock (2026-11-01):** 37 tercios `llt-*`, `llt2-*`, `llt3-*` con `minAppVersion` 0.29.0, en 13 idiomas (1531 en vivo);
  antes, extras `fonts.basic` 1.1.0 y `fonts.extra` 1.2.0. Subido con `publish.py` + `publish_delta.py` + `apply_delta.sh`.
- Pruebas: 17 proyectos en `pruebas\proyectos-029c` (con el mouse y por MCP con `pruebas\mcp029un029.py`).
- **Trampa nueva:** en el lienzo, cada caja bajo el puntero recibía el toque y ganaba la de abajo (un sólido de cuadro
  completo se tragaba los clics del tercio). Ahora solo responde la capa de arriba (`clipAtCanvasPoint`) y el arrastre
  lo toma la caja de arriba en z y lo entrega a la de arriba en el punto (`TransformOverlay.handleFor`).
- **Trampa nueva:** en un `Popup`/diálogo no se puede llamar `exit` (ni `enter`) a una propiedad: son sus transiciones.
- **Trampa nueva:** el arrastre que decide con un `HoverHandler` no sirve para cajas tapadas por la elegida (z 900):
  el «hover» no les llega. Decidir en el momento de apretar.
- **Trampa nueva:** el catálogo MCP tiene un presupuesto de tamaño (`catalogOpsIncludeWhen`, ahora < 21700): al añadir
  herramientas, subirlo.


### Editor web congelado: auditoría y 30 proyectos de prueba (2026-11-01) — **detalle en `docs/plan-web-auditoria.md`**
- Jorge: el editor web ya no recibe novedades (todo lo nuevo va a la app de escritorio); solo se arregla lo que no
  funciona. **No añadir avisos ni funciones nuevas en la web.** Portada de la web (3 botones, aviso) y guía, desplegadas.
- `flipstudio-app` rama `web/auditoria` (une todo lo anterior) **desplegada** el 2026-11-01: arreglos de la auditoría y
  de 15 proyectos en navegador + 15 en celular (stickers animados que colgaban la exportación, MP4 fragmentado a 0:00,
  miniaturas, velocidad que dejaba hueco, pista principal del celular, ProRes sin aviso…).
- App de escritorio: rama `flip/aviso-web` (tooltip de «Editar en línea» en Inicio), **sin compilar**: va en la próxima.
- **Trampas:** en pruebas con chrome-devtools, `upload_file` a un `<input>` revelado salta el selector del sistema y
  esos archivos no se reabren en Chrome (es normal; en el celular sí, van con el proyecto); tocar código con el
  servidor de Vite abierto recarga la página y se pierden los archivos subidos así; lottie-web con datos en línea ya
  está cargado al volver de `loadAnimation` (no esperar solo `DOMLoaded`) y con `container` dibuja en su propio lienzo.

### 0.28.0 PUBLICADA (2026-10-31) — formas como After Effects — **detalle en `docs/plan-0.28.md`**
- PR #48 (`flip/v0.28` → `main`), tag `v0.28.0`, release (run 41168622684); copia en `versiones\FlipStudio-0.28.0`
  (hashes comprobados); novedades en la web (`flipstudio-web` desplegado). MSIX: `msstore.yml` run 41168647394 →
  `tienda\FlipStudio-Store\paquete-0.28.0`. Notas de la Store: «Notas para la Store (0.28.0)» (cubren 0.27 + 0.28).
- **Falta (Jorge):** subir el MSIX con esas notas y TXT `version` = 0.28.0.
- **Stock subido (2026-10-31):** 104 piezas nuevas del Kit de YouTube (tanda h, pack 6, sección nueva «Lower Thirds»
  con los 12 tercios de 10834571.mp4), 1494 plantillas en vivo, 13 idiomas. Servidor `flipstudio-api` rama
  `stock-ytkit` desplegado (sección `lowerthirds`). Extra «Más fuentes» 1.1.0 (Anybody Expanded) publicado.
- Auditoría antes de publicar (commit e76b0 y siguientes): Supr/Esc/Ctrl+D/Ctrl+G sobre la parte elegida (los atajos
  de la app llegaban antes y Supr borraba la capa entera), ids al duplicar grupos, claves de partes al cortar, candado.
- **Trampa nueva:** en un `Menu`/`Popup` de QML no se puede declarar `property int clip` («Cannot override FINAL
  property»: la app no arranca y qmlcachegen no lo ve). Siempre abrir el portable en ventana tras tocar QML.
- **Trampa nueva:** los atajos de la app (`Shortcut` con `Qt.ApplicationShortcut`) llegan antes que cualquier
  `Keys.onPressed`; lo que deba ganarles va en `Main.qml` `dispatchAction` o con `Keys.onShortcutOverride`.


### 0.26.0 PUBLICADA (2026-10-30) — herramientas de After Effects — **detalle en `docs/plan-0.26.md`**
- PR #45 (`flip/v0.26.0` → `main`), tag `v0.26.0`, release (run 41017667559); copia en `versiones\FlipStudio-0.26.0`
  (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 41017695226 →
  `tienda\FlipStudio-Store\paquete-0.26.0`. Notas de la Store: «Notas para la Store (0.26.0)» en `docs/store-listing.md`.
- Emparentar, nulo, desenfoque de movimiento, mates, luces 3D, estilos de capa, pluma en vivo, Curvas, Squash &
  Stretch, Motion Tools, expresiones, espacios de trabajo, barra de herramientas, Preferencias por páginas, Stock › VFX.
- **Falta (Jorge):** subir el MSIX con sus notas y TXT `version` = 0.26.0. VFX en pausa hasta que Jorge lo retome.

### 0.25.0 PUBLICADA (2026-10-27) — fotogramas clave como After Effects, también en el audio — **detalle en `docs/plan-0.25.md`**
- PR #43 (`flip/v0.24.1` → `main`), tag `v0.25.0`, release (run 40597325078); copia en `versiones\FlipStudio-0.25.0`
  (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 40597370911 → `tienda\FlipStudio-Store\paquete-0.25.0`.
  Notas de la Store: «Notas para la Store (0.25.0)» en `docs/store-listing.md`.
- Filas Anclaje/Posición/Rotación/Escala/Opacidad con cronómetro, valores en azul y ◀◆▶; escala en dos valores con
  cadena; curvas en el lugar de las filas; trazo del movimiento con tiradores; línea de tiempo en fotogramas con el
  cabezal pegado a fotogramas y claves; cuadrícula 3×3 del anclaje; Sólidos; Volumen y Panorama en el audio.
  **Probado en ventana** (Jorge confirmó centro con Alt, restablecer anclaje, tiradores y el resto: «probado»).
- **Falta (Jorge):** subir el MSIX con las notas que correspondan y TXT `version`.
- **Trampas nuevas:** en `KeyframeGraph.qml` la propiedad `clip` son los datos del clip: nunca `clip: true`
  (qmlcachegen: «Property value set multiple times»); un `Loader` con alto fijo deja el gráfico en cero; el redondeo
  a fotogramas va solo en `snapKeyTime` (en `snapTime` rompía el imán de los clips).

### 0.24.0 PUBLICADA (2026-10-27) — efectos de texto solo en las letras elegidas, fotogramas clave por pista — **detalle en `docs/plan-0.24.md`**
- PR #41 (`flip/v0.24-tramos` → `main`), tag `v0.24.0`, release (run 40486664910); copia en `versiones\FlipStudio-0.24.0`
  (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 40486705115 → `tienda\FlipStudio-Store\paquete-0.24.0`.
  Notas de la Store: «Notas para la Store (0.24.0)» (+ las de la 0.23.0 si no se subió). Editor web (`web/v0221-texto`) desplegado.
- DeepSeek empezó (tramos con su pila de capas); Claude revisó, arregló y terminó. **Probado en ventana** (portables
  `pruebas\FlipStudio-0.24-final`, `-b`, `-c`): letras elegidas, Letras seleccionadas, Buscar y reemplazar, filas de
  claves con el rombo, editor de curvas bajo su pista, interruptores enteros, Cancelar de Texto avanzado.
- **Falta (Jorge):** subir el MSIX (con las notas que correspondan según lo aprobado) y TXT `version`.
- **Trampas nuevas:** un `Switch` con `clip: true` y ancho fijo pierde su extremo derecho por el `leftPadding` del
  estilo Basic (`padding: 0`); `beginEditSession` con una sesión abierta la cierra primero (si no, Cancelar deshacía
  todo lo anterior); en QML, leer todo lo que hace falta **antes** de la primera edición (los delegados se rehacen y
  las propiedades quedan `undefined`); `mcp_e2e.py` `sleep` va en **segundos**.

### 0.23.0 PUBLICADA (2026-10-26) — Texto avanzado como Filmora, panel izquierdo en árbol — **detalle en `docs/plan-0.23.md`**
- PR #39 (`flip/v0.22.1` → `main`), tag `v0.23.0`, release (run 40295017830); copia en `versiones\FlipStudio-0.23.0`
  (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 40295076591 → `tienda\FlipStudio-Store\paquete-0.23.0`.
  Notas de la Store: «Notas para la Store (0.23.0)» y, si la 0.22.0 nunca se subió, las «combinadas» (861/1500).
- DeepSeek empezó (plan y árbol); Claude revisó, arregló y terminó. **Probado en ventana** (portables
  `pruebas\FlipStudio-0.23-prueba*`): árbol en Efectos/Títulos/Stock (Jorge también), Texto avanzado con B+U+color
  sobre letras elegidas, escribir en vivo, mover/maximizar, Aplicar y Cancelar.
- **Falta (Jorge):** subir el MSIX (0.22.0 o directamente 0.23.0 con las notas combinadas) cuando aprueben la 0.21.0,
  y TXT `version`. Mirar a ojo que los colores por letra se vean en la vista previa grande.
- **Web (`flipstudio-app` `web/v0221-texto`, SIN desplegar):** árbol y tramos (con fuente/subrayado conservados);
  falta la ventana de Texto avanzado de la web.
- **Trampas nuevas:** todo QML nuevo va en `qt_add_qml_module` de `CMakeLists.txt` (si no, lupdate del CI no lo ve y la
  app no lo carga); `qFuzzyCompare` no existe en QML; `layoutKey` tiene que contar todo lo que cambia el trazado
  (los tramos no estaban y no se veían); los catálogos se regeneran con el artefacto `i18n-regenerated` del run de
  Windows que falla en Traducciones; `tools/e2e/drag.ps1` y `type.ps1` para elegir letras y escribir en pruebas.

### 0.22.0 PUBLICADA (2026-10-24) — texto renovado, fotogramas clave como After Effects, Stock en cada panel — **detalle en `docs/plan-0.22.md` y `docs/auditoria-texto.md` (sección I)**
- PR #38 (`flip/v0.22.0` → `main`), tag `v0.22.0`, release (run 40140992912); copia en `versiones\FlipStudio-0.22.0`
  (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 40145802386 → `tienda\FlipStudio-Store\paquete-0.22.0`.
  Notas de la Store: «Notas para la Store (0.22.0)» (1248/1500). Editor web (`web/v022`, une `web/v0221-texto`) desplegado.
- Auditoría de texto D1–D14 corregida y **todo probado en ventana** (portables `pruebas\FlipStudio-0.22.1`, `-b`, `-c`).
  Funciones nuevas: efectos/LUT/Ajustar en textos, tachado, justificar, espacio entre palabras, tamaño con decimales,
  círculo, deformar por esquinas, editor de animaciones propias, Giro continuo y Resplandor que late, buscadores,
  aplicar/pegar estilo, copiar/pegar claves, VTT/ASS, aviso de fuentes.
- **Fallo viejo arreglado:** un texto con relleno de imagen dejaba el video verde en ventana (Skia dejaba samplers
  atados; `SkiaRuntime::restoreGlState`). Venía de antes (también en la 0.21.0).
- **Falta (Jorge):** subir el MSIX de la 0.22.0 a Partner Center cuando aprueben la 0.21.0, y después TXT `version`.
- Siguiente: `docs/plan-0.23.md` (colorear letras sueltas dentro de un texto, como CapCut).
- **Trampa:** los menús de clic derecho y los desplegables no se abren con clics simulados si la ventana está de
  fondo: `py tools/e2e/ctxclick.py <pid> x y` (avisa a la ventana que está activa; no toca el mouse). El menú sale
  donde está el ratón real de Jorge.
- **Trampa:** `type_text` no confirma un campo numérico: hace falta otro clic en otro campo o la tecla Enter
  (WM_KEYDOWN 0x0D) para que se guarde.

### 0.21.0 PUBLICADA (2026-10-23) — Efectos › Tendencias — **detalle y trampas en `docs/plan-efectos-tendencias.md`**
- PR #37 (`flip/efectos-tendencias` → `main`), tag `v0.21.0`, release (run 40052598335); copia en
  `versiones\FlipStudio-0.21.0` (hashes comprobados); novedades en la web. MSIX: `msstore.yml` run 40057246669 →
  `tienda\FlipStudio-Store\paquete-0.21.0`. Notas de la Store: «Notas para la Store (0.21.0)».
- 364 efectos GPU propios + 9 voces (`tools/effects_trends`), en Efectos › Tendencias y Stock (tipo `effect`).
  Servidor `flipstudio-api` rama `stock-efectos` y contenido (`publicar\efectos` + `i18n`) **desplegados**.
- **Lo que pide cuenta será premium más adelante (Jorge):** Títulos/Efectos › Tendencias se ven con sesión; las
  animaciones de tendencia se ven con una **llamita naranja** y al elegirlas sin sesión piden la cuenta
  (`SignInRequiredDialog` `reason: "trends"`; web `useTrendsGate`).
- **Trampa:** el servidor oculta a una app vieja lo que tiene `minAppVersion` mayor (cabecera `X-Cutwire-App`) en
  Todo, inicio y novedades: así la 0.20 no ve los efectos `.driftfx` que no sabe instalar.
- **Trampa:** `tools/e2e/shot.ps1` y `click.ps1` llevan `-TargetPid` (obligatorio). Con un nombre equivocado
  (`-ProcessId`) lo ignoraban y actuaban sobre la ventana del frente: una vez hicieron clic en otra app de Jorge.
- **Jorge mandó la 0.21.0 a certificación (2026-10-24)**; la 0.20.1 ya estaba aprobada. Falta: cuando la aprueben,
  TXT `version` = 0.21.0.
- **Siguiente (rama `flip/v0.21.1`):** medios ocultos de la web también ocultos en Medios (`webHidden`); build de CI
  run 40062431397, **falta probarlo en ventana** con un `.flip` de la web que tenga un recorte de persona.

### Editor web en el celular como CapCut, etapa 7 (2026-10-23, desplegado, `flipstudio-app` `web/movil-capcut`)
- Capturas de Jorge en `Downloads\capcut movil\1…24.png`; detalle en `docs/plan-movil.md` › Etapa 7. Barras en el
  orden de CapCut, paneles de una fila (`TouchPanels.tsx`), Recortar a pantalla completa (`TouchCrop.tsx`),
  Sustituir, Superposición ⇄ Pista principal, Ritmos, Subtítulos y Seguimiento. Simulación:
  `scripts/check-phone-bar.mjs` y `check-phone-actions.mjs` (con `FLIP_BASE=` contra la web publicada).
- **Trampa:** en `flipstudio-app` los tipos se revisan con `npx tsc -b`; `tsc -p .` no revisa nada.


### 0.20.1 PUBLICADA (2026-10-22, noche) — la galería de Texto › Animación vacía en la 0.20.0
- La 0.20.0 la **aprobó la Store** con Texto › Animación mostrando solo «Ninguno» (`TextAnimPresetTile` era un
  `Column` y la estrella de favorito anclada lo apagaba). PR #35, tag `v0.20.1`, release (run 39852585099), copia en
  `versiones\FlipStudio-0.20.1` (hashes comprobados), novedades en la web. Además: pestañas subrayadas y chips
  desplazables (`AnimSlotTabs`, `ChipScroller`), textos de muestra que caben. Probada en ventana (capturas).
- **MSIX: `msstore.yml` run 39857949348** — si la máquina se apagó antes de bajarlo:
  `gh run download 39857949348 -R bajoelabrigo/Flip` a `tienda\FlipStudio-Store\paquete-0.20.1`.
- **Aprobada en la Store (Jorge, 2026-10-24).** Su lugar lo toma la 0.21.0
  (no 0.20.0).
- **Web (`flipstudio-app` `web/animaciones`, desplegada):** unida con `web/v019` (se había perdido al desplegar),
  galería de los textos con estilo del escritorio (`DeskAnimPage`), «Recuperar archivos» arreglado, en el celular
  «Animaciones» de un texto abre las de letras.

### 0.20.0 PUBLICADA (2026-10-22) — animaciones como Filmora — **detalle y trampas en `docs/plan-animaciones.md`**
- PR #32 (`flip/animaciones` → `main`), tag `v0.20.0`, release (run 39819994016) con instalador, portable y `SHA256SUMS`; copia en `versiones\FlipStudio-0.20.0` (hashes comprobados); MSIX: run 39826305469; novedades en la web. Texto: giro 3D, cursor de glifo, partículas y **302**
  animaciones nuevas (216 Entrada, 86 Salida) en chips como Filmora (`tools/text_animations`). Clip: Video ›
  Animación con **49 Entrada, 55 Salida y 62 Combinado** (`tools/clip_animations/build.py`). Nombres en 12 idiomas.
- Revisadas en hojas renderizadas con la app (`pruebas\animaciones-texto`, `pruebas\animaciones-clip`) y el panel
  probado en ventana. Editor web igual (`flipstudio-app` `web/animaciones`, desplegado). Notas de la Store en
  `docs/store-listing.md` («Notas para la Store (0.20.0)»).
- **Barra de abajo del celular (iPhone instalado):** era `black-translucent`; con `black` queda abajo. Jorge lo
  confirmó tras borrar y volver a agregar el ícono.
- **Falta (Jorge):** cuando aprueben la 0.19.0, mandar la 0.20.0 (MSIX en `tienda\FlipStudio-Store\paquete-0.20.0`)
  y después TXT `version` = 0.20.0.

### 0.19.0 PUBLICADA (2026-10-22) — seguimiento como CapCut, Tendencias, textos 100 % editables — **detalle en `docs/plan-0.19.md`**
- PR #29 (`flip/v0.19.0` → `main`), tag `v0.19.0`, release (run 39723353011) con instalador, portable y `SHA256SUMS`;
  copia en `versiones\FlipStudio-0.19.0` (hashes comprobados). MSIX: `msstore.yml` run 39730527975 →
  `tienda\FlipStudio-Store\paquete-0.19.0`. Novedades en la web (`flipstudio-web` `49b3d`, desplegado). Extra
  `seguimiento.objetos` 1.0.0 publicado (paquete y después índice). Notas de la Store en `docs/store-listing.md`
  («Notas para la Store (0.19.0)»).
- **Jorge (2026-10-22):** la 0.18.3 ya fue aprobada y **mandó la 0.19.0 a certificación**. Falta: cuando la
  aprueben, TXT `version` = 0.19.0.
- **Trampa:** `lupdate` va con `-disable-heuristic sametext -disable-heuristic similartext` (también en `LUPDATE_OPTIONS`
  de CMake): las heurísticas dejaban traducciones adivinadas sin terminar (es_CO mostraba 148 textos mal).

### Editor web en el celular, etapa 6: herramientas como CapCut (2026-10-22, desplegado, `flipstudio-app` `web/v019` `e4ac1`)
- ◇+ / ◇− de fotogramas clave (el rombo del cabezal en rojo), Curvas (17 + propia), Máscara en una fila con anclaje y
  difuminado en la vista previa, Transformar (Reflejar, Girar, Avanzadas con reglas), Animaciones con tarjetas,
  Recortar propio, Audio › Del teléfono. Detalle, arreglos de la simulación y trampas en `docs/plan-movil.md` › Etapa 6.
- Simulación de un celular: `node scripts/check-phone.mjs <carpeta> <puerto> <pasos>` (con `FLIP_BASE=…` contra la web).
- Las curvas son solo de la web por ahora: en el escritorio llegan como asas Bézier (se ven igual, no hay galería).

### 0.18.3 PUBLICADA (2026-10-20) — actualizar sin vueltas, espacio en vivo al mover clips, idiomas, icono de macOS
- PR #28 (`flip/macos` → `main`), tag `v0.18.3`, release (run 39474015359) con instalador, portable y `SHA256SUMS`;
  copia en `versiones\FlipStudio-0.18.3` (hashes comprobados). MSIX: `msstore.yml` run 39481238504 →
  `tienda\FlipStudio-Store\paquete-0.18.3`. Novedades en la web. Notas de la Store en `docs/store-listing.md`
  («Notas para la Store (0.18.3)», 358/1500).
- **Aprobada en la Store (Jorge, 2026-10-22).**
- **Trampa:** Partner Center da «Tienes que corregir todos los errores de validación del paquete» si se sube el
  instalador `.exe` de `versiones\`: la Store solo acepta el `.msix` de `tienda\FlipStudio-Store\paquete-<versión>\`.
- Probado en ventana: el espacio que se abre en vivo al arrastrar (`moveRoomPreview`). «Actualizar» con una
  actualización real se prueba con la versión siguiente (el cambio vive en la 0.18.3).
- **Trampa:** el `.icns` hecho con Pillow no trae `icp4` (16 px) e `iconutil` falla en la prueba de macOS: escribirlo
  a mano con todos los tipos (icp4…ic14) en PNG.
- macOS: el `.dmg` sigue sin probar en un Mac (y sin firma de Apple hasta el anuncio).

### Editor web en celulares y tabletas, como CapCut (2026-10-21, etapa 1 desplegada)
- Pedido de Jorge tras probarlo en su iPad. Plan, estado y trampas en `docs/plan-movil.md` (rama `web/movil` de
  `flipstudio-app`). Diseño táctil = mismo `Editor` con `TouchTimeline` + barra de abajo + hoja con los paneles.
- **Trampa:** en iOS un `:hover` que muestra algo (estrella, «+») se come el primer toque: lo que sale al pasar el
  mouse va siempre visible bajo `@media (hover: none)`.

### Página de inicio con videos (2026-10-21, desplegada, `flipstudio-web` `4a84b`)
- Recorrido: «Plantillas de Stock» = plantilla vertical «Nueva colección» con las dos modelos de traje; «IA en tu
  PC» = antes/después del retoque + parapente de 120 fps a velocidad real y en cámara lenta. Fondos con video detrás
  de «El mismo editor…» (robots), «Herramientas de editor profesional…» (fotógrafa) y «Empieza a editar hoy» (aviones).
- Todo renderizado con la app sin ventana; scripts y fuentes en `pruebas\web-videos` (`plantilla.py` rellena el
  `project.json` del paquete y lo carga con `load_project`; `retoque.py`, `lenta.py`, `enc.sh` para la web).

### Editor web, tarde del 2026-10-20: IA en el navegador y barra derecha igual al escritorio (desplegado)
- Detalle, modelos del VPS y lo que falta en `docs/paridad-web.md` › «Tarde del 2026-10-20». Rama `web/paridad-1`
  `b23bf` (unió `web/ia-rostro`, `ia-cuerpo`, `ia-rife`, `ia-sam`, `ia-mejorar` y `pistas-inspector`).
- **Trampa:** ORT Web con WebGPU calcula mal la capa de 15 canales de RIFE: usar `rife_v4.25_web.onnx`.

### 0.18.2 PUBLICADA (2026-10-19) — actualizar funciona otra vez, rellenar pantalla, «+» en Medios, logo nuevo
- PR #27 → `main`, tag `v0.18.2`, release con instalador, portable y `SHA256SUMS`; copia en
  `versiones\FlipStudio-0.18.2` (hashes comprobados). MSIX (run 39321601743) en
  `tienda\FlipStudio-Store\paquete-0.18.2\FlipStudio-0.18.2.0-x64.msix`. Novedades en la web. Logos de la Store en
  `tienda\FlipStudio-Store\logo-nuevo-2026-10-19`.
- **Jorge (2026-10-20):** la 0.18.2 ya está en la Store y en el TXT `version`; probó el arrastre «tipo tetris», el
  hover, mover con cerrar huecos y quitar imperfecciones, y escuchó la música de `por-escuchar`. Todo eso, cerrado.
- **macOS** en la rama `flip/macos` (sin firma de Apple hasta el anuncio; luego Apple Developer $99). **Primer
  `.dmg` compilado (run 39325198092, arm64)** en `pruebas\mac-0.18.2` (se llama `0.0.0-<commit>` porque no salió de un
  tag); falta probarlo en un Mac. El icono de macOS (`resources/macos/Drift.icon`) sigue con el logo viejo.
- Editor web (rama `web/paridad-1` de `flipstudio-app`, desplegado): seguir `docs/paridad-web.md`.
- **Editor web, tanda del 2026-10-19 (todo desplegado, rama `web/paridad-1`):** plantillas de efectos (siguen la
  música, Intensidad/Caída/Ritmo), «Ajustar los cortes al ritmo», 31 efectos de audio, Escenas, favoritos en la
  cuenta, contadores, antes y después, **todos los tipos de Stock** (looks, transiciones `.driftfx`, formas, estilos
  y animaciones de texto), exportar Video/Audio/GIF, varias pistas, normalizar −14 LUFS, quitar silencios, curvas de
  velocidad, y el `.flip` llevando efectos, transiciones, audio, contadores y plantillas en los dos sentidos (probado
  con la 0.18.2). Qué falta, en `docs/paridad-web.md`.
- **Jorge mandó la 0.18.2 a certificación (2026-10-19).**
- **Editor web, noche del 2026-10-20 (desplegado, rama `web/paridad-1`):** todo lo que no necesita IA (los efectos y
  transiciones del escritorio, cámara, curvas, guías, proxies, estabilizar, multicámara, plantillas propias, menú y
  atajos completos, tema claro, Ajustes) y **los 16 idiomas** (`src/i18n`, `t()`/`N_()`, extractor
  `scripts/i18n-extract.mjs`). Detalle y diferencias en `docs/paridad-web.md` › «Noche del 2026-10-20».
- **Próxima versión del escritorio (en la rama `flip/macos`, sin compilar todavía):**
  - Actualizar sin vueltas (pedido de Jorge, 2026-10-19): al terminar la descarga se abre solo «Actualización
    lista» con «Reiniciar e instalar», aunque esté marcada la casilla de instalar al cerrar
    (`UpdateChecker::finishStage` emite siempre `installReady`). Antes, con la casilla (marcada por defecto), no
    avisaba y había que volver al botón de arriba. **Probarlo en ventana** con una actualización real.
  - Las transiciones de Stock muestran en inglés 22 nombres de parámetros («Cells», «Tiles», «Folds»…): faltan en
    `drift_es.ts`. La web ya los traduce (`flipstudio-app/src/transitions/stockParamLabels.ts`): copiar de ahí.
  - Lo de «Reiniciar» que volvía al inicio ya está arreglado en la 0.18.2 (`window.quitApp()`), pero solo funciona
    **desde** la 0.18.2: quien actualiza desde 0.17–0.18.1 corre el código viejo. Para esos: cerrar con la X de la
    pantalla de inicio (o Archivo › Salir) y el instalador arranca solo.

### 0.18.1 PUBLICADA (2026-10-19) — arreglos del control de calidad de la 0.18 — **detalle en `docs/plan-0.18.1.md`**
- Control de calidad por MCP sin ventana (`tools/e2e/qa018/`, se corre en `pruebas\qa018`): 15 formatos, los 78 efectos
  y 40 transiciones, cada códec, texto, audio, subtítulos e IA. Arreglos: **Pintura al óleo** (shader con `flat`,
  palabra reservada de GLSL: no compilaba desde Drift), **DNxHR** (perfil `dnxhr_hq`/`dnxhr_hqx`), **Texto › Efectos**
  traducido (67 textos × 12 idiomas) y con «°» bien, y MCP `freeze_frame`/`import_media`.
- PR #26 → `main`, tag `v0.18.1`, release (run 39195704624); copia en `versiones\FlipStudio-0.18.1` (hashes
  comprobados); novedades en la web. MSIX: `msstore.yml` run 39199587252 → `tienda\FlipStudio-Store\paquete-0.18.1`.
- **IMPORTANTE — NO SUBIR la 0.18.1 (Jorge, 2026-10-19):** ni MSIX a Partner Center ni TXT `version` = 0.18.1. El
  botón «Actualizar a …» no actualiza desde la 0.17: `Main.qml` respondía a `Updates.quitRequested` con
  `window.close()`, que desde la 0.17 es la X del editor y vuelve al inicio. **Arreglado en la rama `flip/v0.18.2`**
  (`window.quitApp()`, sin compilar). Va en la próxima versión, junto con el editor web. Quien actualice desde
  0.17–0.18.1 tiene que cerrar con la X en la pantalla de inicio (o Archivo › Salir) para que arranque el instalador.
  Detalle en `docs/plan-0.18.1.md` › «Después de publicar».
- **Siguiente (2026-10-19), en la rama `flip/v0.18.2`:** el arreglo de actualizar (ya hecho) + editor web igual al
  escritorio, plan en `docs/paridad-web.md` (empieza por tema, menú, `.flip`, cuenta y Stock).
- **Trampas nuevas:**
  - `QLatin1String` sobre un `const char*` con «°» (UTF-8) da «Â°»: usar `QString::fromUtf8`.
  - `lupdate` no extrae un texto que va dentro de una función llamada `tr(...)` que no es la de Qt, ni uno que llega
    en una variable: marcarlo con `QT_TRANSLATE_NOOP("Contexto", "...")` en el contexto que usa `translate()`.
  - Exportar recuerda los últimos ajustes (códec, audio, escala) entre sesiones, también por MCP: pasar `video`,
    `audio` y `scale` explícitos en las pruebas (FLAC en `.webm`/`.mov` da «Could not write the file header»).
  - Un efecto cuyo shader no compila se salta **sin avisar**: para encontrarlos, comparar píxeles con y sin el efecto
    (`qa_render.py`).

### 2026-10-19: paridad del editor web, etapa 1 (rama `web/paridad-1` de `flipstudio-app`)
Pedido de Jorge: que el editor web quede lo más parecido posible al escritorio; plan en `docs/paridad-web.md`
(y ese archivo dice qué falta por etapa). **Etapa 1 hecha y desplegada** en `getflipstudio.com/editor/`:
- **Tema turquesa por defecto**, con los siete colores del escritorio (antes la web tenía seis y el ámbar fijo), y
  la banda de «Crear proyecto» toma los colores del tema.
- **Menú arriba** (`components/MenuBar.tsx`): Archivo, Editar, Herramientas, Ver, Avanzado y Ayuda, con los atajos
  del escritorio a la derecha; Ver lleva el color de la interfaz y Ayuda abre **Atajos de teclado**.
- **Fila de categorías** sobre el panel de recursos (Medios, Títulos, Audio, Stickers, Efectos, Transiciones), con
  la última pestaña recordada por categoría.
- **`.flip`:** abre `.flip` y `.drift` (documento + tabla de medios + blobs incrustados, que se guardan con el
  proyecto en `SavedMedia.blob`) y guarda `.flip`.
- **Trampa gorda, arreglada:** abrir un proyecto **nunca funcionó** en la web. `sha256` hacía `instanceof
  SharedArrayBuffer` sin comprobar que exista (en una página sin aislamiento entre orígenes lanza `ReferenceError`),
  y el lector de zstd usaba una API que `zstd-codec` no tiene (`ZstdCodec.run`), con un `.d.ts` inventado. Además su
  wasm necesita `SharedArrayBuffer`, así que se pasó a **`fzstd`** (zstd en JavaScript puro; la web solo descomprime).
  Los blobs con `codec: "zstd"` se descomprimen y su digest se comprueba después, como en `ProjectBundle.cpp`.
- Comprobado en el navegador (Playwright) con `Downloads\prueba.flip`, y `tsc`, `vite build`, 99 pruebas y `oxlint`
  igual que antes (30 avisos y el error viejo). Falta de la etapa 1: categorías Stock/Filtros/Plantillas (cuando
  existan en la web), la rueda entre categorías y traducir la web.

### 0.18.0 PUBLICADA (2026-10-18) — cámara lenta suave con IA, fotos variadas, contadores — **detalle en `docs/plan-0.18.md`**
- PR #25 → `main`, tag `v0.18.0`, release (run 39178642565) con instalador, portable y `SHA256SUMS`; copia en
  `versiones\FlipStudio-0.18.0` (hashes comprobados). MSIX (run 39178670318) en
  `tienda\FlipStudio-Store\paquete-0.18.0\FlipStudio-0.18.0.0-x64.msix`. Novedades en la web. Stock: los 15 contadores
  nuevos subidos (delta de 35 MB, comprobado byte a byte). Editor web: pestaña Voz (Kokoro + eSpeak NG) desplegada.
- **Falta (Jorge):** TXT `version` = 0.18.0, subir el MSIX con las notas **combinadas 0.17 + 0.18** de `docs/store-listing.md` (la 0.17 no se subió) y probar
  el arrastre «tipo tetris» (el arrastre simulado no mueve clips).
- **Trampas nuevas:** el contador de la 0.17 no contaba en vista previa ni exportación (se dibuja por
  `FrameCompositor::fillTextLayer`, no por `makeTextPainter(clip, …)`); y `apply_delta.sh` se corta en su resumen final
  (`python3` del heredoc) y deja `flipstudio-templates.old`: borrarla a mano después de comprobar.
- Contadores de Stock con el contador del motor (`counterSeconds`), fotos variadas en las miniaturas de Efectos,
  Plantillas de efectos, Transiciones y LUTs, antes y después en Efectos, cámara lenta suave con RIFE, foto de
  «Imperfecciones» y voz con IA del editor web.

### 0.17.0 PUBLICADA (2026-10-18) — IA en tu computadora, inicio como Filmora, CapCut — **detalle en `docs/plan-0.17.md`**
- Transición con IA (RIFE, extra `transiciones.ia`), texto con IA (MiniLM, extra `texto.ia`), quitar imperfecciones
  (`effects/face_blemish`), marca «IA» con «?», tema turquesa predeterminado e inicio como Filmora, la X vuelve al
  inicio, fila de categorías completa, hover en plantillas/Stock y antes/después de los LUT, contadores animados,
  congelar y mover con cerrar huecos como CapCut, traducciones de 11 idiomas. Notas en `release-notes/0.17.0.md` y
  `docs/store-listing.md`. Probado en ventana (lista en el plan); el hover y mover con cerrar huecos los prueba Jorge.
- Extras subidos primero al release `packages` y después el índice a la web, con las novedades.
- **Publicada:** PR #24 → `main`, tag `v0.17.0`, release (run 39144814597) con instalador, portable y `SHA256SUMS`;
  copia en `versiones\FlipStudio-0.17.0` (hashes comprobados). MSIX (run 39144852574) en
  `tienda\FlipStudio-Store\paquete-0.17.0\FlipStudio-0.17.0.0-x64.msix`.
- **Falta (Jorge):** TXT `version` = 0.17.0, subir el MSIX con las notas de `docs/store-listing.md`, escuchar las pistas
  de `tienda\musica\por-escuchar` y probar el hover, mover con cerrar huecos y quitar imperfecciones.
- **Trampa nueva:** `mcp_e2e.py --attach` se conecta al editor que tenga el puente MCP abierto, que puede ser el de
  Jorge. Con dos editores abiertos, solo clics y capturas por pid.
- Ese archivo dice qué está hecho, qué falta, dónde va cada cosa y cómo seguir, para continuar con cualquier
  asistente (Jorge, 2026-10-18: «anota todo por si se me acaba la suscripción»). **Siempre así:** cada versión
  lleva su `docs/plan-<versión>.md` al día y el trabajo a medias se sube a la rama a menudo.

Las versiones 0.16.0 y 0.15.0 (menú como Filmora/CapCut y Stock para creadores) están contadas enteras en
`docs/historia.md`, con sus trampas; lo de arriba es lo vigente.

### 0.14.0 PUBLICADA (2026-10-17) — Stock completo: tienda, tipos nuevos y uso más rápido
- Rama `flip/v0.14.0` → **PR #20** → `main`; **tag `v0.14.0`**. Notas en `release-notes/0.14.0.md`, CHANGELOG (con
  0.12.0 y 0.13.0 recuperados) y notas de la Store en `docs/store-listing.md` (1.069/1.500 caracteres, es y en).
- **Release `v0.14.0` publicado (2026-10-17 01:38 UTC, run 38986650585)**: instalador, portable y `SHA256SUMS`;
  copia en `versiones\FlipStudio-0.14.0`. **MSIX** en
  `tienda\FlipStudio-Store\paquete-0.14.0\FlipStudio-0.14.0.0-x64.msix` (run 38986680013). Novedades de la web
  desplegadas (`flipstudio-web` commit `2a296`).
- **Jorge (2026-10-16):** TXT `version` = 0.14.0 (comprobado en DNS) y MSIX subido a Partner Center con las notas de
  la Store. Falta que la certifiquen.
- **Probado antes de publicar:** dos ensayos de `build.yml` en verde (runs 38975643991 y 38982166721: compilación +
  16 suites + instalador y portable); la pantalla de inicio de Stock en ventana con estantes, la insignia de
  novedades («99+») y «Pide una plantilla»; y de punta a punta por MCP contra el editor abierto con un elemento de
  cada tipo nuevo (LUT → Ajustar › LUT, look → Mis efectos, estilo y texto animado → Texto, transición →
  Transiciones, forma → Formas, música → Medios, plantilla → Plantillas). Lista en
  `tools/e2e/calls_stock014.jsonl`.
- **Arreglo posterior (PR #21):** el mensaje al instalar un look decía «Mis ajustes predeterminados»; en español
  ahora dice **Mis efectos**, que es el panel real. También entraron `tools/e2e/shot.ps1` y `click.ps1` (capturan y
  clican la ventana por mensajes, sin tocar el mouse).
- **Trampa nueva:** **`--headless` no tiene sesión de cuenta.** `AccountController` carga la sesión guardada en el
  editor con ventana, así que con `--headless` toda llamada `market_*` responde `authenticated:false` y el servidor
  contesta 401. Las pruebas de Stock van con `mcp_e2e.py --window` o `--attach <pid>` a un editor abierto, con
  `mcp/startOnLaunch = true` (y la cuenta rotada se exporta **después** de la prueba, como avisa la trampa de abajo).

### Stock ampliado y DESPLEGADO (2026-10-16/17), contenido y servidor
Lo de Stock que **no necesitaba versión nueva quedó desplegado** antes de la 0.14.0:
- **Contenido en `api.getflipstudio.com/plantillas/`** (4,87 GB, subido con `deploy/plantillas.ps1`, que cambia la
  carpeta entera): **883 plantillas** (533 + **350 de formatos nuevos**: publicaciones 1:1, historias de 15 s,
  anuncios de 6 s, miniaturas de YouTube), **328 cortes de música** (ánimos, 15/30/60 s; 9 pistas FMA en espera de
  oírlas), **200 LUTs**, **209 looks**, **200 estilos de texto**, **200 textos animados**, **200 transiciones**,
  **200 formas**, más lo que ya estaba: 222 stickers, 400 superposiciones (vertical + horizontal), 200 sonidos y
  400 fondos (vertical + horizontal).
- **i18n: segunda pasada completa.** Los 13 idiomas (`tools/stock_i18n/<lang>.json`) cubren **3.642 elementos y 145
  categorías** (`build.py --strict` sin faltantes) y `publicar/i18n/` ya está en el VPS (8,1 MB). Para traducir se
  usaron agentes en paralelo: `collect.py --size 300` → una tanda por agente (`work/todo/<lang>-NN.json` →
  `work/done/<lang>-NN.json`, 91 tandas) → `merge.py` → `check.py` → `build.py --strict`. `work/verify.py` comprueba
  que cada tanda tenga las mismas claves y 3–6 etiquetas.
- **Servidor `flipstudio-api` rama `stock-0.14` DESPLEGADO** (PM2 `flipstudio-api`, health `{"ok":true}`): tipos
  nuevos con su `delivery` (`lut`, `effect-preset`, `text-style`, `text-animation`, `transition`, `shape`),
  `GET /v1/market/search?type=all` con sinónimos, `GET /v1/market/home` (estantes, `services/seasons.ts`,
  `colecciones.json`), `GET /v1/market/news`, `GET|POST /v1/market/requests` con votos y `GET|PUT /v1/me/favorites`.
  Comprobado en vivo: `/v1/market/news` responde 3.642 elementos; `home` y `requests` piden cuenta (401 sin sesión).
- **App (rama `flip/v0.14.0`, unión de `flip/stock-superposiciones` + `stock-plantillas-formatos` +
  `stock-looks-transiciones` + `v0.14.0-stock` + `v0.14.0-plantillas`):** instalación de los tipos nuevos
  (`AppController::installStockFile`), inicio tipo tienda (`StockHome.qml`), tarjetas con la forma de cada elemento
  y **tarjetas anchas** (`StockThumb.qml` usa `thumb_wide_url`/`preview_wide_url`, que el servidor sirve desde
  `thumbWide`/`previewWide`), vista previa de audio al pasar el mouse, contador de usos, novedades, favoritos en la
  cuenta, «Pide una plantilla», «Usar con mis fotos», «Cambiar plantilla», cortes al ritmo, formulario de textos y
  «Mi marca». Versión 0.14.0 en `CMakeLists.txt`, notas en `release-notes/0.14.0.md`, CHANGELOG (con 0.12.0 y
  0.13.0 recuperados) y notas de la Store en `docs/store-listing.md` (1.069/1.500 caracteres).
- **Trampas de esta tanda:**
  - `tools/luts_stock/publish.py` no existía: se escribió (índice como el de sonidos + `delivery: "lut"`).
  - Las **tarjetas de los looks** se renderizan con la app (`tools/looks_stock/build.py` + `appsession.py`, portable
    de `pruebas\FlipStudio-0.13.0-arreglo`): los `.json` y `meta.json` se habían construido, los `thumbnail.png` no.
  - `tools/scene_templates/publish.py` (rama de formatos) **no conservaba** `colecciones.json` ni el `addedAt` de
    cada plantilla: se portó de `flip/v0.14.0-stock` al unir. El índice desplegado de la 0.13.0 no tenía `addedAt`
    (el campo llega con la 0.14.0), así que las 883 quedan con fecha de hoy.
  - Al unir las dos ramas de app, los conflictos fueron **aditivos**: `MarketClient.h` (home/novedades/pedidos/
    favoritos + sugerencias de plantilla) y `SceneTemplates.cpp` (`QPointer` + `QSet`). Se conservan los dos lados.
  - **El fallo del CI de `flip/v0.14.0-stock` era real y ya estaba arreglado en la punta de la rama** (run
    38967194866 probó `d6c24fa`, antes de `3334f`): `McpTest::setMaskRoundTripsFreeformPoints` fallaba porque el
    esquema de `set_mask` aún no conocía `pathData`/`pathEvenOdd` y el validador los marcaba como `ignored`.
### Plan de Stock (Jorge, 2026-10-16)
- Stock es **pieza central** de la app. El plan completo, acordado con Jorge, está en `docs/plan-stock.md`:
  contenido nuevo (textos animados, overlays, marcos, fondos, sonidos, música, LUTs, stickers, tercios inferiores,
  fechas y negocios, formatos 16:9/1:1), inicio de Stock tipo tienda, búsqueda y filtros, uso más rápido y novedades
  semanales. **Para el mundo entero:** nada de fiestas solo peruanas o latinas. Pagos, al final.
- Orden de Jorge (2026-10-16): primero todo lo de Stock que no necesita versión nueva (servidor y contenido); al
  final la 0.14.0 con todo lo que sí, y al terminar: **compilar una vez, probar en ventana y publicar todo**.

### 0.13.0 PUBLICADA (2026-10-16): Retoque › Cuerpo y Cabello, plantillas propias, 101 plantillas, Stock › Animaciones
- Rama `flip/plantillas-propias` → PR a `main`, tag `v0.13.0`. Notas en `release-notes/0.13.0.md`; novedades para la
  Store (0.12.0 + 0.13.0, 1014 caracteres) en `docs/store-listing.md`: la 0.12.0 no llegó a subirse (Jorge: «subimos
  la versión 13 de una vez»). Extra `cuerpo.cabello` 1.0.0 publicado (paquete primero, índice después).
- Probado en ventana con Jorge («funciona todo bien, me gusta»). Arreglo de última hora (PR #19): las tarjetas de
  Retoque se aplican en C++ (`applyRetouchLook`); antes `addEffect` movía la selección, el panel de Video se
  descargaba a mitad del clic y los valores no llegaban. El tag `v0.13.0` se movió a `f6481` (el primero, `7c81c`,
  nunca llegó a release: falló la prueba de estabilizar por el aviso de OpenGL 3.0 del runner, ya tolerada).
- **Publicada (2026-10-16):** release `v0.13.0` (run 38864046035), copia en `versiones\FlipStudio-0.13.0`, MSIX en
  `tienda\FlipStudio-Store\paquete-0.13.0\FlipStudio-0.13.0.0-x64.msix` (run 38864080404; el de
  `descartado-no-subir` es del tag viejo), extra `cuerpo.cabello` en el índice y novedades en la web.
  **Jorge subió el MSIX a Partner Center (2026-10-16)**, con las notas «0.12.0 + 0.13.0». Falta que la certifiquen.

### 0.11.0 PUBLICADA (2026-10-15): plantillas editables, plantillas como composición, fotogramas en la pista
- Rama `flip/plantillas-editables` → PR a `main`, tag `v0.11.0`. Notas en `release-notes/0.11.0.md`; novedades para
  la Store (0.10.0 + 0.11.0, 996 caracteres) en `docs/store-listing.md`. **Esta sí va a la Store y al TXT `version`.**
- Release en GitHub, copia en `versiones\FlipStudio-0.11.0`, novedades en la web. **TXT `version` = 0.11.0** (Jorge,
  comprobado en DNS el 2026-10-15). MSIX listo en `tienda\FlipStudio-Store\paquete-0.11.0\FlipStudio-0.11.0.0-x64.msix`
  (run 38702261969). **Aprobada en la Store (Jorge, 2026-10-16).**
- Probada en ventana con Jorge («funciona todo ok»):
  - plantillas de un clip y las 10 de recorte como composición «Plantilla: …» (`buildCompositeFromClipIds`);
  - fotogramas en la pista con el triángulo (`TrackKeyframeRows.qml`), editor de curvas opcional;
  - «+» amarillo en las tarjetas (`applyEffectTemplateToCurrentClip`: selección o clip bajo el cabezal);
  - plantillas de ritmo en videos mudos y fotos: ritmo fijo de 120 BPM, ♪ en la tarjeta (`followsMusic`), aviso y
    nota en Efectos › Plantilla (`EffectTemplateTag::steadyBeat`).
- **Trampa:** `finishEdit(msg)` **ignora** el texto; para que el usuario vea un aviso, `setLastMessage(msg, severidad)`.
- **Trampa:** sin música, el análisis de golpes termina vacío y `analyzeBeats` no repite el mismo tramo: cualquier
  cosa que espere golpes tiene que aceptar también `beatAnalysisCoversClip`.

### 0.12.0 en curso (2026-10-15): rama `flip/v0.12.0` (subida a GitHub)
- Los 7 puntos de abajo están hechos, cada uno en su commit (`a8d9d` tema y tarjetas, `ac720` plantillas en Medios y
  «Quitar plantilla» que devuelve el clip, `bd909` cambiar una transición, `285cb` varias pistas, `067b6` 2K/4K/8K).
- Varias pistas: clic en la cabecera, Mayús (rango), Ctrl (suelta); Suprimir y el menú las borran con sus clips;
  «Agrupar N pistas» = composición (`selectTrackHeader`, `removeSelectedTracks`, `groupSelectedTracks`).
- Exportar: las resoluciones se nombran por el **lado corto** (4K de un 9:16 = 2160×3840; antes «1080p» de un
  vertical daba 608×1080). Por encima del proyecto el compositor dibuja a ese tamaño (`kMaxExportScale` = 8).
  H.264 se niega a pasar de 4096 por lado; el diálogo cambia a H.265 de la misma familia.
- **Falta:** probar en ventana (sobre todo exportar 4K/8K con GPU y con `DRIFT_EXPORT_SWSCALE=1`), versión 0.12.0
  en `CMakeLists.txt`, `release-notes/0.12.0.md`, y el OK de Jorge.

### Etapa 2 de plantillas (en curso, 2026-10-15) — misma rama `flip/v0.12.0`
- Jorge: **al menos 30 plantillas en Stock › Plantillas**, «con calma», buenas miniaturas.
- Hecho en la app: paquete de plantilla de escena (`engine/SceneTemplateCatalog`, carpeta `scene-templates/`, tipo de
  extra `scene-templates`), `AppController::insertSceneTemplate` (composición en el cabezal; proyecto vacío toma 9:16;
  si no, `scaleTemplateLayout`), huecos = clips con `placeholderId` (se rellenan con `fillTemplateSlot*`, recorte
  «cover»; un mismo `placeholderId` repetido se rellena junto), pestaña «Plantilla» del inspector
  (`TemplateFillPanel.qml`) y Plantillas › Escenas/Efectos (`TemplatesTab.qml`, `SceneTemplateBrowser.qml`).
- **Las 32 plantillas** se generan con `tools/scene_templates/` (`scene.py` = bloques, `templates*.py` = diseños,
  `build.py` = paquetes + miniaturas/previas renderizadas por la 0.11.0 portable sin ventana; guarda y restaura el
  registro). Guía de diseño en `BRIEF.md`, formato en `FORMAT.md`. Salida fuera del repo:
  `Downloads\FlipStudio\tienda\plantillas\paquetes\<id>` (32 MB) y `catalogo-32.png`. Fotos de ejemplo (Pexels, con
  `CREDITS.json`) en `tienda\plantillas\muestras`: **solo** para miniaturas; los paquetes van con huecos vacíos.
  Música: cortes de la música libre CC0 de Flip. Tipografías: las de `fonts.basic`/`fonts.extra`.
- **Trampa:** un efecto con picos animados (`rgb_split`, `strobe_flash`, `beat_shake`, `zoom_pulse`) necesita la
  clave de caída en `"hold"`, si no sube en rampa hasta el siguiente pico y lava la imagen.
- **Trampa:** evitar fotos de ejemplo con marcas (Converse, Nike, Adidas…): revisar la cuadrícula.
- **Jorge (2026-10-15):** todas gratis, **todas en Stock** (ninguna incluida en la app), Stock pide iniciar sesión
  y **lo descargado queda en la cuenta** (como «mis materiales» de holyapp).
- **Stock › Plantillas desplegado (2026-10-15):** `flipstudio-api` `main` (tipo `template`, `delivery:
  "scene-template"`, búsqueda sin tildes, filtro «Mis plantillas», `GET /library`, `DELETE /library/:id`, modelo
  `LibraryItem` único por cuenta+elemento, se borra con la cuenta). Paquetes en el VPS en
  `/var/www/flipstudio-templates` servidos en `https://api.getflipstudio.com/plantillas/` (nginx `location ^~`:
  sin `^~` una regla de imágenes se come los `.png`). Subir: `tools/scene_templates/build.py` → `publish.py` →
  `flipstudio-api/deploy/plantillas.ps1` (cambia la carpeta entera).
- App: «Usar plantilla» baja el zip, lo instala en `AppData/scene-templates/<id>` (`installSceneTemplatePackage`,
  va antes que las incluidas) y la pone en el cabezal; las de la cuenta que faltan en el equipo salen en
  Escenas con insignia de descarga; «Mi cuenta» › Descargas muestra la biblioteca de la cuenta.
- **Falta:** probar en ventana con la build de la rama, aviso si faltan las tipografías, y que la política de
  privacidad diga que la cuenta guarda lo que bajas de Stock.

### 0.12.0 PUBLICADA (2026-10-15) — y Etapa 3 de plantillas en curso (rama `flip/plantillas-propias`)
- 0.12.0: PR #17, tag `v0.12.0`, release con instalador/portable/SHA256SUMS, copia en `versiones\FlipStudio-0.12.0`,
  novedades en la web, política de privacidad con «Tu biblioteca de Stock». MSIX: `msstore.yml` run 38808515108 →
  `tienda\FlipStudio-Store\paquete-0.12.0`. **Falta (Jorge):** TXT `version` = 0.12.0 y subir el MSIX.
- Etapa 3 (Jorge: «hagamos lo que sugeriste»): **MOGRT fuera**; **plantillas propias** (convertir en hueco /
  texto editable, «Guardar como plantilla…», «Mis plantillas», borrar las propias, aviso de tipografías que faltan);
  **Stock › Animaciones**: 65 stickers Lottie hechos por nosotros (`tools/animations`: `designs.py` + `designs2.py`,
  `build.py` renderiza tarjetas con la app, `publish.py` los deja en `publicar/animaciones`), colores como slots
  (`sid`), botón «LottieFiles» que abre su web (su licencia prohíbe servir su catálogo). **Servidor desplegado**
  (tipo `animation`, `delivery: "media"`): la 0.12.0 ya las ve y las importa a Medios.
- **Trampa Lottie:** la primera forma de una capa se dibuja **encima**: los detalles van antes que el fondo (las caras
  salían sin ojos).
- **Trampa curvas:** tangentes Catmull-Rom → Bézier = (siguiente − anterior) / 6, no / 2.

### 101 plantillas de tendencia en Stock (2026-10-15, pedido de Jorge: «surtir la tienda»)
- `tools/scene_templates/templates_t1.py` … `t5.py` (fechas especiales, ediciones de tendencia, negocios, vida y
  personas, texto/intros/cierres); guía en `BRIEF.md` › «Las 100 de tendencia». Categorías nuevas `seasonal`
  («Fechas especiales») y `business` («Negocios»), con nombre en la app (`SceneTemplateCatalog`) y en `publish.py`.
- Renderizadas con el portable de `pruebas\FlipStudio-body`, revisadas en hojas de contacto y **desplegadas**: 133 en
  Stock › Plantillas. Fotos de ejemplo nuevas (24 temas) bajadas con `fetch_samples.py`.
- **Trampa:** un canal animado vale su **primera clave** antes de ella: un pico que empieza en el s 10 deja el efecto
  al máximo los 10 s anteriores. Los ayudantes `spikes()` ponen `(0, 0, "hold")` delante.
- Para elegir el momento de una miniatura: `scan_thumbs.py` (scratch) captura un fotograma por segundo.

### Retoque › Cuerpo y Cabello (rama `flip/plantillas-propias`, 2026-10-15)
- `engine/BodyLandmarker` (MediaPipe Pose sin detector + Selfie Multiclass), `engine/PoseTrack` (sidecar en
  `AppData/posetracks`, `Clip::poseTrackPath`), efecto `body.reshape` (`"requires": "pose"`, uniforms `u_body*`),
  `hair.color` en una capa de ajuste enlazada con la máscara del pelo, `BodyController` (`EditorState.body`), MCP
  `analyze_body` / `color_hair`. Extra `cuerpo.cabello` (tipo `body-model`, app ≥ 0.13.0) preparado en flip-addons,
  **sin publicar**. Probado con el ejecutable real (cuerpo y pelo) — falta mirar el panel en ventana.
- **Arreglo:** `MatteWriter` redondea a pares (una foto de 867 px no abría el codificador; afectaba también a
  «Quitar fondo» con fotos).

### Lista de la 0.12.0 (pedido de Jorge, 2026-10-15) — TODO HECHO y publicado en la 0.12.0
1. **La composición de una plantilla tiene que aparecer en Medios**, y desde ahí poder entrar a editarla o borrarla
   con Suprimir. Hoy el asset `Composite` se crea pero Jorge no lo ve en Medios.
2. **«Quitar plantilla» (Efectos) no deshace la plantilla:** borra la capa de ajuste con la animación pero deja la
   composición «Plantilla: …». Tiene que devolver el clip original a su sitio (desagrupar) o dar las dos opciones.
3. **Tarjetas de plantillas:** la etiqueta «Necesita recorte» es tan ancha que tapa el ♪ y el botón de favorito no
   sale. Achicarla (un icono con tooltip) o moverla.
4. `Theme.scrimColor` / `scrimStrong` transparentes (ver trampas).
5. **Transiciones (Jorge, 2026-10-15, revisar mañana):** una vez colocada una transición entre dos clips no deja
   cambiarla por otra. Reproducirlo primero en ventana (soltar otra encima, elegirla en el panel, el tipo en el
   inspector) antes de tocar código.
6. **Seleccionar varias pistas (capas) desde su cabecera (Jorge, 2026-10-15):** Mayús + clic selecciona un rango
   de pistas seguidas y Ctrl + clic suma o quita pistas sueltas, como en Premiere/After Effects. Con varias
   seleccionadas: **agrupar** (composición con todo su contenido) y **eliminar las pistas completas** con todos sus
   clips (Suprimir y clic derecho). Hoy la selección múltiple es solo de clips.
7. **Exportar en 2K, 4K y 8K (Jorge, 2026-10-15):** hoy `Exporter::scaleOptions` solo ofrece la resolución del
   proyecto o menos («Skip downscale targets that would upscale»): un proyecto 1080p no puede salir en 4K. Hace falta:
   - presets 1440p (2K), 2160p (4K) y 4320p (8K) también por encima del proyecto, renderizando el compositor a ese
     tamaño (no escalar el 1080p ya hecho: textos, formas y vectores se ven nítidos si se dibujan a la resolución final);
   - códec: H.264 llega a 4096×2304 (nivel 5.2) y NVENC H.264 no pasa de 4096 de ancho; **8K exige HEVC o AV1**.
     Elegirlo solo o avisar;
   - tasa de bits sugerida por preset, memoria de GPU y tiempo de exportación (avisar en 8K);
   - el editor web ya exporta hasta 4K60 (ver `flipstudio-app`): mismo criterio de nombres.

### 0.10.0 PUBLICADA EN GITHUB (2026-10-14): cuenta de Google, Stock y estadísticas anónimas
- PR #15, tag `v0.10.0`, release con instalador, portable y `SHA256SUMS` (copia en `FlipStudio\versiones\FlipStudio-0.10.0`).
  Novedades 0.10.0 y política de privacidad nueva publicadas en getflipstudio.com. Google Cloud: app **en producción**.
- **Sin MSIX y sin cambiar el TXT `version` a propósito** (decisión de Jorge): la próxima actualización completa
  (0.10.0 + Etapa 1) es la que va al TXT y a la Store. La 0.9.9 ya está aprobada y en la Store.
- Detalles de la cuenta, el servidor y las trampas en «Pendiente» (punto 5) y en las trampas (navegador y WSA).
- **Rama `flip/plantillas-editables` (2026-10-14, noche), probada en ventana con Jorge:**
  - **Etapa 1a:** las 13 plantillas de un clip marcan sus efectos con `drift::EffectTemplateTag` (Effect.h, se
    guarda en el proyecto; copiar/preajuste la quita). Aplicadas a un video crean una **capa de ajuste propia**
    («Plantilla: …», pista nueva justo encima, misma duración: se mueve, se acorta, se corta con la tijera).
    Efectos › Plantilla: Intensidad, Caída, Ritmo (analiza la música si hace falta) y «Quitar plantilla» (borra la
    capa y su pista si queda vacía). Las que cambian la velocidad (slowmo_drop) siguen en el clip. Golpes de al
    menos 150 ms cuando el ritmo es por golpes. Prueba `effectTemplateStaysEditable`.
  - **Mi cuenta:** foto a la derecha de Exportar (`AccountAvatar`), tarjeta en la pantalla de inicio,
    `AccountDialog` con Favoritos como CapCut (chips + miniaturas de los 15 grupos; `assetFavoriteIds`) y
    Descargas de Stock (historial persistente en `market/history`, últimas 200).
- **Ojo en las pruebas:** el botón «Dividir» de la barra corta **todas** las pistas en el cabezal; para cortar un
  solo clip, la tijera.
- Al cerrar la sesión el repo se mudó a `Downloads\FlipStudio\codigo\Flip`: abrir Claude desde ahí.

### Anterior: cierre de la 0.9.9

**v0.9.6 PUBLICADA.** Ni la 0.9.3, ni la 0.9.4, ni la 0.9.5 llegaron a la Store: Jorge sube
directamente la 0.9.6, y sus notas cubren las cuatro.

### Hecho
- `main` = merge del PR #11 (`flip/v0.9.6`). Tag `v0.9.6`; release Latest con instalador, portable y
  `SHA256SUMS`. Copia en `Downloads\FlipStudio\versiones\FlipStudio-0.9.6\`.
- MSIX: `FlipStudio-Store\paquete-0.9.6\FlipStudio-0.9.6.0-x64.msix`. Notas de la Store en
  `docs/store-listing.md` (1073 caracteres; el límite es 1500).
- **Texto como en CapCut**: `TextInspector.qml` con Básico, Burbuja, Efectos y Animación.
  - Fondo por bloque o por línea, con borde y desplazamiento (`TextStyle::box*`).
  - 32 burbujas y 41 estilos rápidos (`core/TextQuickStyles`).
  - `textCase`.
- **Favoritos** (`EditorState.isAssetFavorite` / `AssetFavoriteButton`) también en Música, Sonidos,
  estilos de texto, subtítulos, burbujas, efectos y animaciones de texto.
- **Arreglo**: los paneles ya no se encogen en cada arranque. Probado: fracciones iguales en tres
  arranques seguidos.
- **Editor web** desplegado:
  - texto con Burbuja y Efectos, Ajuste de color, Música (`/musica/` en el VPS), Formas, fotogramas
    clave, exportar hasta 4K60;
  - favoritos, Mis estilos y Mis efectos, guardados en `localStorage`.
- Web `getflipstudio.com` con la 0.9.6 en `novedades.html`.

### 0.9.9 PUBLICADA (2026-10-14): capas de ajuste como en Photoshop
- La 0.9.8 **no** fue a la Store: Jorge sube directamente la 0.9.9. Las notas combinadas (0.9.7 + 0.9.8 + 0.9.9,
  es/en) están en `docs/store-listing.md`. MSIX en `FlipStudio-Store\paquete-0.9.9\`.
- **Jorge (2026-10-14):** cambió el TXT `version` a 0.9.9 y mandó la 0.9.9 a certificación. **Microsoft la aprobó
  el mismo 2026-10-14: la 0.9.9 está en la Store.** El próximo envío lleva solo lo nuevo desde la 0.9.9.
- PR #14, tag `v0.9.9`. Notas en `release-notes/0.9.9.md`.
- **«Aplicar a»** (`AdjustmentTargetSection.qml`, `AppController::adjustmentTargetState` / `setAdjustmentTarget`):
  una capa de ajuste o de máscara va sobre todo lo de abajo (pista suelta, `AllBelow`) o enlazada a un clip (carril
  `ParentTrack` + `linkedClipId`). **Ojo:** la máscara de un carril se mide sobre el marco del clip y la de una pista
  suelta sobre el lienzo; `setAdjustmentTarget` la convierte (`remapMask`) para que no se mueva en pantalla.
- **Arreglo:** la máscara de una capa de ajuste en carril se ignoraba al plegar sus efectos en el clip. Ahora
  `GpuLayer::effectScopes` mezcla cada tramo de efectos por la cobertura de sus máscaras (`laneAdjustmentChain`).
- **Agrupar** (clic derecho con varios clips = `makeCompositeFromSelection`) y **Desagrupar** (`ungroupComposite`:
  devuelve las pistas del grupo sin renderizar; se niega si el grupo tiene movimiento, velocidad, efectos o capas
  propias). **Trampa:** `flattenComposite` **renderiza** el grupo a un video («Acoplar composición»); no es desagrupar.
- **Trampa de pruebas:** matar la app de prueba deja `recovery\autosave.json` y la siguiente apertura pregunta
  «Trabajo no guardado»; borrarlo al terminar. La prueba de estabilizar de Windows a veces falla en CI por OpenGL 3.0
  del runner: relanzar con `gh run rerun <id> --failed`.
- Falta (menor): las máscaras de video/imagen en capas de ajuste en carril no se precargan en `forEachMediaMask`.

### Pendiente
0. **Al final de todo el proyecto (Jorge, 2026-10-15):** el sistema de pagos, la tienda de cada usuario (vender sus
   plantillas) y todo lo que tiene que ver con cobrar. Hasta entonces todo lo de Stock es gratis.
1. **Hecho por Jorge (2026-10-13):** cambió el TXT `version` del DNS y mandó la 0.9.6 a
   certificación en Partner Center. **Falta:** confirmar que la certificación pase. La ficha
   actualizada (descripción, notas y 16 características, en es/es-co/en-us) está en
   `Downloads\FlipStudio\tienda\FlipStudio-Store\textos\listingData-FlipStudio-0.9.6.csv`; las capturas nuevas, en
   `FlipStudio-Store\ficha` (`Guion en Voz.jpg` es una foto suelta, no una captura de la app).
   `docs/store-listing.md` ya tiene la descripción del CSV (2026-10-13).
2. ~~Retoque Cuerpo y Cabello sin modelo~~: hecho en la 0.13.0.
3. Otros idiomas: los nombres de catálogo (contexto `Catalog`) y lo nuevo del texto solo están en
   español.
4. Web: voz con IA (TTS) espera al backend; las opciones del navegador usan espeak-ng (GPL).
5. Backend (`api.getflipstudio.com`): cuenta Google, ventas, Pexels, identificador de instalación
   y política de privacidad (ver el plan de abajo).
   - **2026-10-14:** repo `codigo\flipstudio-api` creado y probado en local (12 pruebas): cuentas de Google,
     instalaciones (anónimas sin sesión, atadas a la cuenta con sesión) y stock de Pexels y Pixabay (solo con
     cuenta). Repo privado `bajoelabrigo/flipstudio-api`. **Desplegado (2026-10-14):** `https://api.getflipstudio.com`
     (PM2 `flipstudio-api` en `127.0.0.1:3100`, `/var/www/flipstudio-api`, nginx + certbot). El `.env` sale de
     `secretos\flipstudio-api.env` (armado con `api-claves.txt` + el JSON `client_secret_*.json` de Google; Pexels
     usa la misma clave que holyapp porque Pexels da una por cuenta). Probado de punta a punta con la cuenta de
     Jorge: PKCE + loopback → login 200, `/v1/me`, Pexels y Pixabay con 30 resultados.
   - **Google Cloud:** proyecto «Flip Studio», cliente «Flip Studio Windows» (App de escritorio), en modo
     **Prueba** (solo usuarios de prueba). Publicarlo antes de la versión con inicio de sesión. Sin logo, a
     propósito (el logo obliga a revisar la marca).
   - **Trampa:** desde aquí no se puede abrir el navegador de Jorge (`start`/`rundll32` no hacen nada o cortan la
     URL en el `&`); para probar, imprimir la URL y que él la abra.
   - **Decisiones de Jorge:** la cuenta de Google se pide al primer arranque pero se puede saltar («Continuar sin
     cuenta»); sin cuenta se envían estadísticas anónimas con interruptor en Ajustes; base en MongoDB Atlas, en un
     clúster aparte del de holyapp (desde el 2026-10-14; la base de prueba que quedó en el de holyapp se borró). La cuenta se usará para su tienda personal (vender plantillas, más adelante; el pago por la web
     con PayPal, como holyapp, para no necesitar cuenta de empresa en Partner Center).
   - **App de escritorio (rama `flip/cuentas`, 2026-10-14):** `AccountController` (Google con PKCE + loopback,
     sesión con DPAPI), `InstallStats` (instalación, actualización y uso diario; interruptor en Ajustes;
     `FLIP_NO_STATS=1` lo apaga, y `mcp_e2e.py` lo pone solo), bienvenida tras el idioma
     (`AccountWelcomeDialog.qml`, una vez), sección «Cuenta» en Ajustes, y la pestaña Market heredada pasa a
     **Stock** con la cuenta (`MarketClient::setAccount`: sin HMAC ni id del equipo). El servidor cumple el
     contrato de `docs/marketplace/openapi.yaml` en `/v1/market`. CI: 17/17 pruebas y build de Windows OK.
     **Falta:** probarlo en ventana (con la pantalla de Jorge bloqueada las capturas salen en blanco, también
     con la 0.9.9: no es la app), el primer inicio de sesión real desde la app, y el OK de Jorge.
   - **Privacidad:** borrador en la rama `privacidad-cuentas` de `flipstudio-web` (**sin desplegar**). nginx ya no
     registra la IP de `/v1/installs/event` y los días de uso se borran a los 13 meses (TTL). Falta la ficha de la
     Store (`docs/store-listing.md` dice «no recoge datos personales» y «sin cuenta»).
6. **Plantillas (plan del 2026-10-14, después del servidor):** las de efectos dejan rombos en cada golpe y no
   guardan sus parámetros → sección «Plantilla» con Intensidad/Caída/Ritmo que regenera los puntos y «Quitar
   plantilla»; las de escena entran como composición con capas con nombre, huecos «Tu foto aquí» y panel
   «Rellenar plantilla»; reactivar la importación de MOGRT; LottieFiles; catálogo propio; más adelante, plantillas
   hechas y vendidas por los usuarios.
   - **Publicación por tandas (Jorge, 2026-10-14):** la 0.10.0 se publica en GitHub (tag, release y novedades
     en la web), pero **sin MSIX ni cambio del TXT `version`**. La próxima actualización completa (0.10.0 +
     Etapa 1, quizá 0.11.0) es la que va al TXT y a la Store: cada envío tarda días en certificarse.
   - **Decisión de Jorge (2026-10-14):** las plantillas también salen en **Stock › Plantillas**, como escaparate en
     línea servido por `api.getflipstudio.com` (catálogo propio, de pago y, más adelante, las tiendas de los
     usuarios), con un botón **«Usar»** que la descarga, la guarda en la pestaña Plantillas y la pone en la línea
     de tiempo como composición. La pestaña Plantillas sigue siendo «lo que ya tienes». Llega con la Etapa 2;
     `MarketClient::applyCatalog` hoy solo acepta tipos `delivery: "media"`, así que hace falta otro tipo de entrega.
7. ~~Candado para bloquear una pista~~: hecho en la 0.9.7 (escritorio y web).
8. El selector de idioma del primer arranque marca "American English" por defecto aunque el
   sistema esté en español.

---

## El panel de video salió en inglés: qué se sabe (2026-10-12)

> **RESUELTO (2026-10-12, tarde): la causa era la carga, no el catálogo.** El instalador real
> de la 0.9.3 (mismo hash que el portable del release) muestra el fallo. Jorge tiene guardado
> `language = es_CO` (Español (Colombia), elegido en el selector de idioma, `languageChosen =
> true`, en `HKCU\Software\Flip Studio`), así que la app cargaba solo **`drift_es_CO.qm`**, que
> tiene la pestaña Video sin terminar: por eso salían en español justo "Quitar fondo", "Máscara" e
> "Imagen o video como máscara…" (las únicas con texto en `es_CO`). Reproducido con PySide6 sobre
> los `.qm` reales; un es-PE sin idioma elegido sí carga `drift_es.qm`. Antes se creyó que el
> sistema es-PE caía en `es_CO`: era falso. Arreglo en
> `PreferencesController::installUiTranslators()`: el catálogo base del idioma (`drift_es`) se
> instala siempre, y uno regional solo encima si coincide el territorio o la escritura exactos.
> Lo de abajo es la investigación previa, que daba por bueno el catálogo y no miraba qué archivo
> se cargaba.

Jorge reportó que en la 0.9.3 las páginas del panel de video salen en inglés y solo "Máscara" en
español. **La investigación no encontró un fallo en el catálogo**, y esto es lo comprobado:

- `i18n/drift_es.ts` tiene las cuatro **traducidas**: Basic→Básico, Remove background→Eliminar
  fondo, Mask→Máscara, Retouch→Retoque, y también todos los títulos de sección (Skin retouch→
  Retoque de piel, Bigger eyes→Ojos más grandes…).
- `lrelease` sobre ese `.ts` da **4296 traducidas y 0 sin terminar**, y el `.qm` resultante se
  vuelve a volcar con `lconvert` y contiene las cuatro.
- El log del build que publicó la 0.9.3 (`38215230650`) dice:
  `drift_es.qm … Generated 4296 translation(s) (4296 finished and 0 unfinished)`.

O sea: **el `.qm` que se publicó sí lleva las traducciones**. La causa más probable es que Jorge
esté abriendo una copia anterior a ese build (el portable de prueba que le pasé antes de la
0.9.3), o que su app no esté cargando el catálogo español. Su sistema es es-PE y no tiene idioma
forzado en el registro (**falso**: sí lo tiene, `language = es_CO`; ver el RESUELTO de arriba), así que
debería cargar `drift_es.qm` desde `:/i18n`.

**Para la próxima actualización:**
1. **Confirmar con el instalador 0.9.3 real** (el `.exe` del release, no un portable viejo) antes
   de tocar nada. Si ahí sigue en inglés, entonces el problema está en la carga, no en el catálogo.
2. **Alinear la página Retoque con las capturas de Jorge**: él espera grupos **Rostro / Cuerpo /
   Cabello**, **Estilos automáticos**, **Piel**, **Funciones** y **Maquillaje**. Hoy la página es
   una lista plana de 8 botones con otros nombres (Skin retouch, Body reshape…). Traducirlos está
   bien, pero los **nombres y la agrupación** no son los de CapCut.
3. "Body reshape" debería ser **"Cuerpo"** para coincidir con la captura (hoy dice "Reformar el
   cuerpo").
4. La página **Básico** no incluye **Flujo óptico** (gap ya conocido: es render, no un modelo).

### Comprobar los catálogos sin depender de CI

En Windows no hay `lupdate`, así que el ciclo es: bajar un Qt desechable y correrlo a mano.

```powershell
# 1. lupdate/lrelease (una vez; .qttools/ y .qtmingw/ están en .gitignore)
py -m pip install aqtinstall
py -m aqt install-qt windows desktop 6.10.3 win64_mingw --archives MinGW qttools qtbase qtdeclarative -O .qtmingw

# 2. Regenerar los catálogos tras añadir qsTr (y NO editar un .ts a mano: lupdate tiene que
#    reproducirlo byte a byte o el test Translations falla en los 17 idiomas)
.\.qtmingw\6.10.3\mingw_64\bin\lupdate.exe src i18n -no-obsolete -locations none -disable-heuristic sametext -disable-heuristic similartext -ts (gci i18n\drift*.ts).FullName

# 3. Comprobar que quedó estable (dos pasadas iguales) y ver qué traduce de verdad
.\.qtmingw\6.10.3\mingw_64\bin\lrelease.exe i18n\drift_es.ts -qm .qmcheck\drift_es.qm
.\.qtmingw\6.10.3\mingw_64\bin\lconvert.exe -i .qmcheck\drift_es.qm -o .qmcheck\dump.ts
```

**Trampa (2026-10-21): las «adivinanzas» de lupdate pisaban el español en Colombia.** Para un texto
nuevo, lupdate copiaba la traducción de otro texto parecido y la dejaba «sin terminar»; lrelease la
incluye igual, y como el catálogo regional `drift_es_CO` va encima de `drift_es` (el idioma de Jorge es
`es_CO`), salían cosas como «Desenfoque» en vez de «Desenfocar». Se vaciaron las 148 de `es_CO` y
lupdate corre con `-disable-heuristic sametext -disable-heuristic similartext` (también en CMake).

**Trampa (0.26):** el `lupdate` va también sobre la plantilla `i18n\drift.ts` (`-ts i18n\drift.ts (gci i18n\drift_*.ts)`):
con solo `drift_*.ts` la plantilla queda vieja y el test Translations falla aunque todas las traducciones estén bien.

**Trampa que costó dos ciclos de CI:** editar un `.ts` a mano (o con un script de reemplazo) puede
dejar el archivo en una forma que `lupdate` no reproduce, y entonces el test Translations falla
aunque el contenido se vea correcto. El orden es: `lupdate` primero, después rellenar
traducciones, después `lupdate` otra vez para confirmar que no cambia nada.

### Dónde vive cada cosa en la interfaz (verificado en el código)

Cuesta encontrarlas porque **se crean en un panel y se editan en el otro**:

| Función | Se crea en | Se edita en |
|---|---|---|
| **Las cuatro páginas de video** | Pestaña **Video** del panel de la derecha (sale con un clip de video seleccionado) | Ahí mismo: Básico, Eliminar fondo, Máscara y Retoque |
| **Máscaras** (formas) | Pestaña **Video → Máscara**, o el panel de recursos → "Máscaras"; también se arrastran sobre el clip | Pestaña **Máscaras** del panel de la derecha |
| **Eliminar fondo** | Pestaña **Video → Eliminar fondo** | La máscara resultante queda como carril de ajuste propio |
| **Retoque facial** | Pestaña **Video → Retoque** | Ahí, más el escaneo de caras en Efectos |
| **Imagen o video como máscara** | **"Máscaras" → "Imagen o video como máscara…"** | Pestaña "Máscaras" |

Las máscaras también se pueden soltar **directamente sobre la línea de tiempo**
(`TimelinePanel.qml` llama a `addMaskToClip` / `addMaskLaneClip`).

### Gaps conocidos de las cuatro secciones de video (auditado contra CapCut)
- **Básico**: falta **flujo óptico** (interpolar fotogramas). Es render, no un modelo.
- **Máscara**: el texto como forma de máscara ya existía (`MaskShape::Text`); las máscaras **sobre** un clip de
  texto llegan en la 0.19.0 (`docs/plan-0.19.md`).
- **Retoque**: falta **quitar imperfecciones** (manchas y arrugas).
- De nube de CapCut y no replicable: quitar objetos con IA, ampliar a 4K con IA, remix,
  contacto visual, sincronización labial.
- Ideas sin modelo todavía: separar audio (voz/música) y traductor de video.

---


---

## Lo que avanzamos el 2026-10-12

Sesión larga. Resumen de lo que se cerró, por si mañana hay que retomar el hilo:

**Se arregló el recorte de sujeto (SAM 2.1).** Era el único motor que armaba sus sesiones de ONNX
Runtime con `defaultSessionOptions` en vez de `buildSessions`, así que nunca reintentaba en el
procesador cuando el proveedor de GPU no podía crear la sesión (su atención necesita 449 MiB
contiguos). Fallaba **en silencio**. Se comprobó por partes: el export ONNX es correcto (el
pipeline completo en ONNX Runtime da máscaras que siguen a la cara, iou 0.95 en la semilla y 0.987
al propagar).

**Los fallos asíncronos ya no se esconden.** `inspect` informa `notice:{message,severity}` con la
línea de estado de la app. Fue justo eso lo que dejó ver el fallo del recorte.

**Los seis paquetes de modelos de IA se publicaron** (recorte de sujeto, quitar fondo de personas,
retoque de rostro, iluminación 3D y profundidad, mejorar la calidad y reducir el ruido), con el
índice en vivo. Se subieron a mano con reintentos porque `gh release upload` falla a la primera con
archivos grandes.

**Los efectos dejaron de ser una propiedad del clip.** `syncLinkedAdjustments()` los re-estiraba a
la duración completa del clip en cada edición, así que recortar un efecto se deshacía solo. Ahora
el ajuste lleva `independentRange`.

**Las máscaras se ven al seleccionar el clip** (`linkedMaskClips`), en vez de obligar a saber
seleccionar su carril de ajuste.

**Diez transiciones nuevas** (39 en total), con la categoría `modern`: deslizar en los cuatro
sentidos, girar, disolución con desenfoque, doblez, deslizamiento con onda, barrido de cristal,
barrido orgánico y papel desgarrado.

**El panel de video se rehizo en las cuatro páginas de CapCut** (`VideoInspector.qml`), reutilizando
los inspectores que ya existían.

**Se publicaron la 0.9.2 y la 0.9.3**, cada una con su release, instalador, portable y MSIX.

**Arnés de pruebas sin ventana** en `tools/e2e/`, con `sam2_full.py` para reproducir el pipeline de
SAM 2.1 fuera de la app y separar "el export está mal" de "la orquestación C++ está mal".

### Lo que quedó mal o a medias (no perderlo de vista)

- **El panel de video salió en inglés** según Jorge. La investigación apunta a que el catálogo sí
  está bien y él esté abriendo una copia anterior al build bueno; ver la sección de arriba.
- **La página Retoque no sigue las capturas**: Jorge espera grupos **Rostro / Cuerpo / Cabello**,
  **Estilos automáticos**, **Piel**, **Funciones** y **Maquillaje**; hoy es una lista plana de 8
  botones.
- **No se verificó a ojo nada de la 0.9.3** (ni el panel, ni el recorte de efectos, ni las
  transiciones): en esta máquina no hay compilador de C++ local, así que todo se validó por CI y
  por el ejecutable corriendo, no viendo la pantalla.
- **Calidad de transiciones viejas**: `radial_zoom_blur` tiene su "strength" fijo en el shader y el
  parámetro no se lee; `liquid_smudge` tiene 3 parámetros muertos y `particle_wind` uno.
- Las diez transiciones nuevas **no tienen `preview_strip.png`** (es opcional).

---


---

## Mañana (2026-10-13): usuarios, instalaciones y Pexels

Plan acordado con Jorge. **Los tres son backend**: necesitan `api.getflipstudio.com`, que ya está
en la hoja de ruta como requisito de Pexels y de las cuentas.

### 1. Cuentas de usuario — solo con Google

- **Único proveedor: Google.** Nada de correo/contraseña. Eso simplifica: no hay que guardar
  contraseñas ni gestionar recuperación.
- Hace falta **OAuth 2.0 con Google** (ID de cliente, pantalla de consentimiento) y, del lado de
  la app, un flujo de escritorio: **PKCE con redirect a `http://127.0.0.1:<puerto>` y el navegador
  del sistema**, no un WebView embebido (Google lo rechaza).
- La app guarda el **token de refresco** y lo usa contra el backend propio; el backend valida el
  `id_token` de Google y emite su propia sesión.
- **Decisión pendiente de Jorge:** qué se gana con la cuenta. Hoy la app es libre y sin cuenta, así
  que hay que definir qué desbloquea (¿sincronizar proyectos?, ¿los extras de pago?) y qué pasa si
  alguien no quiere cuenta.

### 2. Saber quién instala la app

- Es lo que Jorge pidió: **control de quién instala**.
- **OJO, esto choca con lo que la ficha de la Store declara hoy.** En
  `docs/store-listing.md` está escrito: *"no recoge datos personales, no contiene publicidad, no
  tiene compras dentro de la aplicación"*. Un identificador de instalación que se envíe al servidor
  ya es telemetría, y si se ata a la cuenta de Google pasa a ser dato personal.
- **Antes de programarlo hay que decidir:**
  - ¿Se cuenta la instalación **de forma anónima** (un identificador aleatorio que no se puede
    atar a una persona), o **atada a la cuenta**?
  - ¿Se avisa en la app y se actualiza la **política de privacidad** y la declaración de la Store?
    Si se recoge algo, la declaración **tiene** que cambiar: una ficha que dice que no se recoge
    nada y una app que sí lo hace es un problema con Microsoft, no un detalle.
- Lo primero, entonces, es un identificador anónimo de instalación y actualizar la declaración;
  atarlo a la cuenta es una decisión de producto, no un detalle técnico.
- **Pedido de Jorge (2026-10-13), para hacerlo junto con el login y Pexels:** contar **descargas,
  máquinas instaladas y actualizaciones instaladas**.
  - **Descargas:** ya se pueden leer.
    - GitHub da `download_count` por archivo del release (`gh api repos/bajoelabrigo/Flip/releases`).
      Al 2026-10-13 eran de 0 a 3 por versión, casi todas nuestras pruebas.
    - La Store tiene sus análisis en Partner Center.
    - Los registros de nginx del VPS cuentan los clics en «Descargar» de la web.
    - GitHub no separa instalación nueva de actualización: las dos bajan el mismo archivo.
  - **Máquinas y actualizaciones:** la app tiene que avisar a `api.getflipstudio.com` con un
    identificador **aleatorio y anónimo** (nada de la persona ni del equipo):
    - al instalarse (versión, Windows);
    - al actualizarse (de qué versión a cuál);
    - y como mucho una vez al día «sigo en uso», para contar las activas por día y por mes.
  - Con eso, un panel con instalaciones, activas, versiones en uso y actualizaciones aplicadas.
  - **Pendiente de Jorge:** confirmar «anónimo» y un interruptor «Enviar estadísticas anónimas» en
    Ajustes, activado por defecto. Hay que actualizar la política de privacidad y la declaración de
    la Store **antes** de publicarlo.

### 3. Pexels (stock de video y fotos)

- Ya estaba en la hoja de ruta: **requiere el backend** porque **la clave de API nunca va dentro
  del `.exe`** (es una regla que no cambia). La app le pide al backend, el backend firma con la
  clave y devuelve los resultados.
- Hay que decidir dónde se guarda lo descargado y si cuenta contra la cuota de Pexels por usuario
  o global.
- **Ojo con la licencia de Pexels**: permite uso gratis, pero no revender ni redistribuir el
  material como stock; conviene leerlo antes de exponerlo como herramienta.

### Orden sugerido

1. **Levantar `api.getflipstudio.com`** con HTTPS y una base mínima: es el bloqueante de los tres.
2. **El identificador anónimo de instalación** (lo más pequeño, y obliga a resolver la parte
   legal de la ficha).
3. **Pexels**, que solo necesita la clave en el servidor.
4. **Las cuentas de Google**, que son las que más piezas tienen (OAuth, PKCE, sesión, refresco).


---


---

### 0.9.7 en curso (2026-10-13)
- Rama `flip/v0.9.7`, PR #12 en borrador; versión 0.9.7 en `CMakeLists.txt`; notas en
  `release-notes/0.9.7.md`.
- Los 14 puntos que encontró Jorge están hechos y probados en ventana con el portable de CI.
- **Falta:**
  - el OK de Jorge;
  - merge, tag y release;
  - el MSIX, después de que la Store apruebe la 0.9.6;
  - las notas de la Store para la 0.9.7.
- **Editor web:** rama `web/jorge-0.9.7` en `flipstudio-app`, probada en Chrome y **sin desplegar**.
  Incluye:
  - menú «⋯» de audio;
  - fotos en la pista de video;
  - pista nueva al arrastrar;
  - máscara de texto;
  - temas de color;
  - paso de sección con la rueda;
  - la escala fija al arrastrar (antes el clip salía disparado).
- **Segunda tanda (2026-10-13, tarde)**, también en la web:
  - fotos y videos en cualquier pista que no sea de audio;
  - candado de pista;
  - en los catálogos, la rueda pasa a la siguiente categoría;
  - Video › Máscara como en CapCut, con la pluma que agrega y borra puntos;
  - Retoque con fotos;
  - iconos en las acciones;
  - menú de la flecha con Seleccionar, Dividir y Seleccionar hacia la izquierda o la derecha;
  - Quitar fondo y Recortar para fotos en la barra.

  Las miniaturas de Retoque las renderiza la propia app (`resources/retouch/README.md`; la foto es CC0).
- **Tercera tanda (2026-10-13, tarde)**, también en la web:
  - fundido automático al montar el borde de un clip sobre otro, como en Sony Vegas
    (`AppController::autoCrossfadeFor`, solo con «Permitir superposición» apagado);
  - capa de ajuste en la barra por defecto; la web estrena las suyas (clip con `adjust: true`,
    `drawAdjustment` en `render/compose.ts`);
  - agrupar en la web (Ctrl+clic y Ctrl+G, por `link`);
  - archivos que faltan como en Premiere: marca «Falta el archivo», «Buscar archivo perdido…» y
    el diálogo al abrir (`MediaBinController::relinkMissing` / `relinkMissingInFolder`,
    `MissingMediaDialog.qml`; en la web, `MissingMediaDialog.tsx`).
  - En escritorio ya había agrupar: «Crear compuesto», «Transformar juntos» (Ctrl+G) y «Vincular».
- Jorge pidió (2026-10-13) probar todo y, si funcionaba, **publicarlo todo**.
- **Jorge tiene el espacio de trabajo fijado en «Horizontal»** (`ui/workspaceLayout`). Por eso un
  video 9:16 no cambiaba de diseño solo; ahora sale el botón «Espacio vertical».


---

### 0.9.8 PUBLICADA (2026-10-13, noche): capas de ajuste profesionales y LUT
- Rama `flip/v0.9.8` (escritorio) y `web/0.9.8` (editor web). Notas en `release-notes/0.9.8.md`.
- Jorge pidió (con dos documentos) capas de ajuste "profesionales" y un sistema de LUT, **por etapas**,
  **probando cada cambio** y **compilando el escritorio una sola vez al final**.
- Hecho, en las dos:
  - capa de ajuste con interruptor (`Clip::disabled` / `off` en la web), nombre, intensidad animable,
    mezcla y aviso cuando no cambia nada; «Luz suave» en escritorio;
  - Blancos, Negros y Desvanecer en `color.basic` / `adjust_basic`; números que se escriben;
  - LUT: `core/CubeLut` + efecto `effects/color_lut` (la textura sale del parámetro de archivo:
    `GpuEffectTextureSpec::fromParameter`, `lutTexture` en `GlRuntime`); biblioteca en
    `AppData/luts`; búsqueda por nombre (`CubeLut::resolve`); seis looks generados por
    `tools/luts/make_luts.py` (también copiados a `flipstudio-app/public/luts`).
    Web: `effects/cubeLut.ts`, `lutStore.ts` (IndexedDB `flipstudio-luts`, clave por contenido),
    textura 3D en `gl.ts`;
  - grano de película y viñeta ajustable (escritorio); la web ya los tenía;
  - el panel derecho, al bajar, recorre las páginas de la pestaña antes de la siguiente.
- **Máscaras de capa** (tercer documento de Jorge): `Mask::expand`/`opacity` (animables),
  `MaskShape::LinearGradient` ("gradient"), `Clip::extraMasks` + `maskFocus` (la máscara enfocada es
  la que editan el panel, el visor y "mask.<key>"), `Clip::masksLimitEffects` (las máscaras de un clip
  limitan sus efectos: `buildLayerTarget` mezcla por cobertura en vez de recortar). Web: `Clip.masks`
  (pila), `masksLimitEffects`, `MaskHandles.tsx` en el visor.
- Probado en ventana con el portable de CI (run 38464105571) y por píxeles con capturas reales.
- **Publicada** a pedido de Jorge («publica»): PR #13, tag `v0.9.8`, editor web desplegado (`flipstudio-app`
  `main` = `web/0.9.8`), novedades 0.9.8 en la web y la portada con `assets/shot-flip-text.webp` (Jorge no quiere
  su foto en la portada). Notas de la Store en `docs/store-listing.md`. **Falta:** el MSIX, cuando la Store apruebe.
- Segunda tanda del mismo día:
  - capa de ajuste desde el **+** (`NewTrackMenu`) y con clic derecho sobre foto, video o texto;
  - Texto (panel izquierdo) con `CategoryScrollOn`, y la rueda espera a que pare tras cada cambio (`settling`);
  - Ajustar › Máscara con `MaskShapeTiles.qml` (compartido con Video › Máscara).
- **Auditoría de «Crear composición»:** es una secuencia anidada (un solo nivel, instancias compartidas). Antes y
  después, deshacer, rehacer, guardar y reabrir, y exportar con y sin composición dan lo mismo al píxel. Se corrigió
  dónde queda: ocupa el lugar de la pista más baja de la selección y quita las pistas que deja vacías.
- **Para la 0.9.9:** traducir «Tipo: composite» en General (sale en inglés).
- **Límites conocidos:** en la web los parámetros de los efectos no se animan (solo la intensidad de
  la capa); los LUT importados en la web viven en ese navegador (se reconocen al volver a importar el
  mismo archivo).


---

### 0.16.0 PUBLICADA (2026-10-18) — Menú como en Filmora y CapCut
- Rama `flip/v0.16.0` → **PR #23** → `main`; **tag `v0.16.0`**. Release (run 39108213510) con instalador, portable y
  `SHA256SUMS`; copia en `versiones\FlipStudio-0.16.0` (hashes comprobados). Novedades de la web desplegadas
  (`flipstudio-web` `15d44`). MSIX: `msstore.yml` run 39111195833 → `tienda\FlipStudio-Store\paquete-0.16.0`.
- **Menú arriba** (`AppMenuBar.qml`, Windows/Linux; macOS sigue con su menú nativo en `Main.qml`): Archivo, Editar,
  Herramientas, Ver, Avanzado, Ayuda; cada entrada es una acción que ya existía, con su atajo
  (`EditorState.shortcutFor`). Junto al menú, Ajustes/Extras/Agente solo con icono; el botón Stock de la cabecera se
  oculta (Stock está en la fila de categorías).
- **Fila de categorías** sobre el panel de recursos (`AssetsPanel.qml`: `categories`, `showCategory`,
  `lastTabInCategory`): Medios (Medios, Escenas), Stock, Audio (Música, Efectos de sonido, Voz, Efectos de audio),
  Títulos (Títulos, Subtítulos), Transiciones, Efectos, **Filtros** (LUTs = `FiltersTab.qml`, Efectos de color =
  `EffectBrowser` en la categoría `color`), Stickers (Pegatinas, Formas, Máscaras) y Plantillas (**Mis plantillas** =
  escenas de Stock y propias, **Plantillas de efectos**; `TemplatesTab.showModeChips`). La barra lateral lista las
  pestañas de la categoría con nombre y se oculta si hay una sola. En la hoja de Android no cambia.
- **Iniciar sesión para exportar y para Stock** (`SignInRequiredDialog.qml`, desde `EditorHeader.exportVideo`; en
  Stock también los efectos de sonido). Todo sigue gratis y el aviso lo dice primero. Una build sin cuentas exporta
  como antes. **Notas para la certificación cambiadas** en `docs/store-listing.md`.
- **Arreglos:** cerrar huecos al **borrar** (`deleteSelectedClip`, prueba `deleteRipplesFollowers`; reproducido en la
  0.15.0); el panel de propiedades ya no salta de página con la rueda (Jorge: confunde; el panel izquierdo sí sigue
  pasando de categoría); actualizaciones en cada arranque y cada 6 h (`UpdateChecker::scheduleStartup`).
- **Probado en ventana** con el portable (menús, categorías, Filtros, Plantillas, cerrar huecos, rueda, Exportar con
  sesión). En la prueba salieron y se arreglaron: **las tarjetas de LUT no recibían el clic** (Filtros y también
  Ajustar › LUT, o sea desde antes): ahora usan `TapHandler`/`HoverHandler` como `AssetDragSource`; los menús leían
  `EditorState.canUndo`, que **no existe** (es `undoAvailable`/`redoAvailable`; el menú de macOS tenía lo mismo).
- **Falta (Jorge):** TXT `version` = 0.16.0; subir el MSIX con las notas (712/1500) y las **notas de certificación
  nuevas**; si la 0.15.0 sigue en certificación, esperar o reemplazarla (entonces juntar las novedades de las dos);
  probar el aviso de inicio de sesión (cerrar sesión → Exportar → iniciar sesión → se abre Exportar).
- **Siguiente (0.17), pedido por Jorge:** marca «IA» + «?» en lo de IA que ya tenemos (local, sin internet);
  transiciones con IA (RIFE); texto con IA simple; panel izquierdo que abra con la fila de categorías completa;
  congelar fotograma y mover clip con cerrar huecos **como CapCut**; modo oscuro y pantalla de inicio **como
  Filmora** (colores medidos en sus capturas: paneles `#181c1f`, menús `#202427`, inicio `#0a0d0f`, acento turquesa
  `#55e5c5`; preguntar si el acento pasa a turquesa o queda el amarillo); **cerrar el editor vuelve al inicio**; y
  **todos los pendientes viejos** (traducir lo nuevo de la 0.16 a los otros idiomas y «Same as project» en Exportar,
  selector de idioma del primer arranque, contadores animados, las 9 pistas FMA, texto como máscara, quitar
  imperfecciones, voz con IA del editor web). Exportar 4K/8K: **probado por Jorge, funciona**. Regla de Jorge: si
  CapCut/Filmora ya resolvieron cómo se comporta algo, se copia.
- **Trampas nuevas:**
  - Con el editor de Jorge abierto, **no usar llamadas MCP** contra una app de prueba con ventana (`--mcp-stdio` se
    adjunta a «un editor abierto» y podría ser el suyo): armar el proyecto con `--headless` (`save_project`), abrir
    la prueba con ese archivo y manejarla solo con clics y capturas.
  - Restaurar el registro **sin la clave `account`**: importar la copia quitándole esa sección y borrar los valores
    nuevos (`recentMeta`), para no devolver un token de Google ya rotado.


---

### 0.15.0 PUBLICADA (2026-10-18) — Stock para creadores: 300 plantillas youtuber, contadores y kits
- Rama `flip/v0.15.0` → **PR #22** → `main`; **tag `v0.15.0`**. Release publicado (run 39094220184) con instalador,
  portable y `SHA256SUMS`; copia en `versiones\FlipStudio-0.15.0`. **MSIX** en
  `tienda\FlipStudio-Store\paquete-0.15.0\FlipStudio-0.15.0.0-x64.msix` (run 39094247870). Novedades de la web
  desplegadas (`flipstudio-web` commit `248aa`).
- **CI:** dos ensayos en verde sobre la rama (39082599750 y 39093137986: compilación + 16 suites + instalador y
  portable). **Ojo:** el run del tag tardó más de una hora en el paso `Build` (caché de dependencias fría); no es un
  fallo, pero no asustarse.
- A: menú de Stock con chips bajo «Todos» (`MarketTab.qml`, `CategoryScrollOn` en `StockBrowser.qml`), hover en
  todas las tarjetas, **Halloween fuera** (índices, generadores, kit, temporada del servidor; lo borrado está en
  `tienda\plantillas\quitado-halloween`; Día de Muertos se queda). Categorías nuevas `youtuber` y `counter` con su
  nombre en `SceneTemplateCatalog.cpp` y su traducción.
- B: **300 plantillas de estilo youtuber** (categoría `youtuber`; miniaturas en `thumbnail`, intros y finales en
  `intro`/`outro`). C: 43 sonidos, 40 superposiciones ×2 y 24 marcos para la cámara, 23 transiciones, 20 contadores
  y 24 tercios de redes. D: 29 kits en `tools/stock_kits/kits.py` (los 390 elementos existen en el índice final).
- **Auditoría de marcas de las fotos de muestra: TERMINADA.** 781 fotos revisadas una por una entre 19 tandas de
  agentes, **46 fotos más bloqueadas** en `kit.BLOCKED` (Costa, Toyota, Apple, Dell, Disney/Mickey, Adidas, Schwinn,
  SHUA, Ibanez, Gretsch, Shure, Puma, THRASHER, Ruffino, matrículas…) y **177 cambios de foto** en los módulos con
  `fix_blocked_samples.py`; tarjetas rehechas (`stale_renders.py` da 0 desactualizadas) y `check_blocked.py` prueba
  que ninguna plantilla usa una foto bloqueada. `merge_audit.py --apply` vuelca los informes en `kit.py`.
  - **Un solo `BLOCKED`:** `templates_y2.py` tenía su propia lista y se desincronizaba; ahora es `kit.BLOCKED`.
  - **12 muestras eran PNG con extensión `.jpg`** (`friends-03` y `y6-h-hands-06` con alfa): las dos renombradas a
    `.png` (`sample_file()` prueba `.png` antes de `.jpg`) y diez reencodadas a JPEG. `read_image` se negaba a
    abrirlas y los agentes las saltaban.
  - Decisión de Jorge: kits de fecha **solo con calendario del hemisferio norte**; contadores **con cortes** (animar
    los números en el motor queda para otra versión).
- **i18n:** los 13 idiomas cubren 4.140 elementos y 151 categorías (`build.py --strict` sin faltantes), con la
  categoría `youtuber` y las 300 plantillas nuevas.
- **Contenido desplegado en el VPS** (`api.getflipstudio.com/plantillas/`, 5,5 GB): solo se subieron **1,6 GB
  (2.837 archivos cambiados)** con `tools/scene_templates/publish_delta.py` + `apply_delta.sh` (clon por enlaces
  duros, `tar --unlink-first` y swap de la carpeta entera). Comprobado en vivo con `verify_published.py`: 1.221
  plantillas (300 `yt-*`), zips y miniaturas idénticos byte a byte, packs al día, 29 kits, i18n 4.140 y cero
  elementos de Halloween.
- **Servidor `stock-0.15` DESPLEGADO** (PM2, health `{"ok":true}`): sin Halloween (temporada y sinónimo).
- **Trampa nueva:** `scp` a un **nombre que ya existe** en `/tmp` se queda escribiendo sin que el tamaño avance (el
  archivo viejo conserva tamaño y fecha). Subir con un nombre nuevo.
- **Jorge (2026-10-18):** TXT `version` = 0.15.0 (comprobado en DNS) y **MSIX 0.15.0 enviado a certificación**
  (la 0.14.0 ya estaba lista). `flipstudio-web` (`248aa`) y `flipstudio-api` `stock-0.15` → `main` (`a4a75`) en GitHub.
- **Aviso:** la sesión de Google de la app se cayó durante las pruebas (el servidor revoca la familia cuando llega un
  `refresh_token` ya usado, y las pruebas de ventana restauran el registro). Hay que **volver a iniciar sesión** con
  Google la primera vez que se abra la 0.15.0; no afecta a nada más.

