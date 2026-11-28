# Estudio: el agua en pequeño (lluvia, gotas, salpicaduras, burbujas, chorros)

Para el generador de VFX 2D de Flip Studio (formas planas tipo cel: color de cuerpo, zonas gruesas más oscuras,
zonas finas más claras, espuma blanca y brillitos blancos; dibujado cuadro a cuadro, casi siempre «de a dos»).

Cómo leer este documento:
- **Lo que se VE**: formas y orden en que pasan.
- **Números**: tamaños, velocidades, tiempos. Los que vienen de una fuente concreta se marcan con [F#] (ver «Fuentes»
  al final). Los marcados «aprox.» son órdenes de magnitud de física conocida o cálculos propios a partir de las
  fuentes; sirven para animar, no para un laboratorio.
- **En 2D**: cómo pasarlo a dibujos y a tiempo de pantalla.

Regla de tiempo que vale para todo el documento:
- A 24 fps un cuadro dura 41,7 ms; «de a dos» = 12 dibujos por segundo = un dibujo cada 83 ms.
- A 30 fps un cuadro dura 33 ms; de a dos, un dibujo cada 67 ms.
- **Casi todo lo que pasa en una gota dura menos que un cuadro.** Una salpicadura entera de lluvia cabe en 1–3
  cuadros. Por eso hay dos maneras honestas de animar agua pequeña: (a) **a velocidad real**, con pocos dibujos muy
  bien elegidos (el «chasquido»), o (b) **en cámara lenta estilizada**, alargando el evento 10–50 veces y
  conservando el ORDEN y las PROPORCIONES reales. Lo que se ve falso es mezclar: una corona que dura 1 s pero cuyas
  gotitas caen a velocidad real, o un orden de fases equivocado.

---

## 1. Gotas de lluvia

### Lo que se ve
- **No tienen forma de lágrima.** La gota «con punta» de los dibujos no existe en la lluvia [F1][F3].
- La forma depende del tamaño:
  - **Menos de 1 mm**: esfera casi perfecta.
  - **1–2 mm**: esfera apenas achatada [F1].
  - **2–5 mm**: forma de **pan de hamburguesa**: arriba redonda, abajo plana, y con el tiempo una pequeña
    hendidura (concavidad) en la base, porque el aire empuja desde abajo [F1][F3].
  - **Más de ~5–6 mm**: la base se hunde tanto que la gota se infla hacia arriba como una **bolsa o paracaídas
    invertido**, con un aro grueso abajo. La tela de la bolsa revienta en muchísimas gotitas finas y el aro grueso
    se rompe en unas pocas gotas medianas [F10]. Ese es el límite natural: casi no hay gotas de lluvia mayores de
    ~6 mm [F1]; la más grande medida tuvo 8,8 mm [F1].
- Tamaños típicos de lluvia: 0,5–4 mm; por encima de 2–2,5 mm la cantidad cae muy rápido [F1].

### Números: velocidad final de caída (en aire quieto)
| Diámetro | Velocidad final | Fuente |
|---|---|---|
| < 0,5 mm (llovizna) | ~2 m/s | [F3] |
| 1 mm | ~4 m/s | aprox. (curva clásica de Gunn y Kinzer) |
| 2 mm | ~6,5 m/s | aprox. |
| 3 mm | ~8 m/s | [F1] |
| 5 mm | ~9 m/s | [F3] |
| 6 mm | ~10 m/s (9–13 según el día) | [F3] |

- Una gota de menos de 1 mm llega al 95 % de su velocidad en 2 m de caída; una de 2 mm necesita ~5,6 m [F1].
  O sea: en pantalla la lluvia **ya cae a velocidad constante**, no acelera.

### Tipos de lluvia
| Tipo | Gotas | Intensidad | Qué se ve |
|---|---|---|---|
| Llovizna | 0,2–0,5 mm, muchísimas [F4] | < 1 mm/h | Neblina de rayitas muy cortas y tenues; cae lenta (2 m/s), el viento la desvía mucho |
| Lluvia ligera | 0,5–2 mm | < 2,5 mm/h [F4] | Rayas finas, separadas; en un charco, anillos sueltos |
| Lluvia moderada | 1–3 mm | 2,5–7,6 mm/h [F4] | Rayas claras, salpicaduras visibles en el suelo |
| Lluvia fuerte / aguacero | 2–5 mm | > 7,6 mm/h [F4] | Rayas largas y densas, suelo «hirviendo» de salpicaduras, burbujas en los charcos |
| Tormenta | hasta 5–6 mm, mezcla de tamaños | decenas de mm/h (aprox.) | Cortinas inclinadas por el viento, rachas que cambian la densidad |

