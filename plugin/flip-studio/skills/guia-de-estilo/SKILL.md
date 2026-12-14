---
name: guia-de-estilo
description: Crea o aplica la guía de estilo visual de una marca o canal para videos hechos en Flip Studio — colores, letras, ritmo, lo prohibido — y la saca de un video de referencia si lo hay. Úsala antes de un reel o una serie de videos, o cuando pidan «que se vea como este video».
---

# Guía de estilo

La herramienta no da el estilo: lo da la guía. Sin ella todos los videos hechos con IA se
parecen. Guárdala como `guia-de-estilo.md` junto a los videos del usuario y reléela antes de
cada video.

## Qué lleva

```markdown
# Guía de estilo — <marca>

## Papel
Eres director, diseñador de movimiento y editor de este video. Cada decisión es tuya y tiene
que verse intencional.

## Producto
<qué es, para quién, la frase que lo resume>

## Colores
Fondo #…, texto #…, acento #… (solo para la palabra clave), apoyo #…

## Letras
Títulos: <fuente> <peso>. Texto: <fuente>. Tamaño mínimo en 1080×1920: 54 px.

## Ritmo
Calmado | enérgico. Entradas 0,5 s con rebote leve; salidas 0,3 s. Cortes cada 1,5–3 s.

## Composición
Asimétrica / centrada; cuánto aire; dónde va el texto (dentro de la zona segura).

## Textura
Grano, luz, sombras — o nada.

## Prohibido
- Texto siempre centrado
- Degradados por defecto (arcoíris, lineales sin intención)
- Entradas genéricas (fundido, rebote fuerte) en todo
- Iconos de stock
- Personas reales o la cara del dueño de la cuenta

## Técnico
1080×1920, 30 fps, 15–30 s, safe zones de TikTok/Reels/Shorts.
```

## Sacarla de un video de referencia

1. `import_media` del video de referencia y `place_clip` en un proyecto aparte.
2. `activity()` para saber dónde cambia y `frames()` en esos momentos.
3. Anota por fotograma: colores (con `capture` y la vista a tamaño completo), letras, cuánto
   dura cada plano, cómo entra y sale cada cosa, dónde va el texto.
4. Escribe la guía con **nuestra** versión: copiar el ritmo y la idea, nunca los logos, las
   fotos, la música ni las letras de otro.
5. Antes de producir en serie, haz un primer video y compáralo lado a lado con la referencia
   (`frames()` de los dos en los mismos tiempos). Ajusta la guía hasta que la persona diga que sí.

## Variar sin perder la marca

Una serie no son nueve copias del mismo video: cambia el gancho, el orden de los planos y la
paleta de apoyo dentro de lo que permite la guía.
