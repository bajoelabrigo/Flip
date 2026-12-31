# El carro y la mano (pedido de Jorge, 2026-12-30)

Referencia: youtube.com/watch?v=bFLz7TZIVvo, segundos 0 a 35 («I Tried Blood»). Solo se mira, no se descarga.
Orden que pidió: 1) terminar el tutorial de «Luz real»; 2) recrear las dos tomas con nuestro motor; 3) tutorial de lo que se puede lograr
con Flip Studio; 4) corregir los errores que salgan; 5) publicar la versión nueva (0.42) y la página.

## Lo que dice su descripción
- Los dos videos que compara con Blender son el fútbol (2 h 23 min contra 48 min) y la mano (2 h 10 min contra 17 min). El carro sale en la introducción, sin comparación.
- Admite que en Bloodshot la calidad fue algo menor y que los tiempos son solo de render. Son de su computadora: no compararlos con los nuestros como si fueran iguales.
- Sus personajes son modelos 3D generados con Higgsfield (de pago); no están dibujados por código.

## Toma 1: el carro (11 a 17 s)
- 10,8 a 11,6: la cámara entra en un monitor sobre un escritorio, y el monitor se vuelve la toma.
- 11,8 a 14,4: auto deportivo rojo visto de tres cuartos por delante, corriendo hacia la cámara, que va delante a la misma velocidad. Casi no cambia de tamaño (0,55 del ancho). Se mueven el asfalto, la raya blanca, la baranda y los árboles, con mucho barrido. Sombra dura del auto en el suelo, sol detrás a la derecha.
- 14,4 a 15,8: la cámara sube y retrocede; el auto baja y sale por abajo; se ve la curva entre pinos.
- 16,2 a 17: sigue subiendo hasta la cordillera nevada, con niebla en el valle, y entra en las nubes: ese blanco une con la mano.
- El nuestro: auto propio, sin marca ni forma reconocible de una marca real.

## Toma 2: la mano (17,8 a 24 s)
- 17,8: nubes borrosas. 18,4 a 19,2: la mano entra por la izquierda, con los dedos doblados, y se abre.
- 19,7 a 20,5: aparece nieve en granos en el dorso y se extiende hacia los dedos y el brazo.
- 20,9 a 21,7: todo es nieve; la cámara se acerca y los dedos ya son lomas; el brazo empieza a quebrarse en roca.
- 22,1 a 24: suben picos de roca con nieve; termina en cordillera.

## Lo que falta resolver
- Una mano realista: por código (formas unidas) o un modelo 3D con licencia libre. Descargar un modelo necesita el permiso de Jorge.
- Terreno de montaña, bosque y carretera por código; barrido fuerte; pintura de auto con reflejos; niebla por altura.

## Después: el rally (pedido por Jorge el 2026-12-30)

Referencia: https://www.youtube.com/watch?v=oQdQn2f6JFY (desde 5:19; la animación entera está en 0:00–0:34). Con su tutorial, es y en.
- **0–3 s:** desierto con arbustos, cerros y rocas rojas delante; un carro de rally antiguo llega de lejos levantando una nube de polvo.
- **3–9 s:** salta una loma visto de perfil, en el aire, con polvo detrás y piedras que caen; la imagen pasa de acabada a líneas de malla y otra vez a acabada.
- **9–12 s:** el mismo salto en la nieve. **Resto:** dos carros (uno rojo, otro oscuro) corren juntos en una curva de tierra.
- Nuestro: carros propios de los ochenta, cuadrados, con faros redondos delante; sin marcas ni números copiados (podemos poner el logo de Flip Studio).
- Ya tenemos: carro por fórmulas (`carro-modelo.js`), terreno (`monte.js`), polvo y humo, física, piedras. Falta: suspensión y salto con física, arbustos secos, polvo que sigue las ruedas, vista de malla.
- Dicen en el video que la diferencia entre 64 pasadas y muchas menos casi no se nota: en nuestro tutorial, solo tiempos medidos en este equipo.

