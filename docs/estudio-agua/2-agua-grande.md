# Estudio del agua «grande»: cómo se comporta y cómo dibujarla en 2D

Para el generador de VFX de Flip Studio: formas planas tipo dibujo animado (color base, zonas
gruesas más oscuras, zonas finas más claras, espuma blanca y brillitos blancos), animadas cuadro
por cuadro, casi siempre «de a dos» (un dibujo cada 2 cuadros: 12 dibujos por segundo a 24 fps).

Todo lo de aquí sale de cómo se porta el agua de verdad (libros de oceanografía en línea,
Wikipedia, guías de río y de surf, estudios de chorros). Nada es copia de ningún dibujo.
Cuando un número es una cuenta nuestra a partir de una fórmula (no lo dice la fuente tal cual),
va marcado como **(cuenta)**.

---

## 0. Reglas que sirven para todo el estudio

**Gravedad y tiempos.** Todo lo que cae lo hace igual: en `t` segundos recorre `4,9 × t²` metros
y va a `9,8 × t` m/s. Un chorro que sube a una altura `H` tarda `√(2H/9,8)` en subir y lo mismo en
bajar **(cuenta)**:

| Altura | Tiempo de subida (o de caída) | A 24 fps |
|---|---|---|
| 0,5 m | 0,32 s | 8 cuadros |
| 2 m | 0,64 s | 15 cuadros |
| 5 m | 1,0 s | 24 cuadros |
| 20 m | 2,0 s | 48 cuadros |
| 44 m (Old Faithful) | 3,0 s | 72 cuadros |

En dibujo animado lo que cae **acelera**: los espacios entre una posición y la siguiente crecen
cuadro a cuadro (1, 3, 5, 7… unidades). Si caen a velocidad pareja se ven como «subidos a una cinta».

**Qué se mueve y qué se queda.** En casi toda el agua grande la **forma** se queda (la ola en el
mismo lugar de la roca, la cortina de la cascada, el hoyo del río) y lo que corre es la **textura**
(espuma, rayas, brillos). Esa es la base de los bucles: forma fija con un temblor leve + textura que
se desliza y vuelve a empezar.

**Bucles.** El bucle dura un número entero de ciclos de cada capa. Si la ola pasa cada 16 cuadros y
la espuma cada 32, el bucle de 32 cuadros cierra perfecto. Conviene elegir periodos que sean
múltiplos de 2 (por ir de a dos) y, mejor, de 4.

**Qué lo hace parecer falso (para todo):**
- Que todo se mueva a la misma velocidad y en el mismo ritmo (metrónomo). El agua real tiene
  grupos: varias olas chicas, una o dos grandes, otra vez chicas.
- Espuma que aparece de la nada. La espuma **nace** donde el agua se rompe (cresta que revienta,
  golpe contra roca, caída) y **muere** después: se estira, se rompe en encaje, se vuelve puntitos y
  desaparece. (Coincide con la regla de Jorge: causa → efecto → se apaga.)
- Brillos fijos. El brillo es un reflejo: aparece y se apaga rápido (2–4 cuadros) y salta de lugar.
- Simetría perfecta. Las crestas reales son un poco distintas entre sí.

---

## 1. Mar en calma

### Lo que se ve
- **Mar de fondo (swell):** olas largas, lisas, redondeadas, que llegan de una tormenta lejana. Ya
  no las empuja el viento local y vienen ordenadas, en la misma dirección y con largo parecido.
- **Perfil:** cresta **aguda** y valle **plano y ancho** (forma de «trocoide», como la curva que
  dibuja un punto de una rueda que gira, pero dada vuelta). Mientras más empinada la ola, más
  puntiaguda la cresta y más plano el valle. En el límite teórico la cresta llega a ser una punta.
- **Grupos de olas:** las olas no llegan todas iguales sino en paquetes. En aguas profundas **el
  grupo avanza a la mitad de la velocidad de cada ola**: cada ola nace chiquita en la cola del grupo,
  crece al pasar por el medio y se achica hasta desaparecer en la punta. Es el detalle que más
  delata un mar «de verdad».
- **Movimiento del agua:** el agua no viaja con la ola; cada gotita da **vueltas en círculo**
  (sube en el frente, va hacia adelante en la cresta, baja por detrás y vuelve atrás en el valle).
  El círculo de la superficie mide lo mismo que la altura de la ola y se achica con la profundidad
  hasta casi nada a media longitud de ola. Un objeto flotando sube y baja y se mece un poco adelante
  y atrás, pero **no avanza**.
- **Ondas de viento (rizos o «capilares»):** encima de todo, rizos de menos de 1,7 cm de largo. Los
  sostiene la tensión del agua, no la gravedad. Una ráfaga suave los hace aparecer en manchas que
  corren sobre el agua («patas de gato»): una zona más oscura y opaca que avanza y se borra.
- **Brillos:** donde el agua está lisa, el sol se refleja como espejo (blanco plateado); donde el
  viento la arruga, se ve más oscura. Los destellos chicos son facetas de la superficie que por un
  instante quedan apuntando justo al ojo.

### Números
- Velocidad de una ola en aguas profundas: `c = 1,56 × T` m/s (T = periodo en segundos); largo
  `λ = 1,56 × T²` m. **(cuenta)**:

| Periodo | Largo de ola | Velocidad |
|---|---|---|
| 3 s (marejadilla) | 14 m | 4,7 m/s |
| 6 s | 56 m | 9,4 m/s |
| 10 s (mar de fondo) | 156 m | 15,6 m/s |
| 15 s (mar de fondo muy lejano) | 351 m | 23 m/s |