- Ojo: gotas grandes no significan lluvia fuerte; la intensidad es cuánta agua cae. Pero en promedio, cuanto más
  fuerte la lluvia, mayores las gotas [F4].
- **Ángulo con viento** (aprox., cálculo propio): la lluvia se inclina un ángulo cuya tangente es
  viento ÷ velocidad de caída. Con 5 m/s de viento: gota de 3 mm (8 m/s) se inclina ~32°; llovizna (2 m/s), ~68°
  (casi horizontal). **Las gotas pequeñas se inclinan más que las grandes**: en una tormenta con viento, mezclar dos
  ángulos (rayas grandes más verticales, finas más tumbadas) se ve natural.

### Rayas de lluvia (lo que ve el ojo o la cámara)
- Lo que se ve no es la gota sino una **raya**: el trayecto que hace la gota mientras la cámara está abierta. Su
  aspecto depende de cuánto tiempo la gota pasa por cada punto de la imagen y del tiempo de exposición [F11]. Dentro
  de la raya hay brillos irregulares porque la gota se bambolea mientras cae y refleja la luz de forma cambiante [F11].
- Cálculo propio: a 24 fps con obturador de 1/48 s, una gota de 3 mm (8 m/s) recorre ~17 cm durante la exposición;
  la llovizna (2 m/s), ~4 cm. La raya es **transparente y tenue**, más visible a contraluz (contra un fondo oscuro o
  una farola).

### En 2D
- Dibujar **rayas rectas finas**, no gotas con punta. Largo de la raya ∝ velocidad. Ancho: 1–2 px las lejanas,
  2–4 px las cercanas.
- **Tres capas de profundidad**: lejos = muchas rayas cortas, finas, claras y lentas en pantalla; medio; cerca =
  pocas rayas largas, gruesas, rápidas (cruzan la pantalla en 2–4 cuadros), a veces desenfocadas.
- La lluvia **no se anima de a dos**: cada cuadro con rayas en posiciones nuevas (o de a uno con un ciclo de 6–12
  cuadros que se repite). De a dos la lluvia «tartamudea».
- Lo que la hace falsa: todas las rayas iguales y paralelas, separación regular, misma velocidad. Lo que la hace
  real: variación de largo ±30 %, posiciones al azar, densidad que respira con el viento, y sobre todo que **lo que
  cae tenga consecuencias** (salpicaduras abajo, anillos en el charco).
- Una gota grande «de cerca» que se vea entera: círculo o pan de hamburguesa (abajo plano), con un brillo blanco
  arriba. Nunca lágrima.

---

## 2. La lluvia al chocar con superficies

### Suelo duro (asfalto, baldosa)
- **Lo que se ve**: la gota se aplasta en un disco, del borde sale una lámina muy fina (o una mini corona) que se
  rompe en **4–12 gotitas** que salen casi rasantes, en abanico, y vuelven a caer a pocos centímetros (aprox.). En
  suelo ya mojado hay una pequeña corona en vez de lámina.
- La lámina que sale del borde aparece en menos de 1 ms después del contacto (0,4–0,7 ms en experimentos con
  líquidos algo viscosos) [F8]. Curiosidad útil: **la salpicadura la provoca el aire**; con aire a baja presión la
  misma gota no salpica [F8].
- Todo el evento dura ~10–30 ms (aprox.): **1 cuadro, a lo sumo 2**, a velocidad real.
- **En 2D (velocidad real)**: 2–3 dibujos: (1) mancha aplanada con 3–6 puntitos alrededor; (2) puntitos más
  lejos, mancha más clara; (3) solo la mancha húmeda o nada. Lo natural es que salgan cientos de estos en una lluvia
  fuerte, cada uno en un lugar al azar, sin que dos se vean iguales.

### Charco o superficie de agua
- **Lo que se ve, en orden**: (1) la gota abre un pequeño cráter; (2) se levanta una coronita (en lluvia fuerte y
  gotas grandes, con dedos y gotitas); (3) el cráter se cierra y sube un **chorro central** (chorro de
  Worthington) que puede soltar una gotita arriba [F2]; (4) quedan **anillos** que se expanden; (5) a veces una
  **burbuja** queda flotando unos instantes (muy típico de aguacero).
- Gotas pequeñas (llovizna) solo hacen anillos, sin corona ni chorro (el número de Weber es bajo; ver punto 4).
- **En 2D**: el anillo es lo más importante (es lo que el ojo nota). Corona y chorro, si se dibujan, duran 1–2
  dibujos. Los anillos viven 0,5–1 s (aprox.), crecen y se apagan (punto 6).

