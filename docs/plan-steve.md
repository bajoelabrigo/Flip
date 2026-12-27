# Reels con el formato «presentador + SHOT 1 / SHOT 2» (desde el 2026-12-27)

Pedido de Jorge (2026-12-27): los 31 videos de `C:\Users\bajoe\Videos\stevewommack` (30 distintos: el 08 y el 09 son el
mismo archivo). **Copiar el estilo al pie de la letra** (formato, círculo, flechas), con **nuestro personaje** (el de
barba y suéter negro de «doble»), en PC y Android, en español e inglés, a `E:\FlipStudio\Virales\NN-clave-(pc|android)`.

## El formato (medido en los originales)

1. **Presentador** (5–9 s, solo música): estudio azul oscuro, mira el celular naranja, resopla y sonríe a cámara;
   encima el resultado (tarjeta alta a la derecha, o ancha) y «HOW TO / DO THIS...» escrito a mano.
2. **Cámara del celular** sobre negro: «SHOT 1 / SHOT 2» a mano, reloj rojo, cuadrícula, botón de grabar.
3. **La app sobre negro**, sin marco: en el celular la pantalla a 882 de ancho; en la PC la ventana entera a lo ancho y
   acercamientos a cada panel (como el 31, que es de escritorio). Cada botón que se toca lleva un **círculo rojo
   dibujado a mano** (0,34 s de trazo, queda 0,5 s); **flecha amarilla** para señalar un movimiento o un momento.
4. **Exportar y resultado** (apaisado: tarjeta redondeada sobre negro; vertical: pantalla completa).
5. Todo sobre negro, sin marco de celular, voz en off corta y directa.

**Combinado con lo nuestro (Jorge, 2026-12-27: «puedes combinar los 2 estilos, lo mejor del nuestro y lo del otro»):**
subtítulos palabra por palabra, acercamiento lento a la zona donde se trabaja (sin entrar y salir en cada clic) y la
sección «100 % gratis en Flip Studio» (`promo.py`). El reel 60 es la muestra de la mezcla.

Molde: `E:\FlipStudio\pruebas\virales\steve_comun.py`. Imágenes con FLUX 3 Klein: `klein.py` (con fotos de referencia
para que siempre sea el mismo hombre: `steve\cara.png`). Hojas de los originales: `steve\hojas\NN.jpg`; lo que dicen:
`steve\audio\NN.json` (se saca con `steve\transcribe.py`, Flip en `cpu` mientras ComfyUI usa la tarjeta).

**Segundo personaje (Jorge, 2026-12-27):** la mujer asiática del reel 56 «gorra», siempre con la misma cara
(`steve\ella.png`), donde calce mejor: cambios de ropa (paraguas, espejo, zapato), los amigos en la calle. El hombre de
barba sigue siendo el presentador.

**Música propia (Jorge, 2026-12-27):** cada reel lleva su canción, hecha en ComfyUI con ACE Music V1 Flash
(`musica.py` → `musica_propia\NN-clave.wav`); no se usan canciones de otros ni se repiten entre reels.

## Lista