- Olas de viento: periodos de hasta unos 20 s; mar totalmente formado entre 3 s (viento de 19 km/h,
  olas de 0,27 m) y 14 s (viento de 92 km/h, olas de 15 m).
- Las olas largas van más rápido: después de una tormenta llegan primero las de periodo largo.
- Límite de empinamiento: una ola rompe cuando su altura pasa de ~1/7 de su largo (0,14–0,17).
  Un mar tranquilo dibujado tiene que quedar **muy** por debajo: altura de 1/20 a 1/40 del largo.
- Rizos: largo menor a 1,7 cm, velocidad mínima ~0,23 m/s.

### Cómo pasarlo al 2D
- **Capas:** (1) mar de fondo, 2–3 bandas horizontales de crestas, más chicas y juntas hacia el
  horizonte; (2) rizos y patas de gato como manchitas de un tono más oscuro; (3) brillos.
- **Perfil de lado:** cresta en punta suave + valle largo y plano. Nunca una sinusoide pareja (se
  ve «de gelatina»). Color oscuro en la cara que mira lejos de la luz, claro en la cresta fina.
- **Tiempo:** en pantalla, una ola de mar de fondo pasa en 2–4 s (48–96 cuadros a 24 fps). En
  estilizado, de a dos, un ciclo de 48 cuadros con la cresta desplazándose 1/24 del largo por
  dibujo. Los objetos flotantes: círculo pequeño con el mismo periodo, adelantado un cuarto de
  ciclo (suben antes de que llegue la cresta).
- **Grupo:** dar a las crestas una «envolvente» que avanza a la mitad de velocidad; la altura de
  cada cresta = altura de la envolvente donde está. Ya con eso el mar deja de ser metrónomo.
- **Brillos:** puntos o estrellitas blancas de 2–4 cuadros, concentrados en una franja (el camino
  del sol), que aparecen en la cara lisa de las crestas y saltan de lugar en cada dibujo. Muchos y
  chicos lejos, pocos y más grandes cerca.
- **Patas de gato:** manchas oscuras con forma de abanico que cruzan en 1–2 s y se desvanecen
  desde el borde de atrás.

---

## 2. Mar picado y tormenta

### Lo que se ve
- **Mar de viento vs. mar de fondo:** el de viento es corto, empinado, desordenado, con crestas que
  revientan; el de fondo es largo y liso. En una tormenta están los dos a la vez y pueden venir de
  direcciones distintas: **mar cruzado**, con picos que suben donde se suman dos crestas y
  «pirámides» de agua que aparecen y se hunden en el lugar.
- **Borregos (cabrillas, whitecaps):** la cresta se vuelve inestable y se derrama espuma blanca por
  el frente. Duran poco: la espuma queda detrás como mancha que se estira en líneas.
- **Rayas de espuma:** con viento fuerte la espuma de los borregos se estira en **líneas paralelas
  a la dirección del viento**. Con más viento, más largas, más juntas y más densas.
- **Spindrift (rocío arrancado):** el viento arranca la punta de las crestas y la lanza como un
  velo de gotitas hacia adelante y abajo del viento.
- **Ola gigante (rogue):** una ola de más del doble de la altura media del tercio de olas más
  grandes. Se ve como una «pared de agua» con frente empinado, con un valle muy hondo delante y
  detrás. Dura unos minutos antes de romper o achicarse, y a veces vienen varias juntas.

### Escala de Beaufort (lo que se ve en cada nivel)

| Fuerza | Viento (m/s) | Olas (m) | Aspecto |
|---|---|---|---|
| 0 | 0–0,2 | 0 | Espejo |
| 1 | 0,3–1,5 | 0–0,3 | Rizos como escamas, sin espuma |
| 2 | 1,6–3,3 | 0,3–0,6 | Olitas cortas, crestas vidriosas que no rompen |
| 3 | 3,4–5,4 | 0,6–1,2 | Algunas crestas empiezan a romper, borregos sueltos |
| 4 | 5,5–7,9 | 1–2 | Olas más largas, borregos frecuentes |
| 5 | 8–10,7 | 2–3 | Muchos borregos, algo de rocío |
| 6 | 10,8–13,8 | 3–4 | Olas grandes, crestas blancas extensas, rocío |
| 7 | 13,9–17,1 | 4–5,5 | El mar «se amontona», la espuma corre en rayas, empieza el spindrift |
| 8 | 17,2–20,7 | 5,5–7,5 | Bordes de las crestas deshechos en spindrift, rayas claras |
| 9 | 20,8–24,4 | 7–10 | Rayas densas, el mar «rueda», el rocío tapa la vista |
| 10 | 24,5–28,4 | 9–12,5 | Crestas largas que cuelgan, el mar se ve blanco |
| 11 | 28,5–32,6 | 11,5–16 | Olas que tapan barcos, mar cubierto de largas manchas de espuma |
| 12 | ≥ 32,7 | ≥ 14 | Aire lleno de espuma y rocío, mar todo blanco, casi no se ve |

Récords: 29,1 m (barco RRS Discovery), 32,3 m (boya, tifón Krosa, 2007); ola Draupner (1995):
25,6 m de altura total con olas vecinas de unos 12 m.

### Cómo pasarlo al 2D
- **Elegir el nivel con la escala de arriba** y dibujar exactamente lo que dice: así un usuario
  puede pedir «Beaufort 4» o «Beaufort 9» y el efecto es coherente. Lo más fácil de leer: la
  cantidad de espuma blanca sobre el color del agua (de 0 % a casi 100 %).
