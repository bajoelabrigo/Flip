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
| 6 | Página `getflipstudio.com/claude` | `flipstudio-web/claude.html` | pendiente |
| 7 | Galería **¿Qué quieres crear?** | `CreateWithClaudeDialog.qml`, `resources/claude` | escrito |
| 8 | Tarjeta «Claude está trabajando» con **Detener** | `AgentActivityStrip.qml`, `McpController` | escrito |
| 9 | Música propia con ComfyUI | `McpMusic` (`music_status`, `music_generate`) | el grafo hizo una canción real (15 s en 218 s) |

## Decisiones
- El plugin se instala desde una carpeta local que escribe Flip (`~/.flip-studio/claude`), con la ruta exacta del programa. Claude
  lo lee de ahí, así que al actualizar Flip basta con reescribirla al arrancar. Mismo nombre que el de GitHub: lo reemplaza.
- El puente abre Flip por `explorer.exe`: si lo abriera como hijo, se cerraría junto con Claude y vería otro registro.
- Detener vale hasta que el usuario pulse «Dejar que siga»; solo cancela trabajos del asistente, no los del usuario.
- `flip-studio-check` es el nombre con que se presenta la prueba de conexión: no cuenta como asistente.

## Falta
Compilar en GitHub, probar en ventana (conectar, abrir solo, permitir / no, galería, detener, música, portable), página web,
PR, tag, release, MSIX, notas de la Store. Después: tutoriales por estilo, e investigación de estilos nuevos.
