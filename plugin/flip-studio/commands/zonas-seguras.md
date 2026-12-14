---
description: Revisa que ningún texto quede bajo los botones de TikTok, Reels o Shorts
argument-hint: "[tiktok | reels | shorts | all]"
---
Llama a `check_safe_zones` con `platform` = `$0` (o `all` si no se indicó) en el proyecto
abierto de Flip Studio. Por cada elemento de `issues`, explica en una línea qué texto se sale
y por qué borde, y propón moverlo con `set_transform` dentro de `safe`. Solo mueve los clips
si te lo piden.
