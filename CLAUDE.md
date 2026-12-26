# CLAUDE.md — Flip Studio

Este archivo es el **mapa del proyecto**: dónde vive cada cosa, en qué estado está y las
trampas que ya nos costaron tiempo. Mantenerlo al día al cerrar cada versión.

**Regla de idioma:** todo lo que lee Jorge (respuestas, resúmenes, notas de versión,
descripciones de la Store, textos de la app) va en **español**. El código, los comentarios
y los mensajes de commit siguen el estilo del archivo que se toca — el código de Drift está
en inglés y no se traduce.

---

## Los repos y la carpeta del proyecto

Todo vive en `C:\Users\bajoe\Downloads\FlipStudio` (ordenado el 2026-10-14):

| Carpeta | Qué hay |
|---|---|
| `codigo\` | Los repos: `Flip`, `flip-addons`, `flipstudio-web`, `flipstudio-app`, `flipstudio-api` |
| `secretos\` | Claves privadas (`addon-signing.key`, y los `.env` del servidor). Nunca se commitea nada de aquí |
| `tienda\FlipStudio-Store\` | Paquetes MSIX (`paquete-<versión>`), textos y capturas de la ficha |
| `versiones\` | Copias de cada versión publicada (`FlipStudio-<versión>`) y `FlipStudio-backup-releases` |
| `pruebas\` | Portables para probar en ventana (el ejecutable tiene que estar fuera del repo) |

Los portables de prueba viejos se borraron; las versiones publicadas siguen en los releases de GitHub.

**Desde el 2026-10-27 (C se llenaba):** `tienda\`, `versiones\` y `pruebas\` viven de verdad en `E:\FlipStudio\`
(disco interno «Nuevo vol»); en `Downloads\FlipStudio` quedan **uniones** (junctions) con el mismo nombre, así que
todas las rutas siguen valiendo. No borrar una unión con `Remove-Item -Recurse` (borraría lo de E): `cmd /c rmdir`.
El disco D es una partición de 0,9 GB: no sirve para guardar nada.

| Repo | Qué es | Dónde se publica |
|---|---|---|
| `Flip` | App de escritorio (Qt/C++, fork de Drift) | GitHub `bajoelabrigo/Flip` — releases + Store |
| `flip-addons` | Recetas y empaquetador de los extras (privado) | Paquetes al release `packages` de `flipstudio-extras` |
| `flipstudio-web` | getflipstudio.com (privado) | VPS `holyvps` con `deploy/deploy.sh` |
| `flipstudio-app` | El editor web de `/editor/` (AGPL) | VPS, con su propio `deploy/deploy.sh` |
| `flipstudio-api` | `api.getflipstudio.com` (privado): cuentas de Google, estadísticas de instalación, stock de Pexels y Pixabay. Express + MongoDB Atlas (clúster propio `cluster0.jsfmxek`, base `flipstudio`; la cadena está en `secretos\api-claves.txt`), sobre el modelo de holyapp (`Downloads\chat-app`) | VPS `holyvps`, PM2 + nginx |

**Claves y secretos:** `Downloads\FlipStudio\secretos\addon-signing.key` (Ed25519, la
privada; la pública está en `Flip/src/engine/AddonSigningKey.h`). Nunca se commitea.

**Reglas que no cambian:**
- Los nombres internos de Drift (`drift::`, `DRIFT_*`, módulo QML `Drift`, `.drift`,
  `.driftfx`) **no se renombran**: así se pueden traer las mejoras de Drift.
- La clave de firma de Drift (`CutWire`) ya no se usa; los extras se firman con la nuestra.
- Lo de pago vive en servidores propios; las claves de API nunca dentro del `.exe`.
- Antes de publicar algo, compilarlo y probarlo en Windows.
- **REGLA (Jorge, 2026-11-06): antes de CADA compilación en GitHub, `pwsh tools/precheck.ps1`** (traducciones con
  lupdate y sintaxis de los QML tocados; un minuto). Un fallo de Translations costaba una hora de compilación. Y desde la
  0.30.2 el trabajo de Windows sube el instalador y la portable aunque falle una prueba (falla al final): se puede seguir
  probando en ventana mientras se arregla la prueba; un release nunca se publica con una prueba en rojo.
- **REGLA (Jorge, 2026-10-22): todo cambio o actualización se comprueba EN VENTANA antes de publicar**, viendo con
  los propios ojos que quedó como queremos: abrir cada panel o función que toca el cambio, comprobar que se vea
  lo que tiene que verse, hacer clic y ver el resultado en la vista previa. Las hojas renderizadas, el MCP sin
  ventana y las pruebas de CI **no** lo reemplazan (la 0.20.0 salió con Texto › Animación vacío por eso).
  Portable en `pruebas\`, `tools/e2e/shot.ps1` y `click.ps1` por pid, errores de QML con
  `-RedirectStandardError`; copia del registro antes y restaurarla después.

---


## Estado (actualizado 2026-12-17)

La historia de cada versión (0.9 → 0.31, Stock, web, Academia) está en `docs/historia.md`; las trampas que salieron
en cada versión, en `docs/trampas-versiones.md`. Cada versión tiene además su `docs/plan-<versión>.md`.

- **Reels virales 25–59 terminados (2026-12-26)**, en las dos apps y en es/en: `E:\FlipStudio\Virales`, estado en `docs/plan-virales.md`. Esperan a Jorge: Android 0.1.12 (`pruebas\android\play-0.1.12`) y escritorio 0.37.1 (rama `flip/v0.37.1`, MSIX en `paquete-0.37.1`, sin PR ni tag).
- **App de Android (2026-12-09, en curso):** rama `android/app` de `flipstudio-app`, worktree `codigo\flipstudio-android`, plan y estado en su `docs/plan-android.md`. Capacitor 8, Android 7+; celular estilo CapCut, tablet acostada = escritorio (1600 de ancho). Exporta H.264, botón Atrás, copia de los proyectos en archivos propios (el WebView desaloja IndexedDB con el teléfono lleno). APK de prueba en `pruebas\android`. Probar: BlueStacks (adb 127.0.0.1:5555, activado en `bluestacks.conf`) y el emulador Pixel_9. Desde el 2026-12-11 todo Stock (VFX, kits) abre y exporta en el celular. Falta: huecos de foto negros, lo de AE, Play Store.
- **0.36.0 lista y en main (PR #77), sin publicar** (Jorge, 2026-12-18: el MSIX sale con más cambios): rampa en su lugar, títulos en el idioma de la app, recorte más rápido, MCP; notas en `release-notes/0.36.0.md` y `docs/store-listing.md`. Al publicar: tag v0.36.0 (se quitó), release y MSIX. Hermes la está publicando (2026-12-18). Stock ya subido el 2026-12-18: `textos.plantillas` 1.3.0 (inglés) y `musica.libre` 1.1.0 («⚠ YouTube» en Krux).
- **Publicada 0.35.0** (2026-12-17, PR #76, tag v0.35.0; worktree `codigo\Flip-035`, `docs/plan-0.35.md`): MCP para editar por lo que se dice (frases, corregir transcripción, subtítulos en pausas, plantillas de una vez, música completa, revisión antes de exportar), `shift_after`, `inspect` por tramo, `normalize_volume` con limitador, voz local a -16 LUFS. MSIX en `tienda\FlipStudio-Store\paquete-0.35.0`; notas para la Store en `docs/store-listing.md`; Jorge lo subió a Partner Center junto con la 0.34.0, que no estaba aprobada (2026-12-17, notas de las dos); aprobada y TXT `version` = 0.35.0 en vivo (2026-12-18). Hermes (modelo local) maneja Flip por MCP: `E:\FlipStudio\Hermes\HERMES-Flip.md`.
- **Publicada 0.34.0** (2026-12-16, PR #75, tag v0.34.0; worktree `codigo\Flip-034`, `docs/plan-0.34.md`): plantillas que se mantienen en pantalla, sonido y huecos opcionales, volver al video; videos largos, transcripción rápida, «Quitar silencios» y «Cerrar huecos» corregidos. MSIX en `tienda\FlipStudio-Store\paquete-0.34.0` y OneDrive; Jorge lo subió a Partner Center (2026-12-16); falta poner el TXT `version` = 0.34.0 tras la aprobación. Subidos a Stock el 2026-12-16 los 93 paquetes con las fotos dentro de su forma (solo esos, sobre el catálogo en vivo; carpeta anterior en el VPS: `flipstudio-templates.antes-fotos`). Ojo: `publish.py` arrastraría `ytb-buscador`, que no está publicada.
- **Publicada 0.33.0** (2026-12-14, PR #73, tag v0.33.0; worktree `codigo\Flip-033`, `docs/plan-0.33.md`): MCP para hacer reels con Claude: `check_safe_zones`, grabar la ventana (`start_ui_recording`), `$ref` en `apply`, alias `flipstudio` en el MSIX y plugin `plugin/flip-studio` (skills `reel-flip`, `guia-de-estilo`, 7 comandos; marketplace en la raíz). MSIX en `tienda\FlipStudio-Store\paquete-0.33.0`; falta que Jorge lo suba a Partner Center y ponga el TXT `version` = 0.33.0. **0.33.1 publicada** (2026-12-14, PR #74, tag v0.33.1): voz local gratis por MCP (`local_tts_generate` y compañía, `src/mcp/McpLocalVoice.cpp`; `get_job` devuelve `{seconds, path, sentences}`). MSIX en `tienda\FlipStudio-Store\paquete-0.33.1` (reemplaza al de la 0.33.0: subir solo este, con las notas de las dos); Jorge lo subió a Partner Center (2026-12-14); falta poner el TXT `version` = 0.33.1 tras la aprobación.
- **Promoción (2026-12-14):** `docs/plan-promocion.md`. Píxel de Meta en vivo en getflipstudio.com (aviso de cookies), Metricool conectado por MCP, US$150/mes en Meta Ads (EE. UU. + LatAm). Nada se publica ni se programa sin el «sí» de Jorge a cada tanda.
- **Publicada 0.32.10** (2026-12-08, PR #70, tag v0.32.10; worktree `codigo\Flip-0322`): chequeo en ventana de todo lo que trae la app (no Stock): 101 efectos, 39 transiciones, LUT y Filtros, 23 plantillas de efectos, 147 efectos de audio (`docs/plan-0.32.10.md`). Arreglos: Dibujo a lápiz, Bokeh, Bisel, Barrido izq/der al revés, Deslizar con onda, Girar, Color de cabello desde Efectos, plantillas con recorte reusan el recorte, Distorsión de Señor oscuro. MSIX en `tienda\FlipStudio-Store\paquete-0.32.10`; falta que Jorge lo suba a Partner Center (si la 0.32.9 no se subió, va junto) y ponga el TXT `version` = 0.32.10.
- **Publicada 0.32.9** (2026-12-07, PR #69, tag v0.32.9; worktree `codigo\Flip-0322`): chequeo de edición en ventana de las 1221 plantillas de Stock que no son kit ni fx-*, horizontal y vertical (`docs/plan-0.32.9.md`). Arreglos: título a dos líneas arriba se corre dentro del cuadro, campo con el texto de otro no desaparece del panel, título largo no crece bajo la foto de al lado. Ningún paquete cambió (nada que subir a Stock). MSIX en `tienda\FlipStudio-Store\paquete-0.32.9`; falta que Jorge lo suba a Partner Center y ponga el TXT `version` = 0.32.9.
- **Publicada 0.32.8** (2026-12-05, PR #68, tag v0.32.8; worktree `codigo\Flip-0322`): títulos largos a dos líneas, títulos letra a letra (fx-y92) reescribibles (un texto largo se corre hacia adentro y va a nivel, `retitleLetters`), copias de texto siguen a su campo. 200 proyectos más y chequeo en ventana de TODOS los kits (YouTube, Instagram, TikTok) y los 775 fx-*, horizontal y vertical: 0 errores (`docs/plan-0.32.8.md`). 31 paquetes subidos a Stock. Quitar el fondo de los tit* se descartó (Jorge). MSIX subido y TXT `version` = 0.32.8 puesto por Jorge (2026-12-06); la 0.32.7 nunca fue a la Store (sus notas van juntas).
- **Publicada 0.32.7** (2026-12-05, PR #67): 100 proyectos de prueba, MCP de plantillas (`template_info`, `fill_template_slot`, `set_template_text`, `apply_effect_preset`).
- **Publicada 0.32.6** (2026-12-05, PR #66, tag v0.32.6; MSIX en `tienda\FlipStudio-Store\paquete-0.32.6` y OneDrive; falta que Jorge lo suba a Partner Center y ponga el TXT `version` = 0.32.6): textos largos en tercios y títulos, tamaño del texto en el panel Plantilla, «Principal» en Medios y vistas previas de Stock en caché. Las vistas previas de Stock ya están aligeradas en el servidor.
- **Publicada 0.32.5** (2026-12-04, PR #65, tag v0.32.5): una plantilla estirada se repite (`Clip::repeat`, `nestedTimeUs`), Plantillas › Mis plantillas abre con todas y borra, y las copias decorativas de un título siguen al texto. MSIX en `tienda\FlipStudio-Store\paquete-0.32.5` y OneDrive; Jorge lo subió a Partner Center (2026-12-04).
- **Publicada 0.32.4** (2026-12-03, PR #64, tag v0.32.4; incluye la 0.32.3, que nunca fue a la Store): máscaras de revelado que no cortan un texto más largo y las plantillas «Suscríbete en la página» toman el video de la línea de tiempo (`slotFromTimeline`). MSIX en `tienda\FlipStudio-Store\paquete-0.32.4` y OneDrive; en la Store desde el 2026-12-04, TXT `version` = 0.32.4 en vivo.
- **Stock en tu idioma:** `sampleTexts` en cada template.json (15 idiomas) y tarjetas `*-es` (render_lang.py en `Flip-032-vfx/tools/scene_templates/sample_texts`); tras rehacer plantillas: `inject.py` y `render_lang.py`. Subidas y servidor (flipstudio-api eb33e) desplegado el 2026-12-03.
- **Chequeo en ventana de todo Stock (2026-12-03):** 1624 kits y 775 fx-* (son 775, no 776) pasados por la 0.32.4 en los dos
  formatos. Textos de ejemplo en `Flip-032-vfx/tools/scene_templates/sample_texts/`: `phrases_es.txt` (frases enteras), `words_es.txt`
  (palabra más corta), `fit_boxes.py` (caja tan ancha como su barra). **Tras rehacer una plantilla:** `inject.py`, `fit_boxes.py --write`,
  `render_lang.py`.
- **Publicada:** 0.32.2 (2026-12-01, PR #60, tag v0.32.2): transiciones al mejor corte como CapCut (las de la app, de
  Stock y las líquidas `scene:<id>`, con `cutSec` en template.json), sección «Líquidas y VFX», borrar en Stock ›
  Plantillas › Mis plantillas. MSIX en `tienda\FlipStudio-Store\paquete-0.32.2` (la 0.32.1 ya estaba en Partner Center);
  Jorge lo subió a Partner Center y el TXT `version` = 0.32.2 está en vivo (2026-12-02). Worktree `codigo\Flip-0322`.
- **CI de Linux roto:** el `.tgz` de ONNX Runtime 1.27.0 para Linux da 404 (el repo de Microsoft ya no responde) y el
  espejo `deps-onnxruntime` solo tiene el de Windows: la prueba Tests no configura. Windows compila y prueba bien.
- **VFX y Videos de base:** rama `flip/v0.32-vfx`, worktree `codigo\Flip-032-vfx`. **Los 40 videos de base, terminados
  y en Stock (2026-12-02, 776 fx-*); **todas las segundas pasadas terminadas y subidas el 2026-12-02.** Quedan solo detalles finos anotadas en `docs/videos-base-estado.md` de ese
  worktree (método: `tools/scene_templates/DRAWING_BRIEF.md`). Nada nuevo de VFX en Stock sin Jorge.
- **Editor web:** congelado (solo arreglos; empuja a instalar la app). Rama viva `web/kits-escritorio`.
- **Pendiente de Jorge:** pagos y tiendas de usuarios al final de todo; todo Stock gratis hasta entonces.

### Ahorro de saldo (Jorge, 2026-11-17)
- Como mucho 3–4 agentes a la vez, y ningún agente lanza los suyos.
- Commit después de cada elemento o tanda; al llegar el aviso de límite: no lanzar más, commit, actualizar el
  archivo de estado.
- Las tandas pesadas, justo después de que se reinicia el límite de 5 horas.
- Este archivo se carga en cada mensaje: mantenerlo corto (estado vigente y trampas); lo cerrado va a
  `docs/historia.md`.

## Historia (movida a `docs/historia.md`)

Lo cerrado de las 0.9.x, el plan de cuentas/instalaciones/Pexels del 2026-10-13 y la investigación del panel
en inglés están en `docs/historia.md`; aquí quedan solo el estado, las trampas vigentes y la rutina.

## Rutina de publicación (lo que funcionó en la 0.9.2)

1. **Compilar y probar antes de etiquetar.** `gh workflow run build.yml --ref <rama> -f
   platforms=windows` para un ensayo; el tag es público en cuanto termina `release.yml`.
2. **Extras, en este orden y no en otro:** subir los `.driftpkg` al release `packages`
   **primero**, y solo después copiar `flip-addons/dist/index.json` a
   `flipstudio-web/addons/index.json` y desplegar. El índice apunta a las URLs de los
   paquetes: publicarlo antes deja 404 para todos.
3. **PR a `main`** (patrón de la casa: rama `flip/vX.Y.Z` → PR → merge).
4. **Tag `vX.Y.Z`** y push: `release.yml` se dispara solo, verifica que el tag coincida con
   `project(... VERSION ...)` de `CMakeLists.txt` y que exista `release-notes/<version>.md`,
   compila y publica el release.
5. **MSIX:** `gh workflow run msstore.yml --ref main -f ref=vX.Y.Z -f version=X.Y.Z.0`, y
   bajar el artefacto a `FlipStudio-Store\paquete-<version>\`.
6. **Jorge:** cambiar el TXT `version` en el DNS (Hostinger) y subir el MSIX a Partner
   Center. Recordar que el campo "Novedades de esta versión" tiene **límite de 1500
   caracteres**.

Los textos de la ficha de la Store están en `Flip/docs/store-listing.md` (hay que
actualizarlos en cada versión: la sección de notas todavía decía 0.8.1 al cerrar la 0.9.2).

---

## Pruebas

**Arnés sin ventana** (`Flip/tools/e2e/`, ver su README): `mcp_e2e.py` corre una lista de
llamadas JSONL contra `flipstudio.exe --headless --mcp-stdio` y guarda cada respuesta.
`calls_four.jsonl` es la comprobación de humo de las cuatro secciones de video.

- **Correrlo sin sandbox de archivos.** Los sidecars (mattes del recorte, `facetracks`)
  van a `%APPDATA%\Flip Studio\Flip Studio`, y bajo un sandbox de archivos `avio_open`
  falla con `Permission denied (error -13)`. Eso **no** significa que la función esté rota.
- **Mover `APPDATA` no sirve:** Windows resuelve esa carpeta por la API del shell, no por
  la variable de entorno.
- Los modelos no van dentro del ejecutable: `--stage` apunta a
  `flip-addons\build\stage` y exporta los `DRIFT_*_MODEL_DIR`.
- `sam2_full.py` reproduce el pipeline de SAM 2.1 entero en ONNX Runtime, sin la app: sirve
  para separar "el export está mal" de "la orquestación C++ está mal".

---

## Trampas que ya nos costaron tiempo

**En QML, una propiedad no puede llamarse `on` + Mayúscula** (`onPage`, `onLine`…): QML la toma como manejador de señal y su enlace no se recalcula, sin dar ningún error (0.26: las Preferencias salían en blanco por `onPage`). Usar otro nombre (`pageMatches`). Para probar QML suelto: `.qtmingw\6.10.3\mingw_64\bin\qml.exe` con `QT_QPA_PLATFORM=offscreen` y `console.log` (los tipos de Drift no cargan: simularlos).

**En QML, una función no puede llamarse como una propiedad del tipo** (`anchors`, `width`, `x`, `data`…): la propiedad
gana y la llamada da «Property 'anchors' … is not a function» sin romper nada más (0.26: el gráfico de Curvas salía
vacío). Usar otro nombre (`keyPoints`).

**Pruebas con clics simulados y los bordes de los paneles:** un `SplitView` arranca el arrastre en el borde que tiene
el puntero **real** encima, aunque el clic simulado sea en otro lado. Si el ratón de Jorge quedó sobre un borde, los
clics de prueba mueven los paneles (y el espacio de trabajo queda «editado»): no es un fallo de la app.

**Un manejador de señal en un objeto que no tiene esa señal tumba la app al arrancar, y nada lo avisa antes.** En la
0.26 `472fe` puso `onEntered` en las tarjetas de Medios (que son el origen del arrastre, no un `DropArea`): el CI
compiló y pasó las pruebas, `qmllint` no dijo nada, y el portable se cerraba al abrir («Cannot assign to non-existent
property "onEntered"», visible solo con `-RedirectStandardError`). Por eso cada build se abre en ventana antes de
seguir probando, aunque el cambio parezca de una línea.

**Un menú QML hecho con `createObject(null)` se borra solo estando abierto** (el menú de composiciones se cerraba): darle siempre un padre.

**El resultado de una compilación se mira con `gh run view <id> --json conclusion`,** no con el código de salida de la tarea que la espera: una salió «bien» con una prueba en rojo.

**Vistas previas de Stock: mp4 con `-movflags +faststart` y menos de ~500 KB;** sin eso tardan en empezar.

**Pruebas por MCP en ventana: una sola a la vez.** `--mcp-stdio` se conecta a cualquier editor abierto: una pasada vieja que seguía viva
metió sus plantillas en la nueva y hubo que repetirla. Antes de lanzar, mirar los procesos `bash`/`py`. Además, la app de prueba
sobrescribe `%APPDATA%\Flip Studio\Flip Studio\recovery\autosave.json`: guardar el de Jorge antes.

**El texto se pinta dentro de su caja y necesita un 3 % de aire:** una caja igual de ancha que el texto le corta la última letra, y más si
las letras se separan o crecen al animarse (`fit_boxes.needed`).

**`tools/precheck.ps1` da «Acceso denegado»:** `lupdate` no puede escribir si se lanza desde dentro del repo. Hay una copia fuera, en `E:\FlipStudio\pruebas\lupdate-fuera`: correrla con las mismas opciones sobre copias de `i18n\*.ts`.

**En los `<<'E'` de la consola Bash, `\\` llega como `\`:** un script de Python con `\\n` dentro sale roto. Escribirlo con Write.

**Las vistas previas de Stock se renderizan con la app que diga `--exe`.** `build.py` tenía por defecto la portable 0.14, que no pinta las partes de forma: durante días `build_vfx.py` sin `--exe` dejó tarjetas y vistas previas de los efectos sin líquido (solo el texto), aunque la plantilla instalada se veía bien. Desde el 2026-12-03 `build_vfx` usa la 0.32-pasar, avisa «BLACK PREVIEW» y `render_gap.py` compara dibujo y render.

**Python en Windows escribe CRLF.** `open(p, "w")` traduce `\n` a `\r\n`: un script que reescribe un `.qml` o `.py`
lo deja entero como cambiado. Usar `newline=""` (o `sed -i`), y pedirlo a los agentes. (Este `CLAUDE.md`, en cambio,
está en CRLF en la copia de trabajo: respetar el fin de línea del archivo.)

**Varias tandas de plantillas en paralelo:** el render usa una sola app y el registro compartido; `build.py` toma
`renderlock.exclusive()` (un candado entre procesos) y `fetch_samples.py --themes <json>` baja fotos por tanda con el
mismo candado. Registrar los módulos de cada tanda antes de lanzar a los agentes (si no, todos editan
`templates.py`), y no tocar `kit.py` mientras rendericen.

**El aviso de actualización espera 24 h y no reintenta.** `UpdateChecker::scheduleStartup()` mira
`updates/lastCheck`: si la última comprobación fue hace menos de un día **no pregunta** (solo vuelve a anunciar lo
que ya sabía), y `lastCheck` se guarda aunque el TXT todavía devolviera la versión vieja por la caché de DNS. Síntoma:
Jorge cambia el TXT `version` a la versión nueva, abre la app y no le sale nada; y así seguirá hasta el día siguiente.
Lo que funciona: **Ajustes › Actualizaciones › «Buscar ahora»** (`Updates.checkNow()`, que se salta la espera). Si
acaba de cambiar el TXT, antes `ipconfig /flushdns` (Windows cachea el TXT con su TTL). El aviso de la barra admite
una comprobación manual y, si falla, deja el motivo en `Updates.status`.

**Fotos de Pexels con marcas:** casi todas las de gimnasio, deporte y aparatos traen logos (Nike, Puma, Under Armour,
Apple, Samsung…). Revisarlas a tamaño completo, no en la hoja de contacto.

**Colores de 8 dígitos en QML son `#AARRGGBB`, no `#RRGGBBAA`.** `Theme.scrimColor`, `scrimStrong` y `waveformColor` venían de Drift al revés (transparentes o amarillos); corregidos en la 0.12.0 (`a8d9d`). Al escribir un color con alfa, el alfa va primero.

