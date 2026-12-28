# Tutoriales: crear videos con Claude y Flip Studio (MCP)

Pedido de Jorge (2026-12-27), para empezar al cerrar los reels 60–89: tomar lo del hilo «Videos virales 3D con antigravedad» y
hacer «tutoriales detallados en formato Android, pc y también horizontal sobre la creación de cada tipo de videos usando el mcp
con todas sus opciones»; cada video debe cubrir **cómo instalar el MCP desde Flip, la página y cómo crear los videos**.

## De dónde sale
- App 0.39.0 (`codigo\Flip-039`, `docs/plan-0.39.md`): Avanzado › Acceso de agente › **Conectar con Claude** (tres marcas verdes),
  Avanzado › **Crear con Claude** (galería de 12 estilos), tarjeta con **Detener**, música propia con ComfyUI.
- Página: getflipstudio.com/claude/ (12 estilos con su video, botón de copiar el pedido, aviso de ComfyUI en Collage y Cuento).
- Lista de estilos y pedidos: `flipstudio-web/tools/claude/estilos.py`; al publicar cada tutorial, su dirección va en `TUTORIALES`.
- Demos y motor: `E:\FlipStudio\pruebas\estilos-3d`. Guías: `Flip-039/plugin/flip-studio/skills/escena-*`.
- Horizontales: método de `E:\FlipStudio\Tutoriales-Horizontales\LISTA.md`.

## Límites comprobados
- El MCP solo existe en la app de Windows: en `flipstudio-android` no hay código de MCP.
- El 2026-12-27 el TXT `version` sigue en 0.38.0: los tutoriales necesitan la 0.39.0, así que no se publican antes de que esté en la Store.

## Propuesta
1. Instalar y conectar, completo: Flip, Claude Code, Conectar con Claude, la página, el primer video, Detener y quitar el permiso.
2. Uno por estilo (12): collage, cuento, papel, sombras, bloques, tinta, documental, maniquíes, píxel, objeto, corte técnico, mapa vivo.
   Cada uno: recordatorio corto de la conexión, elegir el estilo en la página o en la galería, el pedido, revisar el guion,
   ver cómo lo arma, pedir cambios, voz, música, subtítulos y exportar.
3. Español e inglés. Primero una muestra completa para que Jorge la vea; después el resto.

## Formatos (decidido por Jorge, 2026-12-27)
- «Formato Android» = **vertical para celular** (1080×1920): se ve Flip en la PC. Además, la versión **horizontal** (1920×1080), con
  las frases [H]. Las dos en español e inglés: 13 temas × 2 formatos × 2 idiomas = 52 videos.

## Datos del hilo «Videos virales 3D con antigravedad» (2026-12-27)
- El tutorial usa **el mismo pedido que copia la página** (`estilos.py`, GRUPOS + FIN). Enlace directo: getflipstudio.com/claude/#papel.
- Videos y portadas: `flipstudio-web/assets/claude/`. Documental y Maniquíes son horizontales; los demás, verticales.
- Leer el skill del estilo antes de cada guion, para no prometer algo que no existe.
- Conectar necesita Claude Code instalado y una cuenta de Claude, que puede ser de pago.
- «Crear con Claude»: 12 estilos y pedidos rápidos (Reel sin cara, Subtítulos, Quitar el fondo, Antes y después, Gancho), Tu idea,
  Vertical/Horizontal, «Con voz en off», «Con música propia», «Copiar el pedido», «Abrir en Claude».
- La primera vez sale «Claude quiere editar contigo» (No / Permitir); mientras trabaja, tarjeta con «Detener».
- **ComfyUI, decirlo claro:** las muestras de Collage y Cuento llevan imágenes hechas con él; sin él, Collage usa las fotos del
  usuario y Cuento sale más sencillo. «Con música propia» también lo usa.
- Al publicar: pasarle a ese hilo la dirección de YouTube y el estilo; él actualiza la web. No desplegarla desde aquí.
- **Flip de escritorio:** ese hilo lo usa para renovar capturas. Escribirle antes de abrirlo y esperar su aviso.

