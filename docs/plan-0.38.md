# Plan 0.38 — videos 3D dibujados por código, desde el MCP

Rama `flip/v0.38-escenas` (worktree `codigo\Flip-038`), desde `flip/v0.37.1`. Nada se publica sin Jorge.
Contexto y demos: `docs/plan-escenas-3d.md` (en el checkout principal) y `E:\FlipStudio\pruebas\estilos-3d`.

## Hecho
- `src/engine/SceneRenderer`: dibuja un módulo Three.js/canvas en el Edge o Chrome del equipo, cuadro a cuadro. Aislado:
  perfil privado desechable, proxy propio que solo sirve la escena, el kit y los `assets` (nada de internet, otros puertos ni
  archivos), CSP con origen opaco, límite por cuadro, el navegador muere con el trabajo.
- `src/mcp/McpScene`: `scene_guide`, `preview_scene` (hoja de instantes) y `render_scene` (trabajo; importa y coloca el clip).
- `scene-kit/`: Three.js 0.188 (MIT) y complementos, piezas propias (`kit/`), 6 fuentes con licencia, 6 ejemplos y guías.
- Plugin 0.3.0: una skill por estilo (`escena-*`).

## Trampas
- **Edge copia los datos del usuario a un perfil nuevo.** Con `--user-data-dir` vacío y `--no-first-run`, Edge importó
  contraseñas guardadas al perfil temporal. `--inprivate` lo evita (comprobado: 0). No quitarlo.
- Una escena se dibuja en dos páginas y sin orden: `draw(t)` tiene que colocar todo en cada llamada.
- El compilador y `moc` no pueden escribir si se lanzan desde dentro del repo: copia en `E:\FlipStudio\pruebas\render-scene`
  (`env.sh`, `prueba.cpp` compila el motor suelto en segundos).

## Falta
- Compilación de Windows con pruebas y prueba en ventana con la portable.
- Estilo 7 (con ComfyUI) y texturas reales para el objeto (lista de Poly Haven, pendiente del sí de Jorge).
- Notas de versión `release-notes/0.38.0.md` y textos de la Store, al publicar.
