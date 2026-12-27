# Plan 0.39.0 — Conectar con Claude

Rama `flip/v0.39-conectar`, worktree `codigo\Flip-039`. Pedido de Jorge (2026-12-26): «haz lo que estorba, lo esencial, para
llegar a más gente y para que sea más divertido: hazlo todo»; él graba los tutoriales de cada estilo al final.

| # | Qué | Dónde | Estado |
|---|---|---|---|
| 1 | Botón **Conectar con Claude** (Store y portable, sin GitHub ni PATH) | `ClaudeConnector`, `AgentAccessControls.qml` | escrito |
| 2 | Flip se abre solo y pregunta si deja entrar | `McpStdio`, `McpSession`, `AgentRequestDialog.qml` | escrito |
| 3 | Guías dentro de Flip (`how_to`, prompts) | `McpGuides`; el plugin viaja en `plugin/` | escrito |
| 4 | **Probar la conexión** con el motivo exacto | `ClaudeConnector::test` | escrito |
| 5 | Directorio oficial de Claude | icono y validador en verde; **lo envía Jorge** (claude.ai/directory/manage, plan de pago) | listo para enviar |
| 6 | Página `getflipstudio.com/claude/`: los 12 estilos con su video, el pedido para copiar y sitio para su tutorial | `flipstudio-web/claude/`, `tools/claude/estilos.py` | hecha, se despliega con la versión |
| 7 | Galería **¿Qué quieres crear?** | `CreateWithClaudeDialog.qml`, `resources/claude` | escrito |
| 8 | Tarjeta «Claude está trabajando» con **Detener** | `AgentActivityStrip.qml`, `McpController` | escrito |
| 9 | Música propia con ComfyUI | `McpMusic` (`music_status`, `music_generate`) | el grafo hizo una canción real (15 s en 218 s) |
| 10 | **Cuatro estilos nuevos** (papel, sombras, mapa vivo, corte técnico) | `scene-kit/{kit,guides,examples}/{paper,shadow,map,cutaway}`, `plugin/flip-studio/skills/escena-{papel,sombras,mapa,corte}`, tarjetas de la galería | dibujados y revisados fuera de la app |
| 11 | Muestras que se mueven en la galería al pasar el mouse | `resources/claude/*.mp4` | escrito |

## Decisiones
- El plugin se instala desde una carpeta local que escribe Flip (`~/.flip-studio/claude`), con la ruta exacta del programa. Claude
  lo lee de ahí, así que al actualizar Flip basta con reescribirla al arrancar. Mismo nombre que el de GitHub: lo reemplaza.
- El puente abre Flip por `explorer.exe`: si lo abriera como hijo, se cerraría junto con Claude y vería otro registro.
- Detener vale hasta que el usuario pulse «Dejar que siga»; solo cancela trabajos del asistente, no los del usuario.
- `flip-studio-check` es el nombre con que se presenta la prueba de conexión: no cuenta como asistente.

## Falta
Compilar en GitHub, probar en ventana (conectar, abrir solo, permitir / no, galería, detener, música, portable, muestras que se mueven, `render_scene` de los cuatro estilos nuevos), desplegar la página web,
PR, tag, release, MSIX, notas de la Store. Después: tutoriales por estilo; al tener uno, poner su dirección en `TUTORIALES` de `tools/claude/estilos.py`.

**Compilación:** la del 27 de diciembre no encontró la caché de vcpkg (casi una hora). No lanzar otra en la misma rama hasta que
termine: la cancela.

## Probado en ventana (2026-12-27, portable del CI)
- Conectar (plugin instalado en una carpeta de Claude aislada, tres comprobaciones en verde), galería con 12 estilos en español e inglés,
  muestras en movimiento, copiar el pedido, pregunta al entrar (No / Permitir), Detener y continuar, los cuatro estilos nuevos con
  `render_scene` (22–31 s a 720×1280) y una canción real de 15 s.
- Corregido al probar: con Flip aún cargando se abría una segunda ventana (`mcp-editor.lock`), miniaturas antiguas recortadas, puntos del
  carrusel sobre los títulos largos.
- Para probar sin tocar lo de Jorge: `USERPROFILE`, `CLAUDE_CONFIG_DIR` y `DRIFT_MCP_SESSION_PATH` a una carpeta de prueba. El registro sigue
  siendo el suyo, y la carpeta del plugin se escribe igual en su `~/.flip-studio`: borrarla al terminar.