## Estado (2026-12-30)
Carro, carretera, valle y nube: hechos en borrador. Mano, nieve y cordillera: borrador completo de 8 s. Mano sacada de MakeHuman (CC0, permiso de Jorge). Copias en `E:\FlipStudio\pruebas\mano\copia`. Faltan los finales en 1080p, el sonido y unir las dos tomas en la nube.

### 2026-12-30, 16:10
- `flip/hand.js`, `flip/car.js` (`car`, `rally`, `ride`), `flip/terrain.js` (`land`, `woods`, `bushes`, `road`) y `sound.engine` ya son piezas del motor. Escenas hechas con ellas en `E:\FlipStudio\pruebas\bloodshot\escenas`: `mano5.js`, `carro3.js`, `rally1.js` (las tres con su sonido).
- Rally: 16 s, cuatro tomas (lejos, salto con vista de malla, nieve, curva con dos carros). Falta ver las últimas mejoras (suelo fino, cielo, carros más juntos) y el final en 1080p.
- Arreglado: Claude Code no podía usar `check_scene` ni `preview_scene`; ahora van solas dentro de `apply`. Falta comprobarlo en la app compilada.

## Tutorial «carro y mano»: la línea de los más vistos (Jorge, 2026-12-30)

Video aprobado por Jorge el 2026-12-30 (`bloodshot\salida\carro-mano.mp4`). Pidió un tutorial más impactante, con el guion y la línea de los tutoriales de mayor tendencia. Estudiados en YouTube (vistas del 2026-12-30): `8DVWyRjdcXA` (1,1 M en 7 días), `xYR6AItHfFI` (710 mil en 3 semanas, 5 min), `eugYyyPykKk` (3,1 M en 2 semanas) y `bFLz7TZIVvo` (172 mil en 1 día).

Lo que se repite:
- 0–3 s: el resultado terminado y una cifra enorme. Nada de saludo ni de instalación.
- 3–25 s: «lo hice yo», «sin Blender», los dos o tres programas con su icono, y la promesa en pocos pasos.
- Un rótulo grande por paso; una imagen nueva casi en cada frase (2 a 4 s), tarjetas inclinadas, pantalla ampliada en una sola cosa.
- El borrador feo al lado del final. Preguntas que el público se haría («¿por qué parece real?»).
- El resultado completo al final, sin voz encima, y una pregunta para comentar.

Guion en `pruebas\claude\carro\guion.json` (18 frases, es y en). Solo datos medidos: 438 cuadros; el final tardó cerca de una hora en la PC de Jorge. Sin copiar frases ni imágenes de esos videos.

## Después del carro: tutorial del dominó (Jorge, 2026-12-30)

Misma línea que el carro, a partir de un video parecido y en tendencia. Idea central: Flip Studio no solo edita, crea animaciones sin motor de video, sin tarjeta gráfica potente y a costo 0, comparado con Blender y con uno de pago (Higgsfield). Antes de decirlo: medir el render sin tarjeta potente, mirar los precios del día y aclarar que la cuenta de Claude puede ser de pago.

### Lo que se vio en YouTube (2026-12-30)

