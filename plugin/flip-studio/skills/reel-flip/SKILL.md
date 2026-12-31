---
name: reel-flip
description: Arma un reel vertical sin cara (TikTok, Reels, Shorts) en Flip Studio a través de su MCP — guion en cuatro tiempos, grabación de la propia app, textos animados, subtítulos, zonas seguras y exportación. Úsala cuando pidan un reel, un short, un video de promoción o un tutorial corto hecho en Flip.
---

# Reel en Flip Studio

Flip Studio se maneja por su MCP (servidor `flip-studio`). Antes de la primera llamada,
`catalog({brief:true})` y, para cada op que no conozcas, `search({q})` o `toolbox({ops:[…]})`.
Nunca inventes argumentos: el esquema manda.

## 0. Antes de editar

1. Lee la guía de estilo del proyecto (skill `guia-de-estilo`). Si no hay, crea una primero:
   sin guía todos los reels salen iguales y las plataformas castigan las plantillas repetidas.
2. Escribe el **guion** y muéstralo antes de tocar nada. Cuatro tiempos, 15–30 s en total:

   | Tiempo | Duración | Qué pasa |
   |---|---|---|
   | Gancho | 0–2 s | Una frase grande o el resultado final. Nada de logos ni «hola» |
   | Problema | 2–8 s | Lo que duele (caro, lento, difícil) |
   | Solución | 8–22 s | La app haciéndolo: clic, resultado |
   | Cierre | 22–30 s | Resultado + llamada («Gratis en la Microsoft Store», «Comenta FLIP») |

   Una idea por plano, frases cortas, algo siempre en movimiento.

## 1. Proyecto

```json
{"ops":[{"tool":"set_project_setup","args":{"width":1080,"height":1920,"fps":30}}]}
```

## 2. Material

- **La app en acción:** `start_ui_recording({fps:30, cursor:true})`, haz los pasos por MCP
  (cada op queda anotada en el registro de eventos) y `stop_ui_recording()`. Devuelve el `.mp4`
  y `events` con los clics en píxeles de la grabación: úsalos para poner zooms y anillos justo
  donde se hizo clic. Importa el `.mp4` con `import_media`.
- **Stock:** `market_search({q, type})` — nunca fotos con marcas o personas reconocibles.
- **Nunca la cara del dueño de la cuenta** ni datos personales en pantalla.

## 3. Montaje en un solo lote

Un `apply` puede crear un clip y seguir editándolo con `{"$ref":"N.id"}` (N = índice de la op que
lo creó):

```json
{"ops":[
  {"tool":"add_text","args":{"text":"Quita el fondo en 1 clic","at":0}},
  {"tool":"set_text_animation","args":{"clip":{"$ref":"0.id"},"which":"in","preset":"type-on-blur","stagger":0.04}},
  {"tool":"set_duration","args":{"clip":{"$ref":"0.id"},"duration":2}}
]}
```

## 4. Reglas de animación

- Entradas de ~0,5 s con un pequeño rebote; salidas más rápidas (~0,3 s).
- Lo importante se queda al menos 1,5 s en pantalla; un contador sube en ~1 s.
- Un clic lleva una pequeña presión (escala 100 → 94 → 100 en 0,15 s).
- Zoom a la zona del clic antes del clic, no después; el puntero se mueve en arco.
- Nada se queda del todo quieto: deriva lenta (`tracking-drift`, escala 100 → 103).
- Desfasa 2–4 fotogramas los elementos que entran juntos.
- Textos en la pantalla: 5–7 palabras como mucho, con la palabra clave en el color de acento.

## 5. Voz y subtítulos

Voz en off gratis y sin internet: `local_voice_status` (si `available` es false, pide instalar la voz
en Audio › Voz), `list_local_voices` y `local_tts_generate({text, voice, language:"es", at:0,
captions:true})`. Espera con `get_job` (la primera vez tarda un minuto en cargar). Frases cortas,
una idea por frase; `[pausa 1s]` deja aire antes del cierre. Escribe los números y las medidas con cifras: los dice bien.
La app escucha cada frase y la repite si salió mal; si `get_job` trae `doubtful`, cambia esas frases, o enseña el
nombre con `local_tts_pronounce({write, say, language})`. Si `engines` tiene `natural`, `engine:"natural"` suena más a
persona y tarda más. Si piden una voz nueva («un abuelo cálido»)
y `designs_voices` es true: `design_local_voice`, que la persona escuche las tres y elija, y `keep_local_voice`. Las voces en la nube (`tts_generate`)
cuestan dinero: solo si la persona lo pide.

Sin voz generada por la app: `generate_subtitles({language:"es"})`. Estilo con `apply_text_preset` (por ejemplo
`one-word-color` o `karaoke-highlight`) y `apply_text_style_to_all`.

## 6. Comprobaciones (obligatorias)

1. `check_safe_zones({platform:"all"})` → `n` tiene que ser 0. Si no, mueve cada `issues[]`.
2. `frames()` sobre todo el reel: lee cada fotograma como lo vería alguien en el celular.
3. `capture({at})` en el gancho y en el cierre.

4. `review_timeline({loudness:true})` → sin huecos negros, subtítulos legibles y sonido cerca de -14 LUFS.
   Si falta volumen: `normalize_volume({clip, target_lufs:-14})` en cada voz (pone un limitador si hace falta).

## Gastar pocos tokens

- `search({q})` antes que cargar una caja entera; `toolbox({ops:[…]})` solo con las que vas a usar.
- `inspect({from, to, assets:false})` para mirar un tramo; `inspect({clips:true})` entero solo una vez.
- Varias operaciones en un `apply`, con `$ref` para usar el id que dio la anterior.
- Para hacer lugar a una toma más larga: `shift_after({at, by})`, no mover clip por clip.

## 7. Exportar

`list_export_presets` y `export_with_preset({preset, path})`. Archivo en una carpeta del
usuario, nunca en la del proyecto de Flip.

## Lo que no se hace sin un «sí» explícito

Publicar, programar publicaciones, gastar dinero o crear cuentas. Prepara el video y el texto
de la publicación; la publicación la confirma la persona, lote por lote.
