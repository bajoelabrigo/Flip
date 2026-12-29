# Flip Studio 0.40: tres estilos de documental

Rama `flip/v0.40-documentales` (worktree `codigo\Flip-040`). Sin publicar: sale con el siguiente grupo de cambios.

## De dónde sale
Jorge pasó cinco documentales de YouTube (2026-12-28) y pidió un estilo para ese tipo de video. Vistos cuadro a cuadro son dos, más uno que ya teníamos (Maniquí):

| Estilo | `style` | Skill | Qué tiene |
|---|---|---|---|
| Cine oscuro | `noir` | `escena-cine-oscuro` | casi negro, siluetas con borde de luz, haces, niebla, cámara entre figuras, multitudes, cuerpo que pasa a chispas |
| Expediente impreso | `dossier` | `escena-expediente` | recortes en trama, papel cuadriculado, cinta de un color, etiquetas negras, cifras que cuentan, latigazo entre planos |
| Papel arrugado | `crumple` | `escena-papel-arrugado` | papel rasgado y arrugado, mapa en relieve, fotos recortadas a tijera, resaltador en la palabra, páginas que se hacen bola |

## Hecho
- `scene-kit/kit/noir.js`, `scene-kit/kit/dossier.js`, letra Anton (OFL) en `scene-kit/fonts`.
- Ejemplo y guía de cada uno, `guides/index.md`, skills, README del plugin, catálogo del MCP, galería «¿Qué quieres crear?» (español traducido), prueba `guidesShipAndRead`.
- Primer uso real: short de Enoc (`E:\FlipStudio\pruebas\enoc`, escena `escenas/corto.js`).
- Versión larga (2:46, aprobada por Jorge el 2026-12-28, publicada ese día en YouTube, Instagram y TikTok): `arma_largo.py` + `nuevos.js` → `escenas/largo.js`; voz `voces.py`, tiempos `tiempos_largo.py`, mezcla `sonido_largo.py`.
- Lo aprendido: las figuras que hacen algo (lanzar, caminar) no se arman girando un recorte: Wan sobre verde → RIFE a 30 cuadros → recorte (`anima.py`, `procesa.py`). La voz plana suena a IA: medir el recorrido del tono (el narrador de referencia da 5,8 semitonos; Santiago con `exaggeration` .8, 5–6) y comparar la transcripción, porque a veces mete palabras entre frases. «Enoc. La más…» se oye «a la más»: evitar vocal o «la» tras una consonante final.

## Papel arrugado (2026-12-28, del video de LABS que pasó Jorge)
- El video enseña un plugin gratuito (`edit-labs-ai`, sin licencia general) que hace collage documental. Regla de Jorge: si lo suyo queda mejor y más rápido, reemplaza a lo nuestro. Comparado:
  - Dibujo: el suyo es Python en el procesador, plano, todo a 14 cuadros por segundo; el nuestro tiene cámara suave y profundidad. Se queda el nuestro, con sus pasos de 14 por segundo solo en las piezas de papel.
  - Sonido: el suyo es mejor (los efectos salen de la escena, no de una lista a mano). Adoptado con código propio: la escena devuelve `events` y `preview_scene` / `render_scene` los entregan.
  - Guion y control de calidad: adoptado en `guides/index.md` («Documentaries») y en los tres skills.
  - Voz: usa edge-tts (voz de Microsoft por internet, no oficial) o Voicebox. Falta comparar con la nuestra; no instalar sin el sí de Jorge.
- `scene-kit/kit/crumple.js`, `examples/crumple.js` (mar Muerto), guía, skill, galería, traducción.
- Muestra con voz: `E:\FlipStudio\pruebas\mar-muerto` (`voces.py`, `tiempos.py`, `sonido.py`).

## Lo mejor de lo comparado, en todos los estilos (2026-12-28, aprobado por Jorge)
- Los 15 ejemplos devuelven `events` (`{t, what, until}`; `until` solo en lo que dura). Los momentos salen de los números que mueven la imagen: un paso suena cuando el pie toca el suelo.
- Revisión antes de entregar, en `guides/index.md` y en los 15 skills.
- Guion «contradicción → pregunta → causa → consecuencia»: documental, maniquí, píxel, objeto, corte y mapa. Las historias siguen empezando con alguien haciendo algo.
- Resaltador (`headline`): documental (tira con la fecha) y expediente (titular al final). Comparado: se queda.
- Pasos de 14 por segundo: se quedan en la nota del collage (nítida al caer). En sombras se probó y se descartó: el paso se traba y los pies resbalan.
- Comparaciones: `E:\FlipStudio\pruebas\mejora-estilos` (`antes/`, `salida/`).

## Falta
- Pedido de Jorge (2026-12-28): después de revisar los estilos nuevos, agregarlos a la app y a la página `/claude/` (es y en) y grabar sus tutoriales como los demás (es y en, vertical y horizontal).
- Abrir en ventana la 0.40 compilada: galería, y `preview_scene` / `render_scene` con sus `events`.
- Versión 0.40.0, notas y ficha: hechas. Compuertas de `cutaway` corregidas (la alta se apoya en el escalón).
- Muestras en la página `/claude/` (es y en) cuando Jorge lo apruebe.

## Para después (vistos, sin hacer)
- Dos copias de Flip abiertas pisan el `.mcp.json` del plugin de Claude.
- Las categorías de Stock que vienen del servidor cambian de idioma solo al reabrir.

## Estado al 2026-12-28 (noche)

- Compilación definitiva de Windows: run 52418850963 (24fb5). Después: portable a `E:\FlipStudio\pruebas\run-040`, prueba en ventana, PR, tag, MSIX.
- Página: worktree `codigo\flipstudio-web-040`, rama local `web/v0.40` (es, en, novedades, portada). Se despliega con la publicación; falta la muestra de Expediente impreso (`dossier.webp`, `dossier-muestra.mp4`, `dossier.mp4`).
- Muestra de Expediente: `E:\FlipStudio\pruebas\vasa`. Escena, tiempos y mezcla escritos; imágenes en la cola de ComfyUI. Orden: `recorta.py`, copiar `capas\` a `escenas\`, `voces.py`, `tiempos.py`, `eventos.py`, `render-vasa.mjs`, `sonido.py`.
- Después de publicar: los tutoriales de los tres estilos (es y en, vertical y horizontal).
