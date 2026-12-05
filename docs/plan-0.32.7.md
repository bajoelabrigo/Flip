# Plan 0.32.7 — 100 proyectos como un usuario

Jorge (2026-12-05): «vas a crear 40 proyectos como si fueras un usuario común, en cada proyecto debes usar títulos,
tercios, transiciones, efectos vfx… videos, shorts para Instagram, YouTube y TikTok… si vas encontrando problemas,
corriges y al final subes todo».

Jorge (2026-12-05, después): «en total son 100 proyectos: 50 con los kits de YouTube, Instagram, TikTok y VFX y 50
con todo lo demás de la Store, misma fórmula, en ventana… y chequeas los que tuvieron fallas hasta que no queden errores».
k01–k50: kits; r51–r100: el resto de Stock (plantillas de negocio, fiesta, conteo, fotos, antes y después, canal;
transiciones, efectos, looks, música, sonidos, superposiciones, animaciones, estilos y animaciones de texto, todo
buscado y bajado desde Stock en la app). Generador `gen2.py`; MCP nuevo: `template_info`, `fill_template_slot`,
`set_template_text`, `apply_effect_preset`, y `market_download` devuelve `installed`.

## Cómo se hacen

- Portable 0.32.6-d en ventana, manejada por MCP (`mcp_e2e.py --attach`) y con clics y teclas en la ventana.
- Material: `E:\FlipStudio\pruebas\proyectos-0327\material` (videos propios y 24 videos de Pexels bajados desde la app).
- Generador: `gen.py` (scratchpad de la sesión) arma cada proyecto: clips recortados, cambio de velocidad, 3
  transiciones (una líquida de Stock), un efecto, animación de entrada, música con fundido, título, tercio, VFX y
  cierre de Stock, texto propio con animación, sticker; escribe en el panel Plantilla el título y un nombre en el
  tercio; guarda el `.drift`, saca una hoja de cuadros, una captura de la ventana y exporta a 480p.
- Proyectos: p01–p14 YouTube (16:9), p15–p27 Shorts/TikTok (9:16), p28–p40 Instagram (9:16 y 4:5).
  Cada uno en `E:\FlipStudio\pruebas\proyectos-0327\pNN` (`pNN.drift` y `pNN.mp4`).

## Hallazgos

| # | Proyecto | Qué pasa | Estado |
|---|---|---|---|
| 1 | p01 | Crear un proyecto por MCP (`new_project`) con la app en Inicio deja la ventana en Inicio: el usuario no ve lo que se está editando. | corregido (`agentProjectCreated`) |
| 2 | p02, p03, p05 | Acelerar un clip deja un hueco negro en la pista principal; frenarlo empuja los siguientes. CapCut cierra el hueco. | corregido (`retimeKeepingSource`, prueba en `tst_editorstate`) |
| 3 | p01 | Al abrir un proyecto guardado, la vista previa mostró un instante un cuadro equivocado (nubes y «¡COMENTA!» grandes). No se repitió. | vigilar |
| 4 | p01 | `add_emoji` responde `ok` sin poner nada cuando falta el paquete de emojis (el aviso sí sale). | menor |
| 5 | — | `market_download` solo encuentra los resultados de la última búsqueda. | menor (MCP) |
| 6 | p01, p03 | Varios títulos de Stock traen fondo opaco a pantalla completa: tapan el video del usuario. Es el diseño copiado. | consultar a Jorge |
| 7 | p04 | Título «Like con contador» (caja que crece con la animación): «TRUCOS DE SKATE» se partía en dos líneas y tapaba el contador. | corregido (una línea en el diseño = una línea, también en cajas animadas) |
| 8 | p04, p05 | (Prueba) el clic que cerraba el diálogo de exportar cancelaba la exportación en curso. | arreglado en el generador |
| 9 | p08 | Tras escribir un título y pulsar Tab (foco en su tamaño), elegir un tercio y escribir el nombre: el tamaño del título (1091) se aplicaba al nombre (800 px, «DIEG» gigante). Pasaba en todo campo de número: al salir enviaba su valor viejo aunque no se hubiera escrito nada. | corregido (`ThemedNumberField._typed`, `typedFor`) |
| 10 | r51 | `market_download` no decía con qué id quedó instalado un efecto, transición, look o estilo de Stock. | corregido (`installedId` en el trabajo) |
| 11 | k02 | «Título: muro de palabras en diagonal» (tit7-health-wall) no tenía ningún texto editable en su panel; tampoco las fechas de «r-dump-fecha». | corregido en los paquetes (`placeholderId`); falta subirlos |
| 12 | k03 | Un título largo en una caja de tamaño fijo (tit3-best-day) se achica mucho. Es lo previsto (cabe y se lee). | mejora posible |
| 13 | k41 | «Tercio inclinado gris» (llt3-inclinada-gris) guarda una copia del nombre (t900) que sale en la barra amarilla al salir: el panel la listaba como otro campo sin nombre y seguía diciendo «Leona Goodwin». Pasa en 44 paquetes. | corregido (las copias t9xx con el mismo texto siguen al campo y no se listan) |
| 14 | — | (Prueba) en proyectos verticales y 4:5 la vista previa va a la derecha y el panel en el medio: el generador escribía en la vista previa. Verticales de kits repetidos. | arreglado en el generador |
| 15 | r51 | Buscar en Stock «cálido» no encontraba «Película cálida» (otra terminación de la palabra). | corregido en el servidor (raíz de la palabra); falta desplegar |
| 16 | r61 | El panel Plantilla numeraba un hueco repetido por su primera copia en la lista, no por donde sale primero (no coincidía con el número de la imagen de ejemplo). | corregido |
| 17 | k17, k24 | Título con caja animada mucho más ancha que su palabra (tit5-rombo, tk0-creas-tendencias): un texto largo «cabía» en la caja pero se salía del rombo o de la placa. | corregido (como las cajas fijas: ancho de la palabra con aire, en cada clave) |
| 18 | k20 | fx-y92-e04/e05/e08: el título está horneado cuadro a cuadro (131 letras sueltas que parpadean); el panel lo parte en 7 campos raros y no se puede reescribir bien. | consultar a Jorge (rehacer o quitar de Stock) |
