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
5. Al terminar: lista los archivos cambiados y **qué hay que abrir en la ventana** para comprobarlo.
6. **Nunca** `git commit`, `git push`, `git add -A`, ni tocar `..\..\secretos\`, `.e2e-app/`, `.qtmingw/` o `third_party/`.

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
