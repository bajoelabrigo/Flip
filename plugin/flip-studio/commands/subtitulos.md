---
description: Subtítulos automáticos palabra por palabra con estilo de reel
argument-hint: "[idioma, p. ej. es] [estilo opcional]"
---
En el proyecto abierto en Flip Studio:

1. `generate_subtitles` con el idioma `$0` (si no hay, que lo detecte).
2. Estilo de reel: `apply_text_preset` con `$1` si lo dieron; si no, `one-word-color`.
   Luego `apply_text_style_to_all` para que todos los subtítulos sean iguales.
3. `check_safe_zones({platform:"all"})`: si algún subtítulo queda bajo los botones, súbelos.
4. `frames()` en tres momentos para comprobar que se leen.