- **Color:** más gris-verde y oscuro que el mar en calma; las caras de las olas casi negras, la
  espuma muy blanca. El contraste dice «tormenta».
- **Borrego:** 3 tiempos. Cresta que se pone en punta (2 dibujos) → espuma que se derrama por el
  frente (3–4 dibujos) → mancha que queda atrás, se estira en el sentido del viento y se rompe en
  encaje (8–12 dibujos). Nunca aparecer y desaparecer en el mismo lugar.
- **Rayas:** líneas blancas finas, todas en la dirección del viento, que se deslizan despacio (más
  lento que las olas) y se cortan y vuelven a formar.
- **Spindrift:** velo de puntitos blancos que sale de la cresta con el viento, en arco hacia
  adelante y abajo, y se disuelve en 4–8 cuadros. Va **siempre a favor del viento**, aunque la ola
  vaya en otra dirección.
- **Mar cruzado:** dos trenes de olas en ángulos distintos; donde se cruzan las crestas aparece un
  pico que sube rápido, revienta en espuma y se hunde. Es lo que da el aspecto «caótico» sin ser
  ruido al azar.
- **Ola gigante:** anunciarla con el valle hondo **antes** (el agua baja y se ve la cara inclinada),
  luego la pared, el frente casi vertical y espuma en la cresta. Más lenta en pantalla que las
  olas chicas (lo grande se mueve «pesado»).
- **Tiempos:** mar de viento corto, de 0,5–1,5 s por ola en pantalla (12–36 cuadros). Movimiento de
  cámara (balanceo) ayuda mucho en tormenta.

---

## 3. Olas que rompen en la orilla

### Lo que se ve, en orden
1. **Crecimiento al llegar (asomeramiento):** al tocar fondo, la ola se frena por abajo, se acorta,
   **crece** y se empina. Las olas se amontonan más juntas cerca de la playa.
2. **Rompe** cuando el agua de la cresta va más rápido que la ola: más o menos cuando la
   profundidad baja a ~1,3 veces la altura de la ola (altura ≈ 0,78–0,8 de la profundidad).
3. **Tipo de rompiente** (depende de lo inclinado del fondo y del periodo):
   - **Derramada (spilling):** fondo suave. La cresta se vuelve inestable y la espuma baja
     rodando por el frente; rompe despacio y por un buen trecho. Zona de rompientes ancha. Con
     viento hacia la costa es más común.
   - **De tubo (plunging):** fondo que sube de golpe (arrecife, banco de arena). La cresta se
     empina, se pone vertical, el **labio** se curva y cae delante, sobre el valle. Atrapa aire
     debajo (el estruendo), forma un remolino horizontal y luego **salta un chorro de espuma hacia
     arriba (splash-up)** donde golpeó el labio. Con viento desde tierra es más común. El tubo
     visto de lado puede ser cuadrado (más ancho que alto), redondo (1:1 a 2:1) o almendrado (más
     de 2:1).
   - **Colapsada (collapsing):** entre la de tubo y la que sube: la cresta no llega a curvarse, se
     desploma la parte de abajo del frente y deja espuma.
   - **Que sube (surging):** olas largas en playa muy empinada. La base sube por la arena y la
     cresta desaparece sin romper; casi sin espuma.
4. **Shore break:** en playas empinadas la ola revienta de golpe justo en la orilla, sobre la arena.
5. **Subida y bajada en la arena (swash y backwash):** después de romper, una lámina delgada de
   agua sube por la arena. **La subida es más rápida y más corta**; la bajada (resaca) va siempre
   derecho hacia el mar, acelera al final y dura más. El borde de la lámina es una línea de
   espuma burbujeante; al bajar, la espuma queda como **encaje** (red de agujeros) que se abre y se
   va borrando. La arena mojada queda más oscura y brillante y se aclara al secarse.

### Números
- Velocidad en agua poco profunda (menos de 1/20 del largo de la ola): `c = 3,13 × √profundidad`.
  En 1 m de agua, 3,1 m/s; en 2 m, 4,4 m/s **(cuenta con la fórmula)**.
- Rompe a una profundidad de ~1,3 × altura (una ola de 1,5 m rompe en ~2 m de agua).
- Tubo «bonito» para surfear: número de Iribarren aprox. 0,4–2,0.
- Cúspides de playa (las medialunas en la arena que deja el swash): separación de 10 cm a 50 m.
- **(cuenta)** Una ola de 1,5 m: el labio cae desde ~1,5 m → ~0,55 s (13 cuadros a 24 fps).

### Cómo pasarlo al 2D (ola de tubo de lado, la más pedida)
Secuencia de ~2 s, de a dos (24 dibujos):
1. Ola que crece y se empina: frente oscuro y grueso, la cresta se aclara al afinarse (4–6 dibujos).
2. Labio que se adelanta: una lengua **fina, clara y casi transparente** por arriba; el tubo de
   adentro muy oscuro (4 dibujos).
3. Caída del labio, acelerando (3–4 dibujos).
4. Impacto: estallido blanco que sube (splash-up) más o menos a la altura de la ola, con gotas que
   salen en abanico (2–3 dibujos de golpe; luego caen con gravedad).
5. Espuma que rueda hacia la orilla (masa blanca con borde de burbujas) y se va abriendo en encaje
   (el resto).
- **Lo que queda quieto:** el punto de la playa donde rompe. Si se hace bucle, que cada ola rompa
  en el mismo sitio con pequeñas diferencias de tamaño (3 o 4 variantes alternadas).