- Dominó en cadena, vistas: «Big Domino Effect V2» 327 M (corto), «Domino Effect V10» 117 M (0:49), «Spiral» 115 M (11 s), «Real Giant Domino Effect» 75 M (0:38, de pequeño a gigante), «V4» 66 M (0:47). Los tutoriales de dominó en Blender apenas pasan de 10 000: el gancho es la caída, no la clase. Forma ganadora: menos de un minuto, piezas que crecen, sin cortes.
- La comparación que mueve gente ahora: «sin Higgsfield» 711 000 en 13 días, «ingeniería inversa de Higgsfield… gratis» 329 000 en 8 días, «Olvídate de Blender» 240 000 en 3 semanas, «ahorrar créditos» 1 M y 382 000, «sin GPU» 20 000 a 216 000.
- Precios de Higgsfield: su blog (octubre de 2026) da Starter 19 US$/mes con 270 créditos, Plus 59 y Ultra desde 129, y dice que cambian según el país. Mirar su página el día de grabar.
- Blender también es gratis: la comparación con Blender es «no hay que aprenderlo», nunca el precio.
- Cómo está hecho el de 327 M (32 s, vertical, sin texto ni voz): una persona agachada empuja con un dedo una ficha diminuta en el pasto de un parque (0–3 s); cada ficha es más grande que la anterior; la cámara, en mano como un celular, retrocede y sube con la caída (3–25 s) hasta que las últimas son edificios al lado de la ciudad del fondo; la última tarda en caer y golpea fuerte; termina lejos, con toda la fila en el suelo (27–32 s). Lo que engancha: la escala que no para de crecer y la espera de la última.
- La nuestra: mismo crecimiento (cada ficha 1,5 veces la anterior, lo que puede tumbar una ficha de verdad), con nuestro lugar y nuestro empujón (sin persona ni ciudad reales), cámara en mano, luz de tarde, y la última con el logo de Flip.

### Estado (2026-12-30, 20:50)

- Carro: guion, imágenes grandes, borrador, colores, portadas y textos listos (`pruebas\claude\carro`: `carpeta.py`, `tiempo.py`, `plan.py`, `monta.py`, `mezcla.py`, `portada.py`; escena `bloodshot\escenas\placas.js`). Faltan: voces en inglés, grabar a Claude y Flip, montar es y en.
- Dominó gigante: `bloodshot\escenas\gigante.js` con la caída calculada en `gigante.json` (`domino42\cinta.mjs`): 15 fichas, de 5 cm a 14,6 m, cada una 1,5 veces la anterior, grosor .105 y hueco .52 de la altura (con más grosor no caen). `data.draft` = borrador rápido.
- Rally en 1080p: `--rango` desde el último cuadro de `cuadros\rally1\v1798679149288_*`, con `datos.json` en `{}`.
- Las voces usan el procesador: no van más rápido en paralelo.
- 21:20: rally entero en 1080p (`bloodshot\salida\rally1-mudo.mp4` + `rally1.wav`). Dominó final dibujándose en 1080 x 1920 (`cuadros\gigante\v1798683500359_*`, 720 cuadros; reanudar con `--rango`); su sonido, `gigante-son.wav`. Guiones del dominó y del rally en `pruebas\claude\{domino,rally}\guion.md`.
- Frases que la voz local dice mal al empezar: «Cero…», «Paso dos:», «Feo, sí», «Zero…». Se cambiaron en el guion del carro.

## Estado 2026-12-30, 23:00
- Tutorial del carro terminado: cuatro videos (vertical y horizontal, es y en), portadas y textos en `E:\FlipStudio\Tutoriales-Claude\carro`. El horizontal en español, aprobado por Jorge. Falta ponerlo en la rama `web/v0.42`.
- Rally aprobado; su tutorial va después del dominó.
- Dominó: guion en `pruebas\claude\domino\guion2.py`; el dibujo final (720 cuadros) sigue con `--rango 150-719 --pre v1798683500359`.
- **Visto en ventana (2026-12-30, 23:55, `ebe0e`):** los avisos ya no tapan «Detener» (`ToastHost.lift`); Escape cierra cuadros y menús. Antes no cerraba ninguno: `clearSelection` es un atajo de toda la app y se la quedaba; ahora se apaga con un cuadro abierto (`overlayModalCount`) y los menús se anotan con `notePopupOpen`.
- Falta ver: el skill dice que las operaciones de escena van dentro de `apply` (se ve al grabar el dominó).
- Windows en GitHub: `tst_editorstate` se cerró una vez dentro del OpenGL simulado de la máquina, al terminar un hilo; se repite el trabajo (52902364617).