| # | Original | Clave | Qué es | Estado |
|---|---|---|---|---|
| 60 | 06 | palmas | juntas las palmas en el avión, las abres y estás en otra ciudad | ✅ PC y Android (PC se vuelve a montar: vista previa) |
| 61 | 03 | dedos | dedos en círculo ante la cámara y sales hacia un lado | ✅ PC y Android (PC se vuelve a montar) |
| 62 | 04 | zoom4x | pose a 4x y se abre al gran angular al separar las manos | ✅ Android; PC en montaje |
| 63 | 11 | tarjeta | tarjeta que tapa la cámara y cambia de lugar | ✅ PC y Android |
| 64 | 17 | circulo-dedos | marco con los dedos, otro lugar (con Edits) | grabado en las dos, en montaje |
| 65 | 10 | paraguas | el paraguas te tapa y cambias de ropa | ✅ PC y Android (PC se vuelve a montar) |
| 66 | 21 | agacharse | te agachas y te levantas con otra ropa | ✅ Android; PC en montaje |
| 67 | 25 | espejo | el celular baja en el espejo y cambias de ropa | fotos en marcha, textos listos (falta «Invertir» en `une_pc.py`) |
| 68 | 18 | zapato | pateas el zapato y cambias de ropa, con curva de velocidad | fotos en marcha, textos listos |
| 69 | 14 | saltos-ropa | saltas y la ropa cambia por partes | |
| 70 | 27 | calle | en la calle aparecen tus amigos, con curva de velocidad | fotos en marcha, textos listos |
| 71 | 13 | penal | chutas y atajas tu propio penal | textos listos |
| 72 | 08 | moto | saltas y caes sobre la moto | |
| 73 | 22 | cafe | sacas el café de la pantalla del celular | tomas en marcha |
| 74 | 30 | libros | los libros caen de la pantalla | |
| 75 | 19 | zapato-vuela | el zapato vuela hacia ti | |
| 76 | 05 | plato | el plato se arma solo | |
| 77 | 24 | carro | el carro aparece y desaparece en la calle | |
| 78 | 02 | cumple | fotos de niño alineadas por los ojos y la torta | |
| 79 | 07 | horizonte | el horizonte en espejo | |
| 80 | 26 | lugar | el nombre del lugar sale detrás de ti | |
| 81 | 01 | letra | letra de la canción detrás de ti y datos digitales | |
| 82 | 12 | seguimiento | la cámara te sigue y el texto queda en ti | |
| 83 | 15 | texto-mano | el texto se mueve con tu mano | |
| 84 | 20 | love | la rueda es la O de LOVE | |
| 85 | 16 | clones-cielo | copias tuyas en el cielo | |
| 86 | 23 | correr | la carrera se dibuja en el cuerpo y salen tus datos | |
| 87 | 28 | alma | dos lugares alternados al ritmo | |
| 88 | 29 | exposicion | subes la exposición y anochece de un golpe | |
| 89 | 31 | giro | el cuadro gira alrededor de tu pecho (fotogramas clave) | |

Orden: primero los de cortar y unir (60–69), luego los de capas, texto y máscaras.

## Fallos de la app encontrados

- **Cerrar Flip en plena transcripción (0.37.1, 2026-12-27, sin confirmar):** los dos cierres de esa noche fueron de
  Jorge, que cerró la ventana por error; no es por transcribir muchos clips. Windows anotó un 0xc0000005
  (desplazamiento 0x16689c0) en al menos uno: puede haber un fallo menor al salir con una transcripción en marcha.

## Cómo se hace cada reel de «dos clips, dos cortes» (kit `E:\FlipStudio\pruebas\virales`)

1. Fijas (`klein.py`) y tomas (`gen.py flf`), unidas con `steve/arma.py`; `<reel>/une.json` con los cortes.
2. `steve/voces.sh <reel>`; `steve/graba_pc.sh <reel>` (ventana, 0.38.0) y `cola_cel.sh "<reel>:es en"` (celular).
3. `steve/arma_reel.sh <reel> <pc|android> "es en" <canción>`: sección gratis, montaje y sonido.
4. Textos en `steve/textos.json` → `steve/textos_lote.py`; `entregar.py <reel>-<pc|android>`.

En PC la app se ve en tres filas (vista previa, botones, pistas) para que se lea en un celular. El círculo rojo empieza 0,6 s antes del toque y se quita al tocar.

**Empalme exacto (Jorge, 2026-12-27):** la foto del corte del lugar 2 se hace editando la del lugar 1; se mide con
`steve/casa.py` (menos de 3 px a 1080p) y el resultado con `steve/junta_mide.py`. Sin caras ni ojos deformados.
`une_montar.py` busca solo el instante en que la vista previa cruza el corte y salta el negro del segundo clip.