- **Swash en vista de arriba o en perspectiva:** lámina celeste muy clara con borde blanco que
  sube rápido (0,5–1 s) con forma de lengua, se detiene, y baja más despacio (1–2 s) dejando el
  encaje blanco que se abre y se borra. La lengua siguiente llega antes de que termine de borrarse
  el encaje anterior: eso conecta el bucle.
- **Falso:** que la espuma retroceda igual de rápido que avanzó; que la ola rompa a lo largo de toda
  la línea al mismo tiempo (en la realidad la rotura «corre» a lo largo de la cresta, de un lado al
  otro).

---

## 4. Olas contra rocas o contra un muro

### Lo que se ve
- **Contra un muro vertical liso:** la ola rebota. Si no rompe, la que llega y la que vuelve se
  suman y queda una **ola estacionaria** (clapotis): las crestas suben y bajan en el lugar sin
  avanzar, con el doble de la altura de la ola que llegaba, junto al muro. Si llega en diagonal, se
  forma un tejido de crestas cruzadas («en cuadrícula»).
- **Contra rocas o con olas grandes:** el agua sube pegada a la pared o sale disparada hacia arriba
  en **láminas** (al principio una lámina lisa que se abre como abanico) y en **penachos** (columnas
  que se deshacen en gotas arriba). Arriba se frena, se queda un instante «colgada» y **cae como
  lluvia** y cortinas. Luego la espuma **se escurre** por la roca: hilos blancos que bajan por las
  grietas, cascaditas por los escalones, y una mancha de espuma que flota y se abre alrededor.

### Números (cuentas con gravedad)
- Penacho de 5 m: sube en ~1 s, cae en ~1 s; de 15 m: ~1,75 s y ~1,75 s. Las gotas chicas caen más
  lento por el aire (velocidad máxima de una gota de lluvia grande ~9 m/s), por eso la parte de
  arriba del penacho «cuelga» y se vuelve neblina.
- Junto a un muro liso, el agua sube hasta ~2 veces la altura de la ola que llega (sin romper).

### Cómo pasarlo al 2D
- **Secuencia:** ola que llega (oscura) → golpe (1 dibujo de «aplastamiento» contra la roca) →
  lámina que sale rápido, lisa y clara (2–3 dibujos) → se abre y se rompe en dedos y gotas en la
  punta (3–4 dibujos) → se frena arriba (2 dibujos casi iguales: el «cuelgue») → cae en lluvia
  acelerando (6–10 dibujos) → espuma que se escurre y se abre (12–20 dibujos).
- **Ritmo:** subida rápida, cuelgue corto, caída más larga, desagüe lento. Esa asimetría es lo que
  lo hace natural; subir y bajar al mismo ritmo parece un resorte.
- **Color:** la lámina al salir es del color del agua y clara (fina); a medida que se rompe es más
  blanca; la neblina arriba, blanca con poca opacidad.
- **La roca:** queda fija; mojada (más oscura, con brillos) después del golpe y se va secando.
- **Bucle:** el golpe cada 3–6 s (olas que llegan), con la espuma del golpe anterior todavía
  escurriéndose cuando llega el siguiente.

---

## 5. Río en calma

### Lo que se ve
- **Flujo laminar:** en un tramo recto y sin obstáculos la superficie se ve lisa y oscura, como un
  espejo que se mueve; refleja el cielo y la orilla, y esos reflejos se ondulan despacio.
- La corriente es más rápida en el centro y más lenta en las orillas y el fondo (por el roce). La
  superficie va un poco más lenta que el agua que está justo debajo.
- **Rasgos lentos:**
  - **Hervideros (boils):** manchas lisas, redondas, un poco abombadas, donde el agua de abajo sube
    a la superficie y se abre hacia los lados empujando la basurita flotante. Miden más o menos la
    mitad de la profundidad y aparecen cada ~2 profundidades río abajo (observación de corrientes
    de marea, sirve como guía).
  - **Remolinos (eddies):** detrás de una roca o una curva el agua se queda, gira o hasta corre río
    arriba.
  - **Línea de remolino (eddy line):** costura entre la corriente y el remolino, con remolinitos que
    giran y a veces espuma. Una **costura (seam)** es donde se juntan dos corrientes que van para el
    mismo lado.
- **Alrededor de un palo o una roca que asoma:** delante, el agua se abomba un poco (cojín); detrás,
  una **estela en V** que se abre río abajo; si la corriente es rápida y la roca está apenas bajo la
  superficie, una **ola quieta** (no avanza) justo detrás.

### Números
- Estela en V en agua profunda: cada brazo forma **19,5°** con la dirección del flujo (V total de
  ~39°), sin importar la velocidad. Dentro de la V hay crestas curvas; los brazos son una hilera de
  olitas inclinadas ~53°.
- **(cuenta)** En agua poco profunda y rápida el ángulo cambia: `seno(ángulo) = √(9,8 × prof.) /
  velocidad`. Un arroyo de 20 cm de hondo a 2 m/s: brazos de ~44°; a 4 m/s, ~20°. Mientras más
  rápido, más cerrada la V.
- Ríos grandes y sin rápidos pueden correr a 15 km/h (Mackenzie, Canadá).

### Cómo pasarlo al 2D
- **Muy poco movimiento:** es lo que hace leer «calma». Reflejos en bandas horizontales que se
  ondulan de a dos con amplitud chica; líneas claras finas (rayas de corriente) que se deslizan
  despacio en la dirección del río. La velocidad en pantalla: algo que flota cruza el cuadro en 5–15 s.