**Restaurar el registro tras una prueba puede cerrar la sesión de Google de Jorge.** El servidor rota el token de
refresco en cada uso y, si llega uno ya usado, cierra toda la familia (2026-10-14 22:34 UTC pasó). Si la app de
prueba usó la cuenta (Stock, Mi cuenta), exportar `HKCU\Software\Flip Studio\Flip Studio\account` **después** de la
prueba, restaurar la copia y volver a importar esa clave. Comprobar en Mongo (`sessions`, `revokedAt`) si hay dudas.

**`reg export … /y` desde el Bash (Git Bash) falla** con «sintaxis incorrecta»: msys convierte `/y` en una ruta y no
queda copia. Hacer la copia del registro **desde PowerShell** y comprobar que el archivo existe antes de lanzar la app.
Y `flipstudio.exe --headless --mcp-stdio <proyecto>` arranca con la línea de tiempo vacía: abrir el proyecto con la
llamada `load_project`.

**La app escribe en el registro de Jorge aunque se lance para pruebas, incluso sin ventana:** anota el proyecto
de prueba en `recentProjects`/`lastSessionPath` y guarda preferencias. Quitar solo `mcp/startOnLaunch` no basta:
con la app cerrada, `reg delete "HKCU\Software\Flip Studio" /f` y `reg import` de la copia, y comparar el
`reg export` con la copia. Borrar también la carpeta del proyecto de prueba en `%APPDATA%\Flip Studio\Flip Studio\projects`.
`mcp_e2e.py` acepta además `--keep` (deja la ventana abierta), `--attach <pid>` (sigue en esa ventana) y
`click` con `"button": "right"`.