### Vidrio (ventana, parabrisas)
- **Lo que se ve**: las gotas se quedan **pegadas** como cuentas redondeadas; no se deslizan hasta que juntan
  suficiente agua. Cuando una arranca, baja **a tirones y en zigzag**: se frena en puntitos de suciedad, se desvía,
  «se come» las gotas que encuentra (crece, se acelera) y deja una **estela de gotitas** pequeñas o un caminito
  mojado que las gotas siguientes tienden a seguir [F12].
- La fuerza que la sujeta depende del tamaño de la gota y de cuánto «se agarra» su borde al vidrio (histéresis del
  ángulo de contacto, modelo de Furmidge) [F12]. Con viento (auto en marcha), unas suben, otras bajan, otras quedan
  quietas [F12].
- **En 2D**: cuentas de 2–6 tamaños, quietas casi todo el tiempo (hold); cada tanto una se alarga hacia abajo y
  baja 3–6 dibujos a tirones (rápido–lento–rápido), cambia de dirección 10–30°, absorbe a otra (crece de golpe) y
  deja 2–5 puntitos atrás. Brillo blanco en la parte de arriba de cada cuenta y zona oscura abajo (es una lente).

### Hojas
- Las hojas cerosas repelen el agua: la gota queda casi esférica (ángulo de contacto de hasta ~160°; en el loto
  ~150–170° y solo un 0,6 % de la gota toca la hoja) [F13]. Al rodar, la gota arrastra la suciedad [F13].
- **Lo que se ve**: la gota golpea, la hoja se dobla y rebota como un trampolín, la gota se rompe en 2–4 gotas que
  ruedan hacia el centro o la punta, se juntan en la punta y caen de a una.
- **En 2D**: hoja con anticipación–golpe–rebote amortiguado (3–4 oscilaciones que se achican); gota grande en la
  punta que crece despacio y se suelta (punto 3).

---

## 3. Gotas: grifo, vuelo, apoyo, unión, deslizamiento

### Grifo que gotea
- **Lo que se ve, en orden**: la gota cuelga y crece (como una bolsa); se forma un **cuello**; el cuello se
  estira en un **hilo** fino; el hilo se corta primero junto a la gota y después arriba; el hilo suelto se recoge en
  una o varias **gotitas satélite** más pequeñas que caen detrás de la principal [F6][F5]; el agua que queda en el
  grifo **retrocede hacia arriba** de golpe y queda temblando [F6].
- Si el grifo es muy fino, el retroceso es tan rápido que no hay satélite [F6]. Cuanto menor el grifo, más pequeño
  el satélite comparado con la gota principal [F5].
- Números (aprox.): una gota de grifo mide ~4–5 mm (lo fija la tensión superficial, la «longitud capilar» del agua
  es ~2,7 mm). El crecimiento lleva de décimas de segundo a segundos; el corte del cuello, unos pocos ms. El
  satélite mide más o menos ¼ a ⅓ de la principal.
- **En 2D**: crecimiento lento con ease-in (muchos dibujos, de a dos o de a tres), el corte en **1 dibujo**
  (cuello → gota suelta + satélite), retroceso de la gota del grifo en 1–2 dibujos, y temblor de la gota que queda
  (2–3 oscilaciones que se apagan). El corte instantáneo después de una espera larga es lo que lo hace real.

### Gota que oscila en el aire
- Al soltarse, la gota no es esférica: **oscila** entre alargada y achatada hasta calmarse.
- Fórmula de Rayleigh (modo fundamental): una gota de 3 mm de diámetro oscila a ~66 Hz, un ciclo cada **~15 ms**;
  una de 6 mm, ~43 ms por ciclo [F14]. El agua casi no frena la oscilación (poca viscosidad) [F14].
- **En 2D**: a velocidad real eso es menos de un cuadro por ciclo: no se ve. Para que se lea, **exagerar y
  alargar**: 2–3 ciclos de alargada↔achatada, cada uno de 4–6 dibujos, que se van achicando. Volumen constante:
  si se alarga, se adelgaza.

### Gota apoyada (ángulo de contacto)
- Vidrio limpio: la gota se **extiende** (ángulo bajo, < 30° aprox.), queda como lente plana.
- Plástico, superficie encerada o sucia: la gota **se abomba** (~90°).
- Superficie repelente (hoja de loto): casi una **bolita** (150–170°) [F13].
- **En 2D**: el contorno de la gota apoyada dice de qué es el suelo. Sombra oscura en el borde inferior, brillo
  blanco arriba a un lado, y a veces un punto claro en la sombra del suelo (la gota enfoca la luz).