- **Velocidad distinta por zona:** las líneas del centro más rápidas que las de la orilla. Si todo
  corre a la misma velocidad parece una cinta.
- **Hervidero:** círculo claro y liso que crece despacio (1–2 s) empujando hacia afuera las rayitas
  y desaparece; uno cada tanto, no en ritmo fijo.
- **Palo o roca:** la forma de la V queda **fija** (anclada al palo); lo que corre son las olitas a
  lo largo de los brazos, río abajo. Delante, un borde claro abombado; detrás, una línea oscura.
- **Remolino:** giro lento, con 2–3 espirales de espuma que dan vuelta y se van deshaciendo.

---

## 6. Río torrentoso, rápidos y crecidas

### Lo que se ve
- **V de agua lisa río abajo (lengua):** entre dos obstáculos, dos olas diagonales se juntan en una
  V que apunta río abajo; la punta marca el canal hondo. Es la entrada «limpia» a un rápido.
- **Olas estacionarias (tren de olas):** justo después de la punta de la V, olas lisas y grandes que
  **no se mueven de lugar**, una detrás de otra, cada vez más chicas. Las grandes rompen arriba en
  «pajares» (haystacks) de espuma.
- **Cojín (pillow):** delante de una roca el agua se amontona en una loma lisa antes de desviarse.
- **Hoyo o hidráulico (hole):** el agua cae por un escalón o sobre una roca y **vuelve río arriba**
  por la superficie. Cuatro partes: (1) caída lisa y oscura; (2) chorro que corre por el fondo;
  (3) línea de hervidero, donde el agua sube; (4) montón de espuma que recircula río arriba,
  blanco, rodando sobre sí mismo. Si el agua de la superficie va río arriba es un hoyo; si va río
  abajo, es una ola que revienta.
- **Salto hidráulico:** donde agua rápida y baja pasa de golpe a lenta y alta. Según qué tan rápida
  llega:

| Llegada (número de Froude) | Tipo | Altura después / antes | Aspecto |
|---|---|---|---|
| 1–1,7 | Ondulado | 1–2 | Ondas suaves en la superficie |
| 1,7–2,5 | Débil | 2–3,1 | Rodillos chicos, agua lisa después |
| 2,5–4,5 | Oscilante | 3,1–5,9 | El chorro sube y baja, olas grandes río abajo |
| 4,5–9 | Estable | 5,9–12 | Quieto en su lugar, mucha espuma |
| > 9 | Fuerte | > 12 | Superficie muy rugosa, olas río abajo |

  Largo del salto: ~4 veces la profundidad de después (débil) a ~6 veces (estable y fuerte).
- **Presas bajas:** hacen hoyos que no sueltan (rodillo parejo y ancho, espuma densa). Se ven menos
  peligrosas de lo que son.
- **Remolinos y líneas de remolino** con flujo en espiral (tirabuzón) a lo largo de la línea; en ríos
  de mucho caudal, hervideros y remolinos que se abren y cierran solos.
- **Trenes de espuma:** la espuma que sale de un hoyo o una ola rota viaja río abajo en hileras,
  marcando la corriente principal.
- **Crecida:** agua marrón opaca (lleva tierra), sin reflejos, con ramas, troncos y basura. El frente
  de una crecida repentina es una pared baja que avanza, cargada de restos; la superficie es
  abultada, con lomas que suben y bajan y no se repiten.

### Cómo pasarlo al 2D
- **La clave del rápido: la forma queda, el agua pasa.** Las olas estacionarias, los cojines y el
  hoyo están anclados a las rocas; se dibujan casi iguales en cada dibujo (temblor de 1–3 px). Lo que
  corre río abajo (rápido) es la textura: rayas, burbujas, trozos de espuma.
- **Hoyo:** el rodillo de espuma tiene manchas que giran **hacia río arriba** en la superficie
  (contra la corriente), y gotitas que saltan del borde. Ese giro al revés es lo que lo distingue.
- **Pajar:** la cresta de la ola estacionaria se rompe en espuma que se desprende y se va río abajo
  en 4–6 dibujos; se repite cada 8–16 cuadros con variaciones.
- **Colores:** caída lisa y lengua en verde oscuro; espuma blanca; zonas aireadas en un tono claro
  lechoso (el agua con aire se ve opaca y blanca).
- **Crecida:** color marrón con zonas más claras (lomas) y más oscuras (pozos), sin brillos o con
  muy pocos; objetos que flotan girando lentamente y bajando a la velocidad del agua; espuma
  amarillenta en las orillas. El frente avanza parejo y empuja restos delante.
- **Tiempo:** en un rápido, la textura cruza el cuadro en 0,5–2 s; la espuma vieja se desvanece
  dentro de ese tramo.

---

## 7. Cascadas, cataratas y vertederos

### Lo que se ve
- **El borde (labio):** el agua se acelera antes del borde (la superficie baja y se estira, se ve
  lisa y brillante) y sale en una curva. Arriba la lámina es **lisa, gruesa y oscura-transparente**.
- **Al caer:** el agua se acelera, la lámina **se adelgaza** y se rompe. La superficie primero tiene
  ondulaciones, después se vuelve rugosa, oscila y finalmente se deshace en **columnas, dedos y
  rayas** blancas (los estudios de chorros que caen describen cuatro estados: liso, rugoso,
  oscilante y deshecho). Al llenarse de aire el agua se frena un poco y la cortina **se ensancha**.
