# Plan 0.37 — arreglos de los 40 tutoriales tipo After Effects

Rama `flip/v0.37`, worktree `codigo\Flip-037`. Jorge (2026-12-20): «Corrige todos los errores … y sacas la nueva
versión para subirla al partner». La 0.36.0 nunca fue a la Store: el MSIX de la 0.37.0 va con las notas de las dos
(`docs/store-listing.md`).

## Arreglado mientras se hacían los tutoriales (ya en la rama)

Escala por claves en textos (capa, sin mover dos veces), Elástico/Rebote con escala por claves, chips de 90°,
Squash & Stretch (caída en su lugar, trazo/sombra en el margen), tercio inferior legible, máscara con esquinas
redondeadas, sombra suave sin corte, letra grande sin partir palabras, Hueco más fino, subtítulos sin palabras
inventadas, recuadro de seguimiento, ocultar caras sin saltar al abrigo, MCP (Stock, velocidad, emoji, `q`).

## Lista de la tanda final (2026-12-20)

| Fallo | Estado |
|---|---|
| La cuadrícula de anclaje no marca el punto elegido | ✅ marca la celda más cercana al ancla real (`MotionToolsPanel.qml`) |
| La Pluma rellena de rosa un trazo abierto | ✅ todos los contornos abiertos → sin relleno (`finishPenShape`) |
| «Personalizada» no se marca al mover un tirador de Curvas | ✅ el chip deshabilitado nunca se pintaba elegido (`CurvesPanel.qml`) |
| Nombres de animaciones cortados («Desliz…arriba») | ✅ dos líneas (`ClipAnimPresetTile.qml`) |
| Las luces: controles escondidos en Fusión, la pestaña Forma no sirve | ✅ pestaña «Luz» (cap `light`) |
| Secuencia alarga el proyecto | ✅ los textos/formas/fotos terminan con el proyecto |
| La Estela líquida dura más que su fuente | ✅ no pasa del final del proyecto |
| Recortar el final de un texto agarra el punto de desvanecido | ✅ en clips bajos, el borde va al recorte |
| La clave de Escala del nulo «no se crea» | ✅ sí se creaba; el botón no lo mostraba: ahora se enciende y quita la del cabezal |
| «Jelly Shake» casi no se nota | ✅ ×5 la inclinación, ×3 el vaivén |
| Desenfoque de caras baja al pecho al agachar la cabeza | ✅ una caja más de una cara más abajo no es la cara (`followFaceSlot`, con prueba) |
| MCP: `type_mismatch` para un clip que no existe | ✅ `not_found` |
| MCP: sin luces; `inspect` sin 3D/padre | ✅ `add_light`, `set_light`; `inspect` da `layer3d`, `parent`, `null`, `light` (prueba `lightsAndNullsThroughMcp`) |

## No eran fallos de la app

- Plantillas de texto en español en inglés: la app de prueba tenía el paquete 1.2.0; el 1.3.0 de Stock trae el inglés.
- `quiet` ocultaba `bad_args`: era el `lib.py` de las pruebas.
- Suprimir no borraba una forma; la vista previa no se repintaba tras ocultar una cara; «Un rostro» cierra Seguir
  (a propósito): no se reproducen en la 0.37.
- El cacahuate 🥜 rosado es el dibujo de la fuente de emoji.
- Arrastrar desde Medios y la elipse con arrastre simulado: limitaciones de los clics simulados.

## Queda (tareas aparte)

- **Nombres en inglés de las 775 plantillas VFX de Stock:** `build_vfx.py` les pone «Liquid 37-10» (`names.en`
  provisional). Hay que traducir los nombres y volver a subir los paquetes.
- No hay herramienta «Cortador» (solo «Slicer» dentro de Morph).
- Un cierre una vez tras un recorte seguido de `new_project` (no se volvió a ver).

## Publicación

Precheck (lupdate fuera del repo, `qmlformat` de los QML tocados) → compilación de prueba → prueba en ventana de cada
arreglo → PR → tag v0.37.0 → MSIX `paquete-0.37.0`. Jorge sube el MSIX a Partner Center y pone el TXT `version`.