### Gotas que se juntan (coalescencia)
- Dos gotas que se tocan forman un **puente** que se ensancha muy rápido; la gota unida **tiembla** unos ciclos
  y se vuelve redonda.
- Una gota que cae suave sobre agua quieta a veces no se une de una vez: se une en parte y suelta una **gota hija
  de la mitad del diámetro**, que rebota y vuelve a caer; esto se puede repetir varias veces (cascada) hasta
  desaparecer [F15]. En agua pura tiende a unirse entera; con jabón u otras sustancias, en cascada [F15].
- **En 2D**: el puente en 1 dibujo (dos círculos → maní), luego 2–4 dibujos de bamboleo hasta redonda. La cascada
  es un detalle muy bonito para una gota que se «posa»: gota → se hunde → sale otra de la mitad → rebota → … (3–4
  pasos, cada uno más rápido).

### Gotas que se deslizan
- Ver vidrio (punto 2): quieta hasta que pesa lo suficiente, baja a tirones, se come a otras, deja estela.

---

## 4. Física del impacto de una gota (qué cambia con la velocidad y el tamaño)

### La regla: número de Weber
- **We = densidad × velocidad² × diámetro ÷ tensión superficial.** Compara la fuerza del golpe con la «piel» del
  agua. Con agua: una gota de 4 mm a 1 m/s tiene We ≈ 55; a 3 m/s, ≈ 500; a 5 m/s, ≈ 1400 (cálculo propio).
- **Lo que cambia a la vista al subir We**:
  - **Bajo** (decenas): la gota se posa o rebota, solo anillos. Sin salpicadura.
  - **Medio** (~100–400): cráter + corona lisa que no se rompe; chorro central.
  - **Alto** (~500 y más): la corona saca **dedos** en el borde, y de la punta de cada dedo se desprenden
    **gotitas** [F7]. En simulaciones con gotas de 4,2 mm, a We 117 no hay inestabilidad en el borde, y las
    salpicaduras con dedos aparecen desde We ≈ 467–729 [F7].
  - **Muy alto**: la corona se cierra arriba como una **cúpula** (cáscara) [F7], o salen varios chorros.
- Los dedos nacen por dos inestabilidades: la que convierte un cilindro de agua en gotas (Plateau–Rayleigh), que
  fija **cada cuánto** sale un dedo, y la de Rayleigh–Taylor, que los hace crecer más rápido [F7]. Con el tiempo el
  borde engorda y **quedan menos dedos, más gruesos** [F7].
- En la lámina finísima justo bajo el borde de la corona se abren **agujeros** que se ensanchan [F7]: detalle muy
  útil para dibujar una corona que «se rasga» en vez de desaparecer.

### Salpicadura inmediata y salpicadura de corona (sobre sólido)
- **Inmediata** (prompt): las gotitas salen directo del borde que avanza pegado al suelo, rasantes, enseguida.
- **De corona**: el borde se despega del suelo, sube una lámina en forma de corona, y esa lámina se rompe en
  gotitas [F9]. Que salga una u otra depende del líquido y del aire [F9][F8].

### Secuencia completa de una gota en agua profunda
Orden (seguro, [F2][F16]) y tiempos aprox. para una gota de ~4 mm a ~4–5 m/s (órdenes de magnitud):
1. **0–1 ms**: contacto; sale una laminita rápida («ejecta»).
2. **1–10 ms**: se abre el **cráter** (hemisferio de 2–3 veces el diámetro de la gota) y sube la **corona**
   alrededor; si We es alto, dedos y gotitas.
3. **10–25 ms**: la corona alcanza su altura y empieza a caer hacia adentro/afuera; el cráter llega a su máximo.
4. **25–50 ms**: el cráter se cierra desde abajo y sube el **chorro de Worthington** [F2][F16]. Si se atrapa una
   burbuja al cerrarse, sale un chorro fino y rápido; si no, uno grueso y lento [F16].
5. **40–80 ms**: la punta del chorro se estrangula y suelta **1 o más gotas** hacia arriba [F2], que vuelven a caer
   (y repiten en pequeño).
6. **Después**: anillos que se expanden y se apagan en ~1 s.
- Total visible hasta el chorro: ~1 décima de segundo = **2–3 cuadros a velocidad real**.