- **Un chorro redondo** (como el de una canilla) se rompe en gotas por la tensión del agua: se
  forman «cuellos» separados ~4,5 diámetros y el chorro se corta en gotas. Un chorro turbulento
  grande empieza a romperse a ~100 diámetros de la salida, y las gotas que se sueltan van al ~80 %
  de la velocidad del chorro.
- **Abajo (pileta de caída):** el golpe abre un pozo hondo; sale una **nube de neblina y rocío** que
  se levanta y se ensancha (en Yosemite la neblina de la cascada alta pasa de ~30 m de ancho arriba
  a ~90 m abajo). El agua sale de la pileta hirviendo de espuma y gira.
- **Tipos:** de caída libre (no toca la roca), cola de caballo (va pegada a la roca), abanico (se
  ensancha al bajar), en escalones (cascada), segmentada (varios chorros), cortina (lámina ancha),
  «ponchera» (se angosta y cae a una poza ancha).
- **Vertedero de presa:** lámina muy pareja y lisa en la cresta, luego se vuelve blanca al bajar por
  el plano inclinado, y al fondo un **salto hidráulico** (ver punto 6) con rodillo de espuma.

### Números (cuentas con gravedad)
| Caída | Velocidad al llegar (sin aire) | Tiempo de caída |
|---|---|---|
| 1 m | 4,4 m/s | 0,45 s |
| 10 m | 14 m/s | 1,4 s |
| 50 m | 31 m/s | 3,2 s |
| 100 m | 44 m/s | 4,5 s |

En cascadas altas el agua se deshace y frena por el aire, así que llega más lenta de lo que dice la
tabla; parte se vuelve neblina.

### Cómo pasarlo al 2D
- **La cortina queda fija; la textura cae.** La silueta de la cascada casi no cambia. Las rayas y
  manchas de adentro bajan, **acelerando**: arriba se mueven poco por dibujo, abajo mucho. Truco:
  la distancia entre dos rayas que salieron del borde una tras otra crece hacia abajo (rayas cortas
  y juntas arriba, largas y separadas abajo).
- **Por altura:** tercio de arriba liso y del color del agua con un brillo claro en el labio; tercio
  medio con rayas claras y primeros dedos; tercio de abajo casi todo blanco, deshilachado, con dedos
  sueltos y gotas.
- **El labio:** una franja clara y fina que **no se mueve** (marca el borde) + una línea oscura justo
  detrás (la lámina se curva).
- **Pileta:** espuma blanca que se abre en anillos desde el punto de golpe y se va; neblina en capas
  blancas semitransparentes que suben despacio y se ensanchan, más lentas que todo lo demás (ciclo de
  2–4 s). El agua de la poza más oscura con espuma que se aleja.
- **Bucle:** la textura de la cortina en un ciclo corto (8–16 cuadros); la neblina en uno largo
  (48–96). Ojo: si la cortina no acelera parece una persiana que baja.
- **Cascada en escalones:** cada escalón es una caída chica (sus cuentas de 0,3–1 m, 6–11 cuadros)
  con su espuma abajo; cada uno un poco desfasado del anterior.

---

## 8. Fuentes de agua, chorros, manguera y géiser

### Lo que se ve
- **Chorro de fuente o manguera:** al salir es una varilla lisa y brillante; sigue una parábola; en
  la parte alta y al bajar se ondula, se rompe en trozos y gotas (por la tensión del agua: cuellos
  cada ~4,5 diámetros). Las gotas siguen su propia parábola y caen como lluvia; donde golpean el
  agua hacen salpicaduras chiquitas y anillos.
- **Chorro vertical (fuente alta):** columna que sube, se frena arriba, se abre en una **corona** o
  sombrilla, y cae alrededor en cortinas y lluvia.
- **Géiser:** el agua del fondo se calienta por encima del punto de hervor porque la columna de agua
  de arriba la aprieta (como una olla a presión). Secuencia: (1) burbujas que suben y el agua que
  rebalsa y salpica un poco («preludio»); (2) al bajar la presión, el agua se vuelve vapor de golpe
  y sale una **mezcla de vapor y agua hirviendo**; (3) columna alta, blanca, con chorros que suben y
  bajan; (4) al enfriarse el agua, la columna baja, queda solo vapor y la cosa termina. Hay géiseres
  de pozo (fuente) que salen en ráfagas violentas, y de cono, en chorro parejo.

### Números
- Old Faithful (Yellowstone): 32–56 m de alto (promedio 44 m), dura 1,5–5 min, cada ~65 o ~91 min,
  14 000–32 000 litros por erupción. **(cuenta)** Para subir 44 m necesita salir a ~29 m/s.
- Strokkur (Islandia): ~30 m, unos segundos cada pocos minutos.
- El Tatio (Chile): chorros de ~6 m y columnas de vapor de más de 20 m.
- **(cuenta)** Una manguera a 10 m/s apuntada a 45° llega a ~10 m de distancia y a ~2,5 m de alto.
  Un chorro de fuente de 2 m tarda ~0,64 s en subir.

### Cómo pasarlo al 2D
- **Chorro continuo:** la **forma** del arco se dibuja casi fija. Dentro corren bultitos/cuellos a lo
  largo del arco (rápido al salir, más lento arriba, rápido otra vez al caer). Desde la mitad del
  arco, se desprenden gotas que siguen solas. Bucle de 8–16 cuadros para la textura.
- **Corona arriba:** gotas que salen en abanico desde el punto más alto y caen en parábolas; la
  corona «respira» (crece y se achica un poco) cada 0,5–1 s.
