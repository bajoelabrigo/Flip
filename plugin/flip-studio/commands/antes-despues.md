---
description: Monta un antes y después con barrido sobre un clip de Flip Studio
argument-hint: "[efecto o filtro a mostrar]"
---
En Flip Studio, monta un antes/después vertical de `$ARGUMENTS` sobre el clip seleccionado:

1. Duplica el clip en una pista encima; aplica el efecto solo a la copia de arriba.
2. Anima un barrido de lado a lado (máscara o recorte de la copia, `set_keyframe`) en ~1 s,
   con pausa de 1,5 s al final.
3. Rótulos «Antes» y «Después» dentro de la zona segura; `check_safe_zones`.
4. `frames()` al principio, a la mitad del barrido y al final.