### En 2D
- **Velocidad real** (lluvia, ambiente): 2–3 dibujos: coronita → chorrito con gota → anillo.
- **Cámara lenta estilizada** (efecto protagonista, que «cuenta una historia»: causa → efecto → se apaga):
  1. gota cayendo (2 dibujos, con brillo);
  2. contacto: gota medio hundida + laminita (1 dibujo);
  3. corona creciendo (2–3 dibujos), con dedos de largo **desigual** (8–20 dedos, no simétricos);
  4. gotitas saliendo de las puntas, en parábolas (3–4 dibujos);
  5. corona bajando y rasgándose con agujeros (2 dibujos);
  6. chorro central subiendo (2–3 dibujos), con ease-out arriba;
  7. gota que se suelta de la punta y el chorro que baja (2–3 dibujos);
  8. anillos (6–12 dibujos, apagándose).
- Colores cel: corona y chorro con zona clara en los bordes finos (lámina delgada) y oscura en la base gruesa;
  espuma blanca en la línea donde la corona sale del agua; brillos blancos en cada gotita.
- Lo falso: corona perfectamente simétrica, gotitas que salen todas a la misma distancia, chorro que aparece sin
  que el cráter se haya cerrado, gotitas que no vuelven a caer.

---

## 5. Agua lanzada

### Agua tirada de un vaso o un balde
- **La cascada universal**: **lámina → borde grueso → ligamentos (hilos) → gotas.**
  1. El agua sale como una **lámina** que se estira y adelgaza.
  2. El borde de la lámina engorda y se ondula; las ondas crecen en **ligamentos** [F17].
  3. En la lámina fina se abren **agujeros** que se ensanchan y se unen, dejando una red de hilos [F17].
  4. Cada ligamento se corta por la punta en **gotas** (estrangulamiento de la punta) [F17]. Las gotas que salen
     tienen tamaños muy variados (unas pocas grandes y muchas chicas) [F17].
- Números (aprox.): las gotas finales miden más o menos lo que el grosor del hilo que las formó (~1,5–2 veces); de
  un vaso salen gotas de 1–5 mm y muchas más pequeñas. Toda la cascada, para un vaso, dura unas décimas de segundo.
- **En 2D**: 1) masa de agua con forma (2 dibujos); 2) lámina abierta en abanico, clara en el centro (fina) y oscura
  en el borde (grueso) (2 dibujos); 3) agujeros y dedos en el borde (2 dibujos); 4) hilos que se rompen en gotas
  alineadas como cuentas de collar (2 dibujos); 5) gotas en parábola que caen (3–6 dibujos). **Las gotas siguen la
  dirección del lanzamiento y caen por gravedad**; ninguna gota sale de la nada: cada una viene de un hilo.

### Agua sacudida de los dedos
- Pocos hilos cortos (uno por dedo y por punta) que se rompen en 2–6 gotas de 1–3 mm cada uno, en abanico radial,
  más una nube de gotitas finas. Dura 1–2 cuadros a velocidad real.

### Chorro de manguera
- Cerca de la boquilla el chorro es **liso y transparente**, como vidrio; más lejos se **ondula** (abultamientos
  periódicos) y se rompe en gotas.
- Plateau–Rayleigh: la onda que más crece mide ~**9 radios** del chorro (≈ 4,5 diámetros) [F5]; cada tramo así
  forma una gota de ~1,9 diámetros del chorro (aprox., se deduce del volumen). Plateau midió que un chorro vertical
  se rompe en gotas cuando un tramo pasa de ~3,13–3,18 veces su diámetro [F5].
- A alta presión el aire además lo despedaza: punta en **espray** (gotitas) en vez de cuentas ordenadas.
- **En 2D**: tramo liso (dibujo casi fijo, con un brillo blanco largo que tiembla), tramo ondulado (ondas que viajan
  hacia afuera, 2–3 dibujos de ciclo), tramo de gotas (cuentas separadas que siguen una parábola). El chorro
  entero **se curva** por gravedad.

### Espray y niebla
- Gotitas de menos de 0,1 mm (aprox.) casi no caen: flotan, siguen el aire y se apagan. Se dibujan como una nube
  de puntitos y manchas claras que se expanden y desvanecen (fade), no como gotas que caen.

---

## 6. Charcos, agua que se extiende y ondas

### Agua derramada en el piso
- **Lo que se ve**: una mancha que avanza rápido y **frena** cada vez más; el borde es un **reborde** un poco más
  grueso y brillante; donde el piso es irregular, el borde se traba y el frente se vuelve **ondulado o con lóbulos**
  (no un círculo perfecto); al final se detiene con un borde redondeado.