**Probar la interfaz en ventana sin tocar el mouse de Jorge:** `mcp_e2e.py --window` abre el editor con
el proyecto, se conecta a él (`--mcp-stdio` sin `--headless` se *adjunta* a un editor abierto) y acepta
las pseudo-llamadas `screenshot` (PrintWindow: solo la ventana, nunca el escritorio), `click` y
`wheel` (mensajes enviados a la ventana, coordenadas de la captura). Necesita **Acceso de agente**
encendido (`mcp/startOnLaunch = true` en el registro): encenderlo solo con copia del registro y
restaurarlo al terminar. Nunca usar capturas de pantalla completa: una vez salió el navegador de Jorge.
- Para preparar proyectos de prueba: `load` acepta un `.json` con el documento (Project::toJson); el
  `.drift` es "DRIFTPRJ" + cabecera de 52 bytes + manifiesto zstd con `document`.
- Las pruebas de GPU de `tst_engine` se **saltan en CI** (Linux sin GPU): lo de GPU se verifica con
  capturas `capture full:true` del ejecutable real en Windows.

**«No se pudo abrir el navegador» al iniciar sesión con Google (2026-10-14).** En el equipo de Jorge ninguna
app abría `accounts.google.com` (Flip, Antigravity, el plugin de YouTube de OBS): `ShellExecute` daba error 2
solo para dominios de Google. Causa: un **Subsistema de Windows para Android** roto (registrado, sin archivos)
reclamaba 64 dominios como «app para sitios web»
(`HKCU\Software\Classes\Local Settings\…\SystemAppData\<paquete>\AppUriHandlers`). Se desinstaló con
`Remove-AppxPackage` y volvió a funcionar. Para otros usuarios, `AccountController::openBrowser` abre el
navegador predeterminado directamente (`AssocQueryStringW`) si `QDesktopServices` falla, y ofrece «Copiar el
enlace». Pistas para diagnosticar: las capas implícitas de Vulkan (OBS, TikTok LIVE Studio) se inyectan en toda
app que usa la GPU, pero **no** eran la causa.