- **Géiser:** es un efecto de una sola vez con su historia: burbujeo y salpicones chicos (1–2 s) →
  disparo rápido de la columna (subida en ~1/3 del tiempo total) → columna alta que se mantiene con
  chorros que suben y bajan dentro (varios segundos) → el agua cae alrededor como lluvia mientras la
  columna se transforma en **vapor**, que sube lento, se ensancha y se deshace con el viento → queda
  una nube que se va. El vapor es la parte más lenta y la última en irse.
- **Falso:** gotas que caen todas al mismo tiempo; columna de géiser que baja como un ascensor.

---

## 9. Remolinos y vórtices (desagüe, maelstrom)

### Lo que se ve
- **Desagüe (tina o lavadero):** un embudo hundido en la superficie; afuera el agua gira despacio y
  cerca del centro muy rápido. En el centro puede haber un **núcleo de aire** que baja por el
  desagüe. Lo que flota da vueltas en espiral cada vez más rápido hasta caer.
- **Maelstrom o remolino de mar:** en estrechos con mucha marea; el real es un **sistema de
  corrientes cruzadas con varios remolinos** que se forman y se deshacen, no un embudo gigante único
  como en las películas. Superficie con líneas de espuma en espiral y zonas lisas.

### Números
- Saltstraumen (Noruega): en la marea más fuerte, remolinos de hasta ~10 m de diámetro y ~5 m de
  hondo.
- Moskstraumen (Lofoten): corrientes de 18–32 km/h. Corryvreckan (Escocia): ~18 km/h, olas de más
  de 9 m, se oye a 16 km.
- **Física útil para dibujar:** afuera del núcleo, la velocidad de giro es inversa a la distancia al
  centro (a la mitad de distancia, el doble de velocidad; y da la vuelta **4 veces más rápido**). El
  hundimiento de la superficie crece mucho cerca del centro (como 1/distancia²): por eso el embudo
  tiene paredes que se van poniendo verticales abajo, no un cono recto. La forma depende sobre todo
  de cuánta agua se va por el desagüe.

### Cómo pasarlo al 2D
- **Visto de arriba:** 3–6 líneas de espuma en espiral; cada una gira, y las de adentro mucho más
  rápido que las de afuera, así la espiral **se va enrollando** y las líneas se estiran y se
  cortan. Para el bucle: soltar una línea nueva afuera cada tanto y que las de adentro desaparezcan
  en el centro (causa → efecto → se apaga).
- **Visto de lado:** embudo con forma de trompeta (bordes curvos que se vuelven casi verticales
  abajo), oscuro adentro, borde claro donde se curva, brillo en la pared.
- **Tiempos:** borde exterior: una vuelta en 3–6 s; cerca del centro, una vuelta en 0,5–1 s.
- **Falso:** que todo gire como un disco rígido (misma velocidad angular). Es el error más común.

---

## 10. Agua quieta: lago, vaso que se mueve, tina

### Lo que se ve
- **Lago en calma:** espejo, con reflejos nítidos que se rompen en líneas cuando pasa una brisa
  (rizos y patas de gato, punto 1). Una gota o una piedra hace anillos que se abren y se debilitan.
- **Seiche (ola de la poza entera):** toda el agua de una poza se mece de un lado al otro: un extremo
  sube mientras el otro baja y el centro casi no se mueve. En lagos grandes dura minutos u horas.
- **Vaso que se mueve (oleaje dentro de un recipiente):** al empujar o frenar el vaso, el agua sube
  por un lado, baja por el otro y se mece unas cuantas veces cada vez menos. El primer modo (el más
  común) es el de «subibaja»: la superficie se inclina como una tabla. Con un empujón fuerte el agua
  se empina en la pared, forma una ola que corre y puede salpicar por el borde.
- **Tina:** mismo subibaja pero más lento, con olas que van y vuelven reflejándose en las paredes.

### Números
- Periodo del subibaja de una poza rectangular: `T = 2 × largo / √(9,8 × profundidad)`; el segundo
  modo dura la mitad y el tercero un tercio. Ejemplos reales: lago de Ginebra 73 min a lo largo y
  10 min a lo ancho; poza de 5 km y 10 m de hondo, ~17 min.
- **(cuenta)** Tina de 1,5 m de largo con 30 cm de agua: ~1,75 s por vaivén completo (42 cuadros a
  24 fps).
- **(cuenta)** Vaso o taza de 7–8 cm de diámetro con agua: el primer modo está en ~3–3,5 vaivenes por
  segundo → un vaivén cada ~7–8 cuadros a 24 fps. Por eso el agua de un vaso «tiembla» rápido; un
  balde o una tina se mecen mucho más lento.
- Anillos de una gota: los de rizo (menos de 1,7 cm) viajan a ~0,23 m/s o más.

### Cómo pasarlo al 2D
- **Vaso:** la superficie es una línea que se inclina de un lado al otro alrededor del centro; el
  color oscuro abajo y una franja clara en la superficie (menisco), brillo en la pared. Después de
  un golpe: 4–6 vaivenes que se achican (cada uno ~70 % del anterior), con el periodo de la tabla. Si
  es de a dos, 4 dibujos por vaivén: es poco, así que conviene ir de a uno para un vaso.
- **Lo que hace leer «vaso»:** que el agua siga moviéndose **después** de que el vaso se detiene,
  con retraso (el agua va «atrasada» un cuarto de vaivén respecto al vaso).
- **Lago:** casi todo fijo; reflejos en bandas que tiemblan poco; anillos de gota que se agrandan
  parejo y se desvanecen en 1–2 s; si se quiere vida, una pata de gato que cruza cada tanto.
- **Tina:** igual que el vaso pero más lento y con 1–2 olitas que rebotan entre las paredes.

