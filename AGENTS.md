# AGENTS.md — Flip Studio (para OpenCode y modelos locales)

Versión corta de CLAUDE.md. Si algo no está aquí y hace falta, búscalo en CLAUDE.md o en `docs/`.

## Idioma
- Responde a Jorge **en español**. Código, comentarios y commits: en el estilo del archivo que tocas (el de Drift está en inglés).

## Qué es
Editor de video de escritorio en **Qt 6 / C++17 + QML**, fork de Drift. Windows primero.
- `src/core/` formatos y utilidades (SRT, proyecto, zip…)  · `src/engine/` render, efectos, GPU, ONNX
- `src/timeline/` línea de tiempo · `src/models/` controladores que ve QML · `src/playback/` `src/preview/`
- `src/mcp/` servidor MCP de la app · `src/qml/` interfaz (≈300 archivos .qml)
- `effects/` `transitions/` `audio-effects/` `effect-templates/` `scene-templates/`: catálogos en JSON
- `tests/tst_*.cpp` pruebas QTest; cada una se registra en `tests/CMakeLists.txt`
- `i18n/drift_es.ts` traducciones; `release-notes/<versión>.md`; `docs/plan-<versión>.md`

## Cómo trabajar
1. **Busca antes de editar** (grep/glob) y lee el archivo entero alrededor del cambio. No inventes funciones: comprueba que existen.
2. **Cambia lo mínimo.** Nada de refactors, renombres ni formato de archivos que no te pidieron.
3. **Aquí no se compila.** La app se compila en GitHub Actions. No lances `cmake`, `ninja` ni builds.
   Revisa a mano que el C++ compile (includes, firmas en .h y .cpp, `Q_OBJECT`, `Q_INVOKABLE`).
4. Si añades una prueba, sigue el estilo del `tst_*.cpp` vecino y, si es un archivo nuevo, regístralo en `tests/CMakeLists.txt`.
5. Antes de dar un cambio de código por terminado, pide una revisión al subagente **`@revisor`** y arregla lo que diga.
6. Al terminar: lista los archivos cambiados y **qué hay que abrir en la ventana** para comprobarlo.
7. **Nunca** `git commit`, `git push`, `git add -A`, ni tocar `..\..\secretos\`, `.e2e-app/`, `.qtmingw/` o `third_party/`.
   (Si Jorge te pide commit: `git status` primero y añade los archivos por nombre.)

## Herramientas que ya tienes (OpenCode)
- **`/precheck`** — traducciones y sintaxis QML. Obligatorio antes de cada compilación en GitHub.
- **`/compilar`** — compila la rama en GitHub Actions y espera el resultado (≈ 1 hora).
- **`/probar <qué>`** — prueba en la app real con el MCP **flip** (solo si OpenCode se abrió con `E:\Strata\OpenCode-Flip.bat`).
- **`@revisor`** — relee el diff buscando las trampas de abajo.

## Probar (regla de Jorge: todo cambio se ve funcionando EN VENTANA antes de publicar)
- El MCP sin ventana, las capturas y las pruebas de CI **no** reemplazan abrir la app, cada panel que toca el cambio, y hacer clic.
- Las portables de prueba viven en `E:\FlipStudio\pruebas\FlipStudio-<versión>\` (fuera del repo: dentro no puede escribir archivos).
- Los errores de QML solo se ven arrancando con `Start-Process … -RedirectStandardError err.txt`.
- La app de prueba escribe en el registro de Jorge: copia antes (`reg export "HKCU\Software\Flip Studio"` desde
  PowerShell) y restaurar después. `OpenCode-Flip.bat` ya lo hace solo.

## Publicar una versión (resumen; el detalle está en CLAUDE.md)
Rama `flip/vX.Y.Z` → `/precheck` → `/compilar` → prueba en ventana → PR a `main` → tag `vX.Y.Z` (dispara `release.yml`,
que exige la versión en `CMakeLists.txt` y `release-notes/<versión>.md`) → MSIX con `msstore.yml`. Lo publica Jorge, no tú.

## Reglas que no cambian
- Los nombres de Drift (`drift::`, `DRIFT_*`, módulo QML `Drift`, `.drift`, `.driftfx`) **no se renombran**.
- Ninguna clave de API dentro del código.

## Trampas de QML (todas costaron horas)
- Una propiedad no puede llamarse `on` + Mayúscula (`onPage`): QML la toma como manejador y no se recalcula. Usa `pageMatches`.
- Una función no puede llamarse como una propiedad del tipo (`anchors`, `width`, `x`, `data`): falla en silencio.
- Un manejador `onAlgo` en un objeto que no tiene esa señal **tumba la app al arrancar**. Comprueba que la señal existe.
- Un menú creado con `createObject(null)` se borra solo: dale siempre un padre.
- Colores de 8 dígitos son `#AARRGGBB` (el alfa primero).
- Probar un QML suelto: `.qtmingw\6.10.3\mingw_64\bin\qml.exe` con `QT_QPA_PLATFORM=offscreen` (los tipos de Drift no cargan: simúlalos).

## Otras trampas
- **Nombres de efectos/transiciones/plantillas** vienen de JSON: al añadir o renombrar uno, correr
  `tools/i18n/catalog_strings.py`, luego `lupdate`, y traducir en `i18n/drift_es.ts`.
- Todo motor ONNX crea sus sesiones con `drift::ort::buildSessions`, nunca con `defaultSessionOptions` a mano.
- Python en Windows escribe CRLF: abre con `newline=""` al reescribir `.qml`/`.py`/`.cpp`.
- Los tiempos internos van en microsegundos (`us`); `kUsPerMs` para pasar a milisegundos.
- Un botón puede apuntar a un efecto que no existe y no avisar: comprueba el id en `effects/`.