- Números (aprox.): un charco de agua en reposo queda de pocos milímetros de espesor (hasta ~5 mm en superficies que
  repelen; menos en piso limpio que moja). El frente pasa de decenas de cm/s al principio a casi nada en 1–2 s.
- **En 2D**: avance con ease-out fuerte (mucho movimiento en los primeros 3–4 dibujos, luego pasitos cada vez
  menores); lóbulos de tamaño variado; reborde oscuro fino y brillo blanco largo siguiendo el borde; el centro más
  claro (plano, refleja). Volumen constante: si se extiende, se aplana.

### Ondas pequeñas (capilares)
- Las ondas de agua tienen una **velocidad mínima de ~23 cm/s**, a un largo de onda de ~1,7 cm [F18]. Las más
  cortas que eso (ondas capilares, las manda la tensión superficial) **van más rápido cuanto más cortas son**; las
  más largas (de gravedad), más rápido cuanto más largas [F18].
- Consecuencia visible: en los anillos de una gota, las **ondulaciones finas van por delante** (afuera) y las más
  anchas detrás (aprox., por lo anterior).
- **Cómo se apagan** (aprox.): la energía se reparte en un círculo cada vez mayor (la altura baja como 1 ÷ raíz del
  radio) y además las ondas cortas se frenan rápido por viscosidad: los anillos finos desaparecen primero.

### Una gota cae en agua quieta
- Ver punto 4 para la parte de arriba. En la superficie: **un grupo de 3–6 anillos** concéntricos, no uno solo;
  el grupo se expande a ~20–30 cm/s (aprox., por la velocidad mínima de [F18]); los anillos se separan un poco al
  crecer y se borran en ~0,5–1,5 s.
- **En 2D**: anillos como elipses (perspectiva) con línea clara arriba y oscura abajo, grosor que se afina y
  opacidad que baja al crecer, de a dos; el anillo exterior más fino. Varias gotas: los anillos se cruzan
  **sin chocar** (se superponen), eso se ve muy real.

---

## 7. Burbujas

### Burbujas que suben
- Forma por tamaño:
  - **Menos de ~1,5 mm**: esfera, sube **recta** [F19].
  - **~1,5 mm a ~1 cm**: elipsoide achatado que **se bambolea**; sube en **zigzag** o **espiral** [F19][F20]. A igual
    tamaño, la elipsoidal sube más rápido que la esférica [F19].
  - **Más de ~1–2 cm**: **casquete esférico** (como una medusa o un hongo: arriba redonda, abajo plana o con
    «falda»), sube recta y bamboleando la base [F20].
- Velocidades (aprox.): burbujas de 1–5 mm suben a ~20–35 cm/s; las grandes de casquete algo más rápido.
- **En 2D**: las chicas como círculos con brillo blanco y un punto; las medianas como óvalos que cambian de
  inclinación en cada dibujo siguiendo un zigzag; las grandes como casquetes. Las burbujas **crecen un poco al
  subir** (menos presión). Lo falso: todas subiendo rectas a la misma velocidad.

### Burbujas que revientan en la superficie
- **Lo que se ve, en orden**: la burbuja llega, flota como una **cúpula** (tapa de película fina); la película se
  adelgaza y revienta; el agujero se abre en un instante y la película se deshace en **cientos de gotitas
  finísimas** (gotas de película) [F21]; el hueco que queda se cierra y dispara un **chorrito** hacia arriba que
  suelta **menos de 10 gotas** de tamaño parecido (gotas de chorro) [F21].
- Números: una burbuja de 1,5 mm de radio suelta su primera gota de chorro de 0,28 mm de radio a los **4 ms** de
  reventar [F21]. Burbujas demasiado chicas o en líquido viscoso no sueltan gotas de chorro [F21].
- **En 2D**: cúpula (hold de varios dibujos, con brillo de película tornasolado o simplemente blanco), 1 dibujo de
  «pop» (anillo de puntitos), 1–2 dibujos del chorrito con 1–3 gotas, y un anillo pequeño en el agua.

### Espuma
- Muchas burbujas juntas se aplastan entre sí: las de arriba se vuelven **polígonos** (en 2D, casi hexágonos) cuyas
  paredes se encuentran de a tres (aprox., leyes de Plateau). Con el tiempo el agua baja por las paredes, las
  burbujas chicas desaparecen y las grandes crecen, y revientan **de a una**, no todas juntas.
- **En 2D**: masa blanca con contorno grumoso, pocas líneas internas claras/grises sugiriendo celdas, borde que se
  achica a mordiscos (cada pop = un mordisco y 2–3 puntitos).

