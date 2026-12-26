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

Segunda pasada (portable de 186a1): el collage pesa 19 MB en vez de 107. Una foto entregada en `assets` no se dibujaba
(la página no tiene origen propio y la imagen «ensuciaba» el lienzo); corregido en `frame.js` y visto en la misma ventana.

Tercera pasada (2026-12-26, portable de 49e10): los tres caminos del cuento (dibujado por código, con ilustraciones propias
y con videos de ComfyUI), collage con foto propia, máscara animada, sombra con color, duplicar, velocidad 0,1× y recorte
desde un punto a mitad del clip. **Fallo encontrado:** al dividir, la forma animada de la máscara (`Mask::pathKeys`) empezaba
de cero en la segunda mitad: no estaba en `forEachKeyframeTrack`. Corregido en 9db06b, con prueba en `tst_core`, y visto en
ventana (portable de 9db06b).

## Estilo 7, cuento (`story`, skill `escena-cuento`)
- Kit `story.js`: planos a varias distancias, héroe con cara, luz que tiñe todo, clima. `living()` anima una ilustración quieta.
- Con ComfyUI: `scripts/comfy.py` ejecuta cualquier flujo exportado en formato API. Demo «La estrella de Lucía» (24 s) en
  `E:\FlipStudio\pruebas\estilos-3d\cuento`: primera ilustración con MOSS, las otras cinco con FLUX 3 usando la primera como
  referencia (20 s cada una; el personaje sale igual) y video con Wan 2.2 (unos 3 min 20 s por plano de 5 s).

## Falta
- Tras el release: MSIX en `tienda\FlipStudio-Store\paquete-0.38.0`; Jorge lo sube a Partner Center y pone el TXT.
- La 0.37.1 no sale sola (Jorge, 2026-12-26): unida hasta 8dfaf; sus novedades van en las notas de la 0.38.0.
