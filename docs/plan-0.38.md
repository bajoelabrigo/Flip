# Plan 0.38 — videos 3D dibujados por código, desde el MCP

Rama `flip/v0.38-escenas` (worktree `codigo\Flip-038`), desde `flip/v0.37.1`. Nada se publica sin Jorge.
Contexto y demos: `docs/plan-escenas-3d.md` (en el checkout principal) y `E:\FlipStudio\pruebas\estilos-3d`.

## Hecho
- `src/engine/SceneRenderer`: dibuja un módulo Three.js/canvas en el Edge o Chrome del equipo, cuadro a cuadro. Aislado:
  perfil privado desechable, proxy propio que solo sirve la escena, el kit y los `assets` (nada de internet, otros puertos ni
  archivos), CSP con origen opaco, límite por cuadro, el navegador muere con el trabajo.
- `src/mcp/McpScene`: `scene_guide`, `preview_scene` (hoja de instantes) y `render_scene` (trabajo; importa y coloca el clip).
- `scene-kit/`: Three.js 0.188 (MIT) y complementos, piezas propias (`kit/`), 6 fuentes con licencia, 7 ejemplos y guías.
- Estilo `collage` (fotos en capas con cámara) y reglas de guion para historias reales, a partir de lo que pasó Jorge el
  2026-12-25 (guía de shorts, 30 historias comprobadas y «Director de Collage», en su carpeta de Descargas). La skill de esa
  carpeta es de su autor («Vive de lo Tuyo») y pide no copiarse: aquí solo hay código y textos propios.
- Plugin 0.3.0: una skill por estilo (`escena-*`).

## Trampas
- **Edge copia los datos del usuario a un perfil nuevo.** Con `--user-data-dir` vacío y `--no-first-run`, Edge importó
  contraseñas guardadas al perfil temporal. `--inprivate` lo evita (comprobado: 0). No quitarlo.
- Edge y Chrome sin ventana se cierran al instante si se les dan dos direcciones: una sola página por navegador.
- La vista previa pide instantes sueltos: `draw(t)` tiene que colocar todo en cada llamada.
- El compilador y `moc` no pueden escribir si se lanzan desde dentro del repo: copia en `E:\FlipStudio\pruebas\render-scene`
  (`env.sh`, `prueba.cpp` compila el motor suelto en segundos).

- `MatteWriter::Mode::Colour` guarda cada cuadro como clave: 7 s con grano pesaban 107 MB. Las escenas usan `Mode::Video`.

## Comprobado en ventana (2026-12-25, portable de 36766c9)
Guías, vista previa, error de una escena rota, dos `render_scene` colocados en la línea de tiempo (7 s en 19 s y 6 s en 10 s,
a 1080×1920), cancelar y deshacer. Compilación de Windows y pruebas: bien.

## Falta
- Repetir en ventana con el archivo liviano (`Mode::Video`).
- Estilo 7 (con ComfyUI).
- Notas de versión `release-notes/0.38.0.md` y textos de la Store, al publicar.