---

## 8. Verter agua

### Chorro desde una jarra
- **Lo que se ve**: el chorro sale ancho y lento del pico y **se adelgaza** al caer porque se acelera (el mismo
  caudal a más velocidad ocupa menos ancho; aprox., el ancho baja con la raíz cuarta de la altura caída). Si es
  fino o cae lejos, se **ondula** y se rompe en gotas (Plateau–Rayleigh, onda de ~9 radios) [F5].
- Si se vierte despacio, el chorro **se pega al pico** y corre por debajo de la jarra (el «efecto tetera») (aprox.).
- Un chorro que sale de un pico ancho y plano no es redondo: se **retuerce**, con la sección alternando entre
  ancho y fino (como una cadena) (aprox.).
- **Enrollarse** (hacer espirales como la miel) es cosa de líquidos **viscosos**: el agua no se enrolla; cuando
  pega abajo, salpica o se hunde.
- **En 2D**: el contorno del chorro es un dibujo casi fijo (el agua se mueve pero la forma no); se anima con
  **brillos y ondas que bajan** por el chorro (2–4 dibujos en ciclo, de a dos), adelgazamiento hacia abajo, y una
  oscilación leve de la forma. Al cortar el chorro: la cola se adelgaza, se rompe en cuentas y caen.

### Llenar un vaso
- **Lo que se ve**: donde el chorro pega se forma un hueco y se **arrastra aire**: nube blanca de burbujas bajo la
  superficie; la superficie sube con ondas que rebotan en las paredes; las burbujas suben y revientan arriba
  (espuma fina en el borde); al parar, la nube blanca se aclara en 1–2 s.
- **En 2D**: zona blanca (espuma) donde pega el chorro, que crece y se achica con el caudal; nivel que sube con
  pequeños escalones; burbujitas que suben; al final, la superficie se calma en 3–4 oscilaciones.

---

## Resumen para el generador (lo que hace que se lea natural)

1. **Orden correcto de las fases** (gota: cráter → corona → chorro → anillos; agua lanzada: lámina → borde →
   hilos → gotas; burbuja: cúpula → pop → chorrito). El ojo perdona formas simples, no un orden equivocado.
2. **Nada aparece de la nada**: cada gotita sale de un hilo, de un dedo o de un borde; cada anillo, de un impacto.
3. **Volumen constante**: lo que se estira, se adelgaza; lo que se extiende, se aplana.
4. **Gravedad en todo lo suelto**: gotitas en parábola, chorros curvados, gotas que vuelven a caer.
5. **Variedad sin simetría**: dedos de largo desigual, gotitas de 3–4 tamaños, rayas de lluvia con ±30 % de largo.
6. **Tiempo**: esperas largas (hold) + cambios instantáneos (1 dibujo) = agua. Movimiento parejo = gelatina.
   Ease-out en todo lo que se expande (charcos, anillos, coronas).
7. **Escala**: a velocidad real una gota dura 2–3 cuadros; en cámara lenta mantener proporciones (la corona mide
   2–3 diámetros de la gota, el chorro de Worthington es más fino que la gota, la gota hija mide la mitad).
8. **Colores cel**: oscuro donde el agua es gruesa (base de la corona, centro de la gota que cae, núcleo del
   chorro), claro donde es fina (lámina, bordes de la corona, película de burbuja), blanco para espuma (donde se
   mezcla aire: base de las salpicaduras, donde pega un chorro) y brillitos blancos arriba de cada forma redonda.
9. **Con consecuencias** (regla de Jorge para los VFX): causa → acción → consecuencia → se apaga. Una gota que cae
   deja salpicadura y anillos que se borran; un chorro que pega deja espuma que se aclara.

---

## Fuentes

- [F1] Wikipedia, «Raindrop»: https://en.wikipedia.org/wiki/Raindrop
- [F2] Wikipedia, «Worthington jet»: https://en.wikipedia.org/wiki/Worthington_jet
- [F3] The Physics Factbook, «Speed of a Falling Raindrop»: https://hypertextbook.com/facts/2007/EvanKaplan.shtml
- [F4] Clasificación de llovizna y lluvia (AMS Glossary, Britannica, NPTEL), según resultados de búsqueda:
  https://glossary.ametsoc.org/w/index.php?curid=4721 · https://www.britannica.com/science/rain ·
  https://archive.nptel.ac.in/content/storage2/courses/105101002/modules/module1/lec2/1.5.html