---

## Resumen para el generador (qué parámetros ofrecer)

| Efecto | Lo que queda fijo | Lo que corre | Bucle sugerido (24 fps) | Lo que lo hace real |
|---|---|---|---|---|
| Mar en calma | Bandas del horizonte | Crestas, brillos, rizos | 48–96 cuadros | Grupos de olas, cresta en punta y valle plano |
| Tormenta | — (todo se mueve) | Olas, espuma, spindrift | 24–48 | Espuma en rayas a favor del viento, nivel Beaufort coherente |
| Ola en la orilla | Punto de rotura | Ola, labio, espuma, swash | 48–72 | Rotura que corre a lo largo de la cresta, resaca más lenta que la subida |
| Golpe en roca | La roca | Lámina, penacho, lluvia, desagüe | 72–144 | Subida rápida, cuelgue, caída larga |
| Río en calma | V de los palos, orillas | Rayas, reflejos, hervideros | 96+ | Centro más rápido que orillas, poco movimiento |
| Rápidos | Olas quietas, hoyos, cojines | Textura, espuma, trenes | 16–32 | Forma anclada a las rocas, espuma del hoyo que va río arriba |
| Cascada | Silueta y labio | Rayas que caen acelerando, neblina | 8–16 (cortina) / 48–96 (neblina) | Aceleración hacia abajo, se ensancha y se blanquea |
| Chorro / fuente | Arco | Cuellos y gotas | 8–16 | Gotas con parábola propia, corona que respira |
| Géiser | Boca | Columna, lluvia, vapor | Una vez (5–10 s) | Preludio, disparo, sostén, vapor lento al final |
| Remolino | Centro | Espirales | 48–96 | Adentro gira mucho más rápido (no es un disco) |
| Vaso / tina | Recipiente | Superficie que se mece | Vaso 8 cuadros por vaivén, tina ~42 | Retraso y decaimiento después del golpe |

---

## Fuentes

- https://en.wikipedia.org/wiki/Trochoidal_wave
- https://en.wikipedia.org/wiki/Wind_wave
- https://en.wikipedia.org/wiki/Capillary_wave
- https://en.wikipedia.org/wiki/Beaufort_scale
- https://en.wikipedia.org/wiki/Rogue_wave
- https://en.wikipedia.org/wiki/Breaking_wave
- https://en.wikipedia.org/wiki/Swash
- https://en.wikipedia.org/wiki/Clapotis
- https://en.wikipedia.org/wiki/Sunglint
- https://en.wikipedia.org/wiki/Kelvin_wake_pattern
- https://en.wikipedia.org/wiki/Hydraulic_jump
- https://en.wikipedia.org/wiki/Whitewater
- https://en.wikipedia.org/wiki/Waterfall
- https://en.wikipedia.org/wiki/Plunge_pool
- https://en.wikipedia.org/wiki/Plateau%E2%80%93Rayleigh_instability
- https://en.wikipedia.org/wiki/Geyser
- https://en.wikipedia.org/wiki/Old_Faithful
- https://en.wikipedia.org/wiki/Whirlpool
- https://en.wikipedia.org/wiki/Seiche
- https://en.wikipedia.org/wiki/Sloshing
- https://geo.libretexts.org/Bookshelves/Oceanography/Book:_Introduction_to_Oceanography_(Webb)/10:_Waves/10.01:_Wave_Basics
  (libro de oceanografía de Webb: límite 1/7, base de la ola, velocidades en aguas profundas y bajas)
- https://noaa.gov/node/10166 (NOAA Ocean Explorer, movimiento circular del agua; leído en el resumen del buscador)
- https://surfsimply.com/magazine/why-and-how-waves-break (rotura a ~1,3 × altura, formas del tubo, Iribarren)
- https://rescue.borealriver.com/blogs/swiftwater-and-whitewater/hydrology (lectura del río: V, olas estacionarias, cojines, hoyos, hervideros)
- https://www.whitewaterguidebook.com/what-are-the-different-types-of-river-currents/ (líneas de remolino y hervideros; resumen del buscador)
- https://ascelibrary.com/doi/10.1061/%28ASCE%29HY.1943-7900.0001188 (rotura de un chorro turbulento que cae: ~100 diámetros, gotas al 80 %; resumen)
- https://mdpi.com/2073-4441/12/6/1773 y https://repositum.tuwien.at/handle/20.500.12708/7948 (chorros de vertedero: liso, rugoso, oscilante, deshecho; aireación y ensanche; resumen)
- https://www.yosemite.ca.us/library/yosemite_its_wonders_and_its_beauties/yosemite_fall.html (neblina de la cascada alta de Yosemite, 30 → 100 yardas; resumen del buscador)
- https://arxiv.org/pdf/2009.02133 y https://www.cambridge.org/core/journals/journal-of-fluid-mechanics/article/study-of-aircore-vortical-flow-structure-induced-by-a-plughole-vortex/194D9D898988E0BEF3A6049C78D7BB09 (vórtice de desagüe, modelo de Rankine; resumen)
- https://www2.swri.org/www2/fluid-slosh/dodge-sp-106-update.pdf (oleaje en recipientes cilíndricos; la fórmula del vaso es cuenta propia con la relación estándar)
- https://coloradogeologicalsurvey.org/hazards/debris-flows (frente de crecidas con restos; resumen del buscador)

Las cuentas marcadas **(cuenta)** salen de las fórmulas de estas fuentes (gravedad, velocidad de ola,
Merian, estela de Kelvin) y no aparecen tal cual en ellas.