**Nada que se lance desde `Flip\.e2e-app` puede escribir archivos.** Le pasa incluso a la 0.9.6
copiada ahí, y aunque se lance sin sandbox o desde una tarea programada. No es la app: el
ejecutable tiene que estar fuera del repo, por ejemplo en `Downloads\FlipStudio\pruebas\FlipStudio-0.9.7-prueba`.
- Síntomas: el escaneo de caras da `Could not write …facetracks…`, `capture full:true` da
  `Could not write PNG` y `save_project` no deja archivo.

**Los nombres de los catálogos en JSON se traducen aparte.** Efectos, transiciones, efectos de
audio, plantillas y animaciones de texto (y sus parámetros) vienen de `effect.json` & cía., que
`lupdate` no lee. `tools/i18n/catalog_strings.py` los copia a `src/engine/CatalogStrings.cpp`
(contexto `Catalog`) y los cargadores los pasan por `drift::catalogText()`. **Al añadir o renombrar
un efecto o una transición: correr ese script, después `lupdate`, y traducir en `drift_es.ts`.**
Si no, el nombre nuevo sale en inglés.

**Un botón de la interfaz puede apuntar a un efecto que no existe y no avisar.** Retoque llamaba a
`face_eyeliner` y otros cuatro que no venían con la app: cinco botones mudos durante dos versiones.
Para comprobarlo, `list_effects` por MCP en el ejecutable real.