- [F5] Wikipedia, «Plateau–Rayleigh instability»: https://en.wikipedia.org/wiki/Plateau%E2%80%93Rayleigh_instability
- [F6] Estudios de corte de gotas y satélites (resultados de búsqueda): https://arxiv.org/pdf/chao-dyn/9904012 ·
  https://pmc.ncbi.nlm.nih.gov/articles/PMC4403208
- [F7] «Unveiling crown-finger instability of a non-spherical drop impacting a liquid surface» (arXiv 2601.19621):
  https://arxiv.org/html/2601.19621v1
- [F8] Xu, Zhang y Nagel, salpicadura y presión del aire (resultados de búsqueda): https://arxiv.org/abs/physics/0501149 ·
  https://pdf.arxiv.org/pdf/1402.6718 · https://chronicle.uchicago.edu/050331/splash.shtml
- [F9] Josserand y Thoroddsen, «Drop Impact on a Solid Surface» (Annual Review of Fluid Mechanics), y salpicadura de
  gotas rápidas (J. Fluid Mech.), según resultados de búsqueda:
  https://yakari.polytechnique.fr/people/josserand/papier/annrev.pdf ·
  https://core-prod.cambridgecore.org/core/services/aop-cambridge-core/content/view/2A010B1C0B226D38261327B848A4E2C4/S0022112020001688a.pdf/on_the_splashing_of_highspeed_drops_impacting_a_dry_surface.pdf
- [F10] Villermaux y Bossa 2009, rotura en bolsa de gotas de lluvia ≥ 6 mm (resultados de búsqueda):
  https://www.nature.com/nphys/journal/v6/n4/full/nphys1646.html · https://archive.aps.org/dfd/2009/gh/5
- [F11] Garg y Nayar, apariencia de las rayas de lluvia (resultados de búsqueda): https://arxiv.org/pdf/2009.03683 ·
  https://history.siggraph.org/?p=113590 · https://www.cs.columbia.edu/CAVE/publications/pdfs/Garg_TR04.pdf
- [F12] Gotas en vidrio (resultados de búsqueda): https://www.sciencenews.org/article/physics-raindrops-car-windows-gravity-wind ·
  https://zenodo.org/records/4446134/files/IPT2018%20Problem14_ErraticRaindrops%20EcolePolytechnique.pdf
- [F13] Wikipedia, «Lotus effect»: https://en.wikipedia.org/wiki/Lotus_effect
- [F14] Oscilación de gotas (fórmula de Rayleigh), según resultados de búsqueda: https://arxiv.org/pdf/1812.10630 ·
  https://elib.dlr.de/217879/1/Viscosity%20Measurement%20by%20ODM%20-%20Limits%20of%20the%20Linear%20Model.pdf
- [F15] Coalescencia parcial y cascada (resultados de búsqueda): https://arxiv.org/abs/1508.03470v1 ·
  https://arxiv.org/pdf/2308.02783
- [F16] Impacto en piscina profunda y burbuja atrapada (resultados de búsqueda):
  https://people.eng.unimelb.edu.au/imarusic/proceedings/15/AFMC00072.pdf · https://export.arxiv.org/pdf/2211.06791
- [F17] Rotura de láminas: borde, ligamentos y agujeros (resultados de búsqueda):
  https://www.cambridge.org/core/journals/journal-of-fluid-mechanics/article/abs/drop-fragmentation-on-impact/126330D40E2B860F87E236EABF9CD941 ·
  https://resolve.cambridge.org/core/product/6A949C1372BBD20809731AEE377C42F6/core-reader
- [F18] Wikipedia, «Capillary wave»: https://en.wikipedia.org/wiki/Capillary_wave
- [F19] Wu y Gharib, burbujas en agua limpia (resultados de búsqueda): https://arxiv.org/abs/patt-sol/9804002
- [F20] Regímenes de forma de burbujas (resultados de búsqueda): https://core.ac.uk/download/45615386.pdf ·
  https://mdpi.com/2076-3417/13/11/6500
- [F21] Gotas de película y de chorro al reventar burbujas (resultados de búsqueda):
  https://www.bu.edu/fluidlab/files/2018/07/Brasz_et_al-2018-Phys_Rev_F-Minimum_size_top_jet_drop.pdf ·
  https://link.aps.org/accepted/10.1103/PhysRevE.92.021002 · https://arxiv.org/pdf/2606.28609

Nota: varias fuentes se consultaron a través de los resúmenes de búsqueda y no del texto completo; los números
marcados «aprox.» son física conocida o cálculos propios y conviene tomarlos como guía, no como medición.