## Estado (2026-12-27)
- Trabajo en `E:\FlipStudio\pruebas\claude\<estilo>`; entrega en `E:\FlipStudio\Tutoriales-Claude\<estilo>`.
- Muestra: **Papel**. `papel/guion.json` (es, en; «H» = solo horizontal; 152 palabras en vertical, 220 en horizontal).
- `node pagina.mjs <estilo> <v|h> <salida> [en]`: graba la página en vivo con cursor y marcas (`marcas.json`). Papel hecho en los dos formatos e idiomas. Al publicar, pasar las dos direcciones (es, en) por estilo.
- Página en inglés: getflipstudio.com/claude/en/ (#paper, #tale, #collage, #shadows, #blocks, #ink, #documentary, #mannequins, #pixel, #object, #cutaway, #map).
- **Papel entregado en español e inglés** (vertical, horizontal, portadas, `descripcion.txt`) en `Tutoriales-Claude\papel`. Jorge ve la muestra antes de seguir con los otros 12 temas.
- Herramientas (en `pruebas\claude`): `graba_con.py` / `graba_gal.py` (Conectar, galería; `ingles.sh` arranca Flip en inglés), `conversa.sh <estilo> <idioma> "<respuesta al guion>"`
  (graba Flip y la conversación real; `di.sh`, `espera.sh`), `cuadros.py` (dibuja la conversación desde el registro), `<estilo>/plan.py` (qué se ve en cada frase),
  `hazlo.sh <estilo> <idioma> <música>` (monta los dos formatos), `portada.py`, `textos.py`, `hoja.sh`.
- Conectar y la galería se graban una sola vez por idioma y sirven para todos los estilos (la galería, con otra tarjeta elegida).
- Trampas: cerrar el diálogo «Editar con Claude» antes de grabar la galería; no lanzar Flip con `| tail` (se queda esperando); la primera sesión de Claude Code
  enseña avisos propios, así que la toma de escribir el pedido se hace aparte (`term-pedido-<idioma>`).


## Los otros 12 (desde el 2026-12-27, Jorge aprobó Papel: «Quedó bien»)

- Textos de los 12 en `pruebas\claude\temas.py` (escribe `<estilo>/guion.json` y `virales/cl-<estilo>/guion.json`; copia las voces comunes de Papel).
- Hecho: páginas (`paginas.sh`), galería de los 11 estilos en una toma por idioma (`graba_gals.py` → `comun/gals-{es,en}`), tomas del pedido (`pedidos.sh`), descripciones (`textos_mas.py`).
- Voces: `voces.sh <es|en> <estilos…>`; la frase de la página une el comienzo aprobado de Papel (`cl-papel/cabeza-*.wav`) con «Elige X, y copia el pedido» (`corto.json`).
- Falta por estilo e idioma: `conversa.sh` + `cierra.sh`, `cuadros.py`, `times.json` (lo lee `base.py`), `hazlo.sh`, `portada.py`, `hoja.sh`.
- Collage usa fotos inventadas (`abuelo.sh`, necesita ComfyUI). La sesión «Claude Code local con Qwen» usa la tarjeta gráfica: avisar antes de grabar.

### Avance (2026-12-28)
- **Entregados en español** (vertical, horizontal, portadas, descripción): Papel, Sombras, Collage, Cuento, Bloques, Tinta, Documental, Maniquíes, Pixel, Objeto. Papel también en inglés.
- Orden de una sesión, por estilo e idioma: `relanza.sh <idioma>` → material en `Mis videos` (solo Collage y Cuento) → `pide.sh` → `sigue.sh … "<visto bueno>"` → mirar con `ultima.sh` → `cierra.sh … "<cambio>" "<exporta>"` → `nueva.sh` (guarda y reabre Flip) → `cuadros.py`, `eventos.py`, `times.json` → `monta1.sh` → mirar las dos hojas.
- La galería de Cuento, Tinta, Documental, Objeto y Mapa está regrabada en `comun/gals2-es`; falta `gals2-en`.
- Documental y Maniquíes son proyectos horizontales: Flip mueve la vista previa al centro y el botón de reproducir cambia de sitio (`cierra.sh`, `base.py` ya lo saben).
- Al final de todo: `instalar` (`instalar/plan.py` + `graba_extra.py es|en`, que desconecta Claude de verdad).
- Flip se cierra y se abre entre sesiones: tras «proyecto nuevo» deja archivos bloqueados y crece a 7 GB de memoria.

### Terminado (2026-12-28): 52 videos en `E:\FlipStudio\Tutoriales-Claude`
- Papel, los otros 11 estilos y **instalar** (la conexión completa), en español e inglés, vertical y horizontal, con portadas y `descripcion.txt`. Nada publicado: falta la revisión de Jorge.
- Sesión en cadena: `cadena.sh <estilo> <idioma> "<cambio>" "<exporta>" [siguiente]` cierra, exporta y deja el siguiente guion en pantalla; `sigue.sh` lo aprueba; `acaba.sh` monta todo (`tiempos.py` busca los momentos solo). `reve.sh` regraba solo la reproducción.
- Instalar: `extra.sh <idioma>` + `inst.sh <idioma> <v|h>` + `portada_inst.py`. «Con música propia» solo sale con **ComfyUI abierto**. «Desconectar» está en «Otros asistentes y más opciones» y apaga también el MCP: la grabación no se puede cerrar por MCP, así que se abre con `max_seconds` corto.
- **Dos copias de Flip:** la última que se abre reescribe `~\.flip-studio\claude\plugin\flip-studio\.mcp.json` con su ruta, y Claude llama a esa. No abrir otra copia mientras se graba.
- `mezcla.sh` limita a 192 kHz: antes un video pasaba de 0 dB.
- Detalle conocido: en Cuento horizontal se ve una ilustración de ComfyUI mientras la voz dice «Sin él, el dibujo es más sencillo».

### Para corregir en Flip (encontrado al grabar)
- `scene-kit/examples/cutaway.js`: las compuertas en V apuntan hacia el agua baja; deben apuntar hacia la alta. Cambiar el signo de `.3` en `p.rotation.y = p.userData.side * .3` (lowGate y el inicio del `mix` de highGate) y volver a hacer `resources/claude/cutaway.mp4` y `.jpg` si se ven.
- Tras `new_project`, Flip deja abiertos los archivos del proyecto anterior y su memoria llega a 7 GB en una sesión larga.
- Con dos copias de Flip (Store y otra), la última abierta se queda con el plugin de Claude (`.mcp.json`): conviene avisar o preferir la conectada.