**Todo motor de ONNX Runtime tiene que armar sus sesiones con `drift::ort::buildSessions`,
nunca con `defaultSessionOptions` a mano.** `buildSessions` es lo que reintenta en el
procesador cuando el proveedor elegido no puede crear la sesión. SAM2 era el único que no
pasaba por ahí y su atención necesita 449 MiB contiguos, así que fallaba **en silencio** en
equipos donde todos los demás modelos funcionaban.

**Un trabajo asíncrono que falla no tiene dónde decirlo.** La operación responde `ok`, la
línea de tiempo no cambia y no hay campo de progreso que consultar. Por eso `inspect`
informa siempre `notice:{message,severity}` con la línea de estado de la app. Si una
operación asíncrona parece no haber hecho nada, **leer `notice` antes que nada**.

**`inspect` sin `clips:true` no emite `items`.** Un `tracks:[{clips:1}]` sin `items` es
normal, no un clip perdido. (Este error nos costó un diagnóstico equivocado.)

**Algo en el VPS revierte `index.json` si se reemplaza el archivo suelto.** Pasó con
`flipstudio-web/addons/index.json`: el `cp`/`install` se aplicaba y a la sesión siguiente
volvía el contenido viejo (mismo hash, misma fecha), mientras que otros archivos nuevos en
esa carpeta sí persistían. Lo que funciona es el **swap de directorio completo** que hace
`deploy/deploy.sh` (descomprimir al lado y `mv`). No se investigó la causa.

