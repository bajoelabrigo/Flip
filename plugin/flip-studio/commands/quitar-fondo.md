---
description: Recorta a la persona o el objeto de un clip y quita el fondo
argument-hint: "[qué recortar, p. ej. la persona]"
---
En el clip seleccionado de Flip Studio (o el que se indique), recorta: $ARGUMENTS

Usa `segment_clip` (busca su esquema con `toolbox({ops:["segment_clip"]})`). Es un trabajo
asíncrono: tras lanzarlo, lee `inspect({clips:true, detail:true})` y su `notice` hasta que el
recorte esté. Comprueba con `capture` en dos momentos que el borde no se come al sujeto.
