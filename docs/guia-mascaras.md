# Guía: tomas que dan una máscara perfecta (2026-12-24)

Medido con los dos modelos de las apps (escritorio: RVM; celular: MediaPipe Selfie) sobre las mismas cinco personas,
cambiando una sola cosa cada vez, y sobre 14 tomas reales. Herramienta: `E:\FlipStudio\pruebas\virales\mascara\mide.py`
(`prueba` repite el experimento; `tomas a.mp4 …` califica una toma **antes de usarla**). Error = parte de la persona mal
recortada; menos de 5 no se nota, más de 15 se ve.

| Qué cambia | Escritorio | Celular |
|---|---|---|
| Medio cuerpo, la persona llena el cuadro | 2 | **4 (lo mejor)** |
| Cuerpo entero, 50 a 95 % del alto | 2–3 | 7–9 |
| Persona al 35 % del alto | 4 | 29 |
| Persona al 20 % del alto | 12 | 55 (la pierde) |
| Movimiento con estela de 12 px por cuadro (a 960 de ancho) | 7 | 32 |
| Estela de 25 px | 16 | 71 |
| Sombra marcada pegada a la persona | 2 | 26 (recorta también la sombra) |
| Sombra suave | 2 | 16 |
| Ropa del mismo tono que el fondo | 3 | 11 (hasta 17) |
| Ropa que contrasta | 2 | 6–8 |
| Fondo real desenfocado / nítido | 2 / 2 | 6 / 7 |
| Muy poca luz | 5 | 33 |

**Lo que manda es el celular:** si la toma sale bien ahí, en el escritorio sale perfecta.

## Reglas al generar una toma para recortar
1. **Tamaño:** medio cuerpo, o cuerpo entero de más del 60 % del alto. Nunca menos del 40 %.
2. **Sin estela:** entra caminando despacio y se queda quieto; en el recorte se usan los cuadros nítidos. Para movimientos
   rápidos, acelerar el clip después del recorte.
3. **Ropa lisa que contraste con todo el fondo, de la gorra a los zapatos:** oscura sobre pared clara, clara sobre fondo
   oscuro. Nada beige sobre beige. Cuidar también el pantalón.
4. **Sin sombra pegada al cuerpo:** luz pareja, o la sombra lejos.
5. **Fondo sencillo detrás de la persona:** sin otras formas oscuras u objetos que la toquen (llantas, árboles, sillas).
6. **Buena luz** y persona entera dentro del cuadro: entrando a medias por el borde el celular no la reconoce.
7. Manos separadas del cuerpo y sin objetos grandes, salvo que el objeto deba quedarse.

Texto para el pedido de imagen: `medium-full shot, person fills 75% of the frame height, plain solid dark clothes that contrast
with the bright background from cap to shoes, soft even light, no cast shadow touching the body, clean simple background,
sharp, no motion blur, hands clearly separated from the body`.

Antes de grabar el tutorial: `python mascara/mide.py tomas <toma>`; se usa si sale PERFECTA o BUENA y la hoja
`mascara/tomas.jpg` se ve limpia.

## Ideas para la app del celular (de lo que falló)
- Quitar las manchas sueltas que no tocan a la persona (montaña, llanta, ventana).
- Segunda pasada más cerca cuando la persona es chica: hoy depende de que el modelo de postura la encuentre.

## Lista antes de grabar un reel (Jorge, 2026-12-24)

Los reels 31, 32 y 33 hubo que rehacerlos por esto. Revisar cada punto **mirando las tomas juntas y a tamaño grande** antes de abrir la app:

1. **La misma persona en todas las tomas**: cara, barba, pelo, gorra, color de piel, ropa y zapatos. Pedir dos tomas con el mismo
   texto da dos personas distintas. Lo que funciona: sacar un cuadro de la primera toma y usarlo como imagen de inicio de las
   demás (`gen.py wan <nombre> <cuadro.png> …`); para otra pose, recortar y ampliar ese mismo cuadro.
2. **La misma persona en otro lugar**: recortarla de su cuadro, ponerla en el mismo sitio y tamaño sobre una foto del lugar vacío
   (`gimnasio/base.py`), igualar la luz, fundir los bordes con `gen.py edit <nombre> <img> 0.22 "<texto>"` y animar desde ahí.
   De paso, el corte de un lugar al otro queda exacto.
3. **De espaldas también cuenta**: misma gorra (color y hacia dónde mira la visera), mismo largo y tipo de pelo.
4. **Las manos sobre la ropa oscura**, nunca saludando contra una pared de color piel: el celular pierde la mano en algunos cuadros.
5. **Sin etiquetas, logos ni letras** en la ropa (se pintan en el clip antes de grabar, ver `gimnasio/clip.py`).
6. **Recorte propio limpio**: quedarse solo con la pieza más grande de la máscara (`copias/clip.py`, `mate`), sin motas ni piso pegado a los zapatos.
7. **Una cosa a la vez en la computadora**: no grabar la app mientras ComfyUI genera (los arrastres no se sueltan y los botones de IA
   tardan en activarse). Celular y computadora sí pueden grabar a la vez.
8. **Los guiones esperan al botón**, no a un tiempo fijo, y comprueban la línea de tiempo después de cada arrastre.
- Al revés también: con Flip abierto, ComfyUI se queda sin memoria de la tarjeta y un paso pasa de 1 a 10 minutos. Cerrar el Flip de prueba antes de generar.
9. **Lugar vacío que falta:** pintar encima de la persona solo dentro de su máscara (`gen.py inp <nombre> <img> <mascara.png> "<lugar>"`).
10. **Cámara muy lenta de verdad:** crear los cuadros intermedios con flujo óptico (DIS) sobre los cuadros originales; `minterpolate` deshace las manos.
11. **Escritorio, línea de tiempo:** al poner una máscara aparece su fila encima del clip y todo baja unos 20 px; elegir los clips con `select_clip`
    antes de «Dividir» (sin nada elegido corta todas las pistas). En 16:9 el panel queda a la derecha: bajar el divisor a y=738 para ver la curva entera.
12. **Celular:** antes de tocar otro clip, soltar el elegido con «Volver»; un arrastre de menos de 22 px cuenta como toque.
13. **Celular, barra de herramientas:** `barra()` (cel.py) le pregunta a la página dónde está el botón; ya no vuelca la pantalla en cada deslizada (6 s cada una). Una grabación pasó de 15 a unos 6 minutos.
14. **Celular, filas:** un clip de la fila `n` se toca en `capas()[n] + 220` px de pantalla (la barra de estado suma 122). Con `+30` se toca «Deshacer».
15. **Archivos del celular (canción):** el selector del sistema no lista lo recién copiado; buscarlo por su nombre (`elige_audio`).
16. **Personas generadas:** un retoque (inp) sobre un lugar vacío suele cortar la cabeza. Mejor una escena completa del hombre y otra toma de espaldas, con la misma descripción de ropa y pelo.