**`git add -A` en el repo de la app mete el portable extraído.** Hay `.e2e-app/` y
`FlipStudio-Portable-*.zip` en el `.gitignore`, pero conviene mirar `git status` antes de
commitear: una vez entraron 1854 archivos y hubo que reescribir el commit.

**`gh release upload` de paquetes grandes falla a la primera.** Reintentar
(`tools/e2e/upload_extras.ps1` lo hace hasta 4 veces).

**La subida por SSH:** `git push` falla si el credential helper de msys no puede crear sus
named pipes. Se resuelve con `gh auth token` en un `http.extraheader`, o usando `gh` para
las operaciones de GitHub.

**El nginx del VPS (1.18) no conoce `.mjs` ni `.wasm`** y los manda como `octet-stream`; con
`nosniff`, el navegador se niega a ejecutar un módulo así (`Failed to fetch dynamically imported
module`). El editor declara los tipos para `/editor/ort/` en `deploy/nginx-editor.conf`. Tras
arreglarlo hay que recargar sin caché: el navegador recuerda la respuesta mala.

**Subtítulos del editor web:** Whisper base con transformers.js **4.3.0** (la 4.2.0 no carga el
decodificador de 8 bits y en WebGPU fp16 transcribe basura). El modelo vive en el VPS en
`/var/www/flipstudio-models/modelos/whisper-base/` (servido en `/modelos/`), fuera del editor
para que `deploy.sh` no lo vuelva a subir. Para probar en local: servir una copia y arrancar con
`FLIP_MODELS=http://127.0.0.1:8766 npx vite`.

**Antes de desplegar el editor web, la rama tiene que llevar lo último publicado.** `deploy/deploy.sh` sube
lo que hay en la carpeta, no lo que está en una rama. El 2026-10-22 se desplegó `web/animaciones` (salida de
`web/movil`) y desaparecieron de la web 17 cambios de `web/v019` (Seguimiento, Títulos › Tendencias, estilos de
texto, máscaras en textos, herramientas del celular). Antes de desplegar: `git fetch` y `git log origin/<rama
desplegada antes> ^HEAD` tiene que salir vacío; si no, unirla primero. Desde entonces la rama viva es
`web/animaciones` (ya une `web/v019`).

**En Windows no hay WSL.** El `deploy.sh` de los sitios usa `tar | ssh`; desde PowerShell se
arma el tar con `tar.exe` y se sube con `scp`, y la mitad remota va en un `.sh` aparte
(`tools/e2e/deploy_remote.sh`).
