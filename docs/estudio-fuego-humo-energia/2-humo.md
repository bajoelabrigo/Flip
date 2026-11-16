# Estudio: HUMO (y vapor, niebla, polvo y humo de explosiones)

Para el generador de VFX propios de Flip Studio: efectos planos estilo cel (pocas bandas de color, un lado en sombra y
otro con luz, bordes suaves dibujados como formas), animados cuadro a cuadro, casi siempre «en dos» (un dibujo cada 2
cuadros). Regla de Jorge: **cada efecto cuenta una historia: causa visible → acción → consecuencia → se apaga.**

Cómo leer los números: los que vienen de una fuente están marcados con la fuente al final. Los que dicen **«(aprox.)»**
son reglas prácticas de escala humana, calculadas o de observación común; sirven para animar, no para un laboratorio.
Todo se traduce a 24 fps (a 30 fps multiplicar los cuadros por 1,25). «En dos» a 24 fps = 12 dibujos por segundo.

---

## 1. La física: qué pasa de verdad

### 1.1 La columna que sube (pluma)

**Qué se ve.** Humo caliente sube porque pesa menos que el aire de alrededor (como un globo de aire caliente). Junto a
la fuente es un **hilo liso** (flujo laminar: capas ordenadas). Más arriba **se ondula**, la onda crece, se enrolla y
la columna **se rompe en remolinos** (flujo turbulento). La cigarrillo o el incienso lo muestran perfecto: hilo recto,
luego una «S», luego un enredo que se ensancha.

**Por qué se ensancha.** Por los bordes la columna **traga aire limpio** (a esto se le llama *arrastre*). Ese aire se
mezcla, así que la columna crece en ancho, se diluye (más clara, más transparente) y se frena.

**Números.**
- Ángulo de apertura de una columna turbulenta: **semiángulo de 6° a 15°** a cada lado del eje (Wikipedia, Plume). Un
  valor típico para animar: **~8–10°**, o sea el ancho total crece unos **0,3 × la altura** subida (aprox.).
- Coeficiente de arrastre: **~0,12** en una columna que sube por calor, **~0,08** en un chorro empujado (vapor de
  tetera), **~0,6** en una columna doblada por el viento (Wikipedia, Plume). Traducción: **el viento la deshace mucho
  más rápido**; un chorro se abre un poco menos que una columna caliente.
- La velocidad de una columna desde un punto (fogata, chimenea) **baja despacio con la altura** (según la escala
  clásica de Morton–Taylor–Turner, como la altura elevada a −1/3: a 8 veces la altura va a la mitad de velocidad). El
  ancho crece en línea recta. Para animar: **arranca rápido abajo y se vuelve perezosa arriba**.
- Transición de liso a turbulento: en un incienso, un modelo de COMSOL da turbulencia a **40–50 cm** encima de la varilla
  (búsqueda, COMSOL). En un cigarrillo en un cuarto quieto: hilo liso **10–30 cm**, ondas después (aprox.).

**Velocidades a escala humana (aprox.).**

| Fuente | Velocidad de subida | Ancho al salir | Cuánto se ve |
|---|---|---|---|
| Cigarrillo / incienso | 0,1–0,3 m/s | 2–5 mm | 0,5–1,5 m, se disuelve en 3–8 s |
| Vela apagada (cinta) | 0,2–0,4 m/s al principio | 3–6 mm | 2–4 s y se va |
| Fogata | 1–3 m/s cerca del fuego | 0,3–1 m | varios metros, siempre renovándose |
| Chimenea de casa | 1–5 m/s a la salida | 0,2–0,5 m | se dobla con el viento enseguida |
| Explosión pequeña (petardo, cañón) | puff de 5–20 m/s que se frena en < 0,5 s | — | 2–6 s flotando |
| Humo de explosión grande | sube a 5–20 m/s, se frena en segundos | decenas de m | minutos |

**Cómo pasarlo a 2D.**
- Dividir la columna en **tres zonas**: base (cinta lisa, se dibuja como forma alargada que ondula poco), zona media
  (la cinta forma «S» y se enrolla), copa (bolas que crecen, se separan y se apagan).
- Las bolas nacen abajo **chicas y rápidas** y suben **cada vez más grandes y más lentas**: si una bola sube 30 px por
  dibujo abajo, arriba sube 10–15 px. El tamaño crece al ritmo del ángulo: con 9° de semiángulo, una bola que sube
  200 px gana unos 60 px de ancho.
- Una columna «que vive» (fogata, chimenea) es un **ciclo**: se suelta una bola nueva cada 6–12 cuadros.

### 1.2 Los rollos del borde (Kelvin–Helmholtz)

**Qué se ve.** Donde una capa de aire va más rápido que la vecina, el borde forma **olas que se enroscan** como olas del
mar rompiendo (los «billows»; se ven en nubes alargadas llamadas *fluctus*) (Wikipedia, Kelvin–Helmholtz). En el humo:
el borde de una columna o de un hongo de explosión se enrolla **hacia afuera y hacia abajo** mientras el centro sube.

**Números.** Se forma cuando la diferencia de velocidades gana a la estratificación (número de Richardson < 0,25,
Wikipedia). La ola que más crece mide unas **7 veces el grosor de la capa de corte** (aprox., teoría clásica). Para
animar: en un borde, **olas regulares, separadas por un ancho parecido**, que se enroscan todas hacia el mismo lado.

**2D.** Los «rizos» del borde son ganchos que giran sobre sí mismos: cada rizo da **media vuelta en 8–12 cuadros** y
viaja con la corriente. Es lo que hace que una nube «parezca viva» aunque su silueta general cambie poco.

### 1.3 Bocanadas y anillos de humo (anillos de vórtice)

**Cómo se forman.** Un empujón corto de aire por un agujero (boca, cañón de aire, tubo de escape, boca de un cañón): el
aire que sale roza el borde, la capa externa se frena y **se enrolla en una dona** que sigue viaje sola (Wikipedia,
Vortex ring).

**El número 4.** Si lo que sale es corto (largo del empujón / diámetro del agujero **menor que ~4**), sale **un anillo
limpio**. Si el empujón es más largo, sale el anillo **con una cola** de chorro detrás (Wikipedia, Vortex ring;
Gharib 1998). Para 2D: **puff corto = dona limpia; puff largo = dona con estela.**

**Cómo viaja.** Avanza perpendicular a su plano; el borde interno va más rápido que el externo (por eso «gira»
hacia adelante por dentro). Como es ordenado, **lleva su humo lejos** sin perder mucho. Los anillos grandes son más
lentos que los chicos (velocidad ≈ inversa del radio, búsqueda). En el aire **se frenan y crecen**: al ir más lento el
anillo engorda; si se deforma, se rompe (búsqueda, informe BRL 1965; aficionados).

**Números (aprox.).** Anillo de fumador: sale a **0,5–2 m/s**, recorre **0,5–2 m**, vive **2–5 s**, su diámetro crece
de ~3 cm a 10–20 cm. Cañón de aire de juguete: **3–8 m/s**, varios metros.

**2D.** Dona en perspectiva (elipse) con **la cara de arriba en luz y la de abajo en sombra**; el humo del tubo interno
gira hacia adelante (los dibujos internos rotan). Se frena con una curva de salida suave (ease-out larga), crece un
**10–30 % por segundo** y al final la dona **se abre en una «C» y se deshilacha**.

### 1.4 El viento dobla la columna

**Qué se ve.** Con viento, la columna sale un poco recta (por su propio empuje) y **se acuesta** en la dirección del
viento, como pelo peinado. Arrastra 5 veces más aire que sin viento (coeficiente 0,6 contra 0,12), así que **se abre y
se diluye mucho antes**.

**2D.** La base hace un arco; las bolas viajan **en diagonal**; arriba la columna es una franja casi horizontal que se
deshace en jirones. Regla: cuanto más viento, más corta la parte vertical (con brisa, 1–2 anchos de la fuente; con
viento fuerte, casi nada).

### 1.5 Cómo se va el humo

**Qué se ve.** El humo **no desaparece de golpe ni baja de opacidad parejo**: se abre, se aclara, los bordes se rompen
en pedazos más chicos, aparecen **agujeros** y los pedacitos se achican hasta nada. Un resumen del libro de Gilland
dice justo eso: al disiparse, el humo **se rompe en formas más chicas** en vez de solo desvanecerse (búsqueda, blog
sobre Elemental Magic).

**Duración (aprox.).** La «vida» de una bocanada se reparte así: **10–15 % aparecer, 25–35 % crecer y moverse,
50–65 % disolverse.** La desaparición es la parte más larga.

### 1.6 Color según la fuente

- **Vapor (agua): blanco limpio y se va rápido.** Sale invisible del pico (gas caliente), a ~1 cm se vuelve blanco al
  condensarse en gotitas, y a más distancia **las gotitas se evaporan otra vez** y desaparece (búsqueda: Indiana Public
  Media, ricuti). En el humo de incendio, el blanco limpio que se va rápido es vapor; el **blanco sucio que se queda**
  es ceniza (Fire Engineering).
- **Gris:** mezcla. Fuego tranquilo con mucho oxígeno → gris claro; más intenso con menos oxígeno → gris oscuro
  (búsqueda).
- **Negro:** combustión incompleta: carbono y aceite (llantas, petróleo, plástico). Es pesado y pegajoso, **cae y se
  aclara con la distancia**: negro abajo, gris arriba (Fire Engineering).
- **Marrón / amarillento:** madera sin tratar al calentarse; amarillo en fuego muy caliente y sin oxígeno
  (Fire Engineering). Para gráficos: el marrón sirve para humo de madera y polvo de tierra.
- **Humo de leña al aire libre:** gris azulado contra el cielo y amarillento a contraluz (las partículas finas dispersan
  más el azul; aprox., observación común).
- Ojo: el color depende **más de la etapa del fuego que de qué se quema**; la regla vieja «blanco = plástico,
  negro = hidrocarburo» no se sostiene (Fire Engineering). Para nosotros: usar el color para **contar la historia**
  (vapor = algo caliente y limpio; negro = algo se quemó mal o explotó).

### 1.7 Polvo de un impacto

**Qué se ve.** Algo cae o golpea el suelo: el aire empujado sale **hacia los costados, pegado al piso**, levantando
polvo en un **anillo bajo y ancho** (una «corriente de gravedad»: el polvo pesa y corre por abajo). Se frena, el polvo
grueso cae, el fino se mezcla con aire y **recién entonces sube y se dispersa** (análogo volcánico: flujo que corre por
el suelo, se vuelve liviano y se despega, búsqueda AVO 1990).

**Números (aprox.).** Alto del anillo: **1/4 a 1/6 de su ancho** al principio. El radio crece rápido y se frena (en los
modelos, el radio crece como t^0,75–0,8: casi lineal al principio, luego cada vez más lento; búsqueda, Bristol). Un
aterrizaje de persona: polvo hasta **0,3–1 m** de radio en **0,2–0,4 s**, se queda flotando **1–2 s**.

**2D.** Cuadro de impacto (1–2 cuadros con la forma más grande y más aplastada), luego dos «olas» de bolas que corren a
los lados, crecen, se levantan un poco y se deshacen. Nada de polvo por encima del objeto al inicio.

### 1.8 Bocanada de un disparo o cañón

Sale **un chorro** hacia adelante (a veces con un anillo delante), muy rápido y frenado en un instante; después la nube
**se queda casi quieta**, sube despacio y se va con el viento. Cañón de pólvora negra: nube gris blanca enorme que
tapa al cañón 2–5 s. **En 2D:** 2–4 cuadros de expansión explosiva hacia adelante y 2–4 s de deriva lenta.

### 1.9 Escape, niebla, aliento

- **Escape de auto en frío:** chorro horizontal corto que se vuelve nube que sube despacio; mucho vapor (blanco que se
  va rápido). Diésel acelerando: bocanada negra (búsqueda, escapes).
- **Niebla que rueda por el suelo:** aire frío y denso (o hielo seco) que **corre por el piso como agua lenta**,
  0,1–0,5 m/s, rodea obstáculos, la parte de arriba se riza suave (aprox.). Se mueve muy lento: un ciclo de 4–8 s.
- **Aliento en el frío:** se ve con aire por debajo de ~7–10 °C (aprox.); bocanada de 0,5–1 s que sale a la altura de
  la boca, avanza 20–40 cm, sube un poco y se va en ~1–2 s.

### 1.10 Hongo de explosión

Bola caliente que sube; el aire frío de abajo empuja su base hacia arriba (inestabilidad de Rayleigh–Taylor) y la bola
**se enrolla en una dona** con los bordes curvándose hacia abajo; corrientes desde el suelo forman **el tallo**; al
enfriarse deja de subir y **se aplana en sombrero** (Wikipedia, Mushroom cloud). En una explosión chica no hay hongo
completo: hay bola que sube con un **anillo enroscado en la parte de arriba** y bolas de polvo abajo.

---

## 2. Variedades (qué se ve y cómo se arma)

| Variedad | Qué la distingue | Color | Tiempo de vida (aprox.) |
|---|---|---|---|
| Cigarrillo / incienso | Hilo fino recto → S → enredo; muy lento | gris azulado claro | ciclo de 3–6 s |
| Vela apagada | Llama se apaga (causa) → cinta que sube, una sola, se enrosca y se va | gris claro | 2–4 s, una vez |
| Fogata | Columna ancha de bolas que nacen sin parar; abajo más oscura | gris, marrón, chispas | ciclo 2–4 s |
| Chimenea | Columna que sale de un tubo y se acuesta con el viento | gris o blanco | ciclo 3–6 s |
| Vapor de taza | 2–4 cintas suaves que se cruzan y desaparecen a poca altura | blanco | ciclo 2–4 s |
| Tetera | Chorro rápido desde el pico, hueco invisible al salir, nube que sube | blanco | mientras hierve |
| Bomba de humo de color | Chorro denso continuo desde un punto bajo, nube grande y pesada que rueda | naranja, rosa, azul, verde | 20–60 s en la vida real; 3–6 s en gráfico |
| Humo de explosión | Bola rápida → enrollado arriba → se frena → flota | negro → gris | 1–4 s |
| Polvo de impacto | Anillo bajo que corre a los lados | beige, marrón, gris | 0,5–1,5 s |
| Pasos / aterrizaje | Dos bocanadas chicas a los lados del pie | color del suelo | 0,4–0,8 s |
| Derrape / llantas | Nube blanca densa detrás de la rueda que crece y se queda en el aire | blanco grisáceo | 2–5 s |
| Estela de cohete | Chorro brillante + columna que se queda atrás y se ensancha | blanco, gris | la estela dura mucho más que el cohete |
| «Puf» de dibujito | Nube redonda de 5–7 bolas que tapa algo; cuando se va, ya no está (o apareció otro) | blanco o del color del objeto | 0,5–1 s |
| Niebla al ras | Manto bajo que rueda lento | blanco azulado | ciclo 4–8 s |
| Aliento en frío | Bocanada corta delante de la boca | blanco | 1–2 s |
| Humo mágico | Cinta que serpentea con propósito (no sube por calor: va a donde «quiere») y se riza | violeta, verde, dorado con brillo | 1–3 s |

---

## 3. Cómo se anima el humo en FX 2D

### 3.1 El lenguaje de formas
- **Bolas redondeadas agrupadas** (como uvas o coliflor) que **crecen y se montan una sobre otra**. Nunca círculos
  perfectos iguales: variar tamaños (proporción 1 : 0,6 : 0,35 entre la grande, la mediana y las chicas).
- **Bordes que se enroscan** (rizos de Kelvin–Helmholtz) en el lado donde roza el aire.
- La columna es una **cinta** abajo y **bolas** arriba.
- Gilland insiste en pensar primero en **la energía que mueve al humo** (calor, empujón, viento) y después en las formas
  (búsqueda, blog sobre Elemental Magic). El rodar continuo de las nubes grandes viene de que el aire caliente se
  vuelve a meter en la nube (misma fuente).

### 3.2 Rollos secundarios
Dentro de cada bola grande hay **rollos chicos** que giran: se dibujan como una línea de separación de bandas (la
frontera entre luz y sombra) que se desliza y se enrosca. Es barato y da vida.

### 3.3 Tiempo
- **Arranque rápido, deriva lenta, desaparición larga.** Una bocanada de impacto a 24 fps: 2–4 cuadros de estallido,
  6–12 de crecer y frenar, 12–24 de disolverse.
- En dos (12 dibujos/s) para el cuerpo del humo; **en uno** (24/s) solo en los cuadros del estallido si hace falta
  nitidez. Para humo muy lento (niebla, cigarrillo) se puede ir **en tres** (8 dibujos/s). El anime suele ir en dos
  mientras la cámara se mueve a 24 (búsqueda, VFX Voice).
- Las piezas secundarias **no siguen el mismo tiempo** que la principal (consejo de r/animation, búsqueda): que unas se
  apaguen antes y otras después.

### 3.4 Romperse y apagarse (sin «pop»)
Orden que funciona (coincide con el tutorial de explosiones de Tuts+):
1. Con la nube a tamaño completo, aparecen **2–3 agujeros chicos** (puntos débiles).
2. Los agujeros **crecen**; la nube se separa en pedazos.
3. Cada pedazo **se achica, se adelgaza y sigue moviéndose** (no se queda quieto al morir).
4. Los últimos pedacitos son motas que se achican hasta 0. **Nunca** desaparece una forma grande de un cuadro al
   siguiente. Si se usa opacidad, que sea solo en el último 20–30 % y junto con el achicarse.

### 3.5 Bandas de color y luz
- **2–3 bandas:** base, sombra (del lado contrario a la luz y abajo) y luz (arriba, del lado de la luz). Opcional una
  cuarta muy chica de brillo o de oscuro en la parte más densa.
- En cel shading los colores van en **bloques sin degradado** (búsqueda, Adobe). Producciones mezclan partículas
  renderizadas «en dos tonos» con dibujos a mano para que peguen (búsqueda, VFX Voice).
- **La luz viene de un lado fijo** para todo el efecto; la sombra de cada bola se calcula contra ese lado, y como las
  bolas se montan, **la bola de adelante proyecta sombra sobre la de atrás** (franja de sombra en el borde de contacto).
- Humo de fuego: luz **desde abajo** (naranja en la panza de las bolas), sombra arriba. Humo al sol: luz de arriba.
- Al disolverse, la banda de sombra **se angosta primero** (el humo se vuelve fino = más claro), luego la de base.

### 3.6 El «puf» clásico de dibujito
1. Causa: algo desaparece, cae, aparece (o un golpe).
2. 1–2 cuadros: estallido, una forma con puntas o una estrella blanca (opcional).
3. 2–4 cuadros: 5–8 bolas salen del centro en círculo y crecen (la nube **tapa** el objeto: aquí se hace el cambio).
4. 6–10 cuadros: las bolas siguen hacia afuera más lento, aparecen agujeros en el centro (el centro se vacía primero).
5. 6–10 cuadros: las bolas se achican a motas; 1–3 motitas quedan flotando un poco más.
Total: **0,6–1 s**. El cambio del objeto ocurre en el cuadro de máxima cobertura.

### 3.7 Ciclos (loops)
Columnas, vapor y niebla van en ciclo: el último dibujo encadena con el primero. Truco: el ciclo es una **fila de bolas
que nacen cada N cuadros**; si el ciclo dura 24 cuadros y nace una cada 8, entran 3 en el ciclo y el corte no se ve.
Duraciones cómodas: 24, 36 o 48 cuadros (1, 1,5, 2 s) para vapor; 48–96 para columnas y niebla.

### 3.8 Lo que se ve falso
- Bolas que suben **a velocidad constante** o se frenan todas igual.
- **Todas del mismo tamaño** o espaciadas parejo.
- Humo que **desaparece de golpe** o baja la opacidad entera sin romperse.
- Humo que **nace del aire** (sin causa) — rompe la regla de Jorge.
- Un ciclo que «late» (todas las bolas cambian al mismo tiempo).
- Luz que cambia de lado entre bolas, o sombra plana sin dirección.
- Columna que se ensancha demasiado rápido (más de ~15° de semiángulo sin viento) o nada.
- Polvo de impacto que **sube derecho** en vez de correr por el piso primero.
- Vapor que se queda mucho rato (el vapor se va rápido; el humo pesado se queda).

---

## 4. Usos en gráficos en movimiento

Lo que existe en las tiendas (solo para ver qué se ofrece): revelado de logo con humo (estallido, humo que sube, humo
que gira, en espiral, de colores), estela de humo que cruza la pantalla, paquetes de «elementos de humo» con
transiciones y títulos; en las tiendas van en categorías de **Logo Reveal, Títulos, Transiciones, Overlays, Lower
Thirds** (búsqueda: Storyblocks, Renderforest, Envato, Motion Array, Adobe).

| Uso | Cómo funciona | Duración típica (aprox.) | Ciclo o una vez |
|---|---|---|---|
| **Transición de humo** | Una causa (estallido, chorro desde un borde) llena la pantalla; en el cuadro de cobertura total se cambia de clip; el humo se abre desde el centro y se va | 0,8–1,5 s (cubre a los 0,3–0,6 s) | una vez |
| **Revelado de texto/logo** | Una bocanada envuelve el lugar; al abrirse, las letras ya están; o las letras se deshacen en humo que se lleva el viento | 2–4 s | una vez |
| **Overlay de niebla abajo** | Manto que rueda en el tercio inferior | 4–8 s | ciclo |
| **Humo que sube sobre el video** | Columnas o jirones desde abajo | 3–6 s | ciclo |
| **«Puf» de aparecer/desaparecer** | Para stickers, objetos, personas | 0,5–1 s | una vez |
| **Polvo en el golpe de la música** | Puff bajo en cada golpe (aterriza el texto, cae un objeto) | 0,4–0,8 s | una vez, repetible |
| **Tercio inferior con humo** | La barra aparece desde una bocanada lateral o la barra «arrastra» humo al entrar | 2–4 s entrada + mantener | una vez |
| **Título con humo detrás** | El título sale de un estallido y queda humo flotando lento detrás | 2–3 s + ciclo de fondo | mezcla |

**Capas y mezcla.**
- Entregar con **alfa** (canal transparente): es lo más útil en un editor.
- Humo blanco sobre video oscuro: también va bien en modo **Pantalla** (screen); el humo negro, en modo
  **Multiplicar**. Nuestro estilo plano se ve mejor con alfa normal (bandas sólidas).
- **Mate de pista:** el humo de una transición puede servir de máscara (lo cubierto por humo muestra el clip nuevo).
- **Formatos:** 16:9 y 9:16. En vertical el humo **sube más alto y es más angosto**; la transición cubre desde abajo o
  desde el centro. Dejar márgenes: en TikTok/Instagram/Shorts la parte de abajo y la derecha las tapan los botones.

---

## 5. Catálogo propuesto (lo que un creador querría)

Cada uno con su historia (causa → acción → consecuencia → se apaga).

| # | Efecto | Historia | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|---|
| 1 | Puf de aparecer | Estallido chico → nube redonda → al abrirse está el objeto | 0,7 s | una vez | Cambio en el cuadro de máxima cobertura; centro se vacía primero |
| 2 | Puf de desaparecer | Igual, al abrirse ya no está; 2 motas quedan | 0,8 s | una vez | Motas que flotan un poco más |
| 3 | Polvo de aterrizaje | Algo cae (sombra que crece) → golpe → anillo bajo a los lados | 0,6 s | una vez | Corre pegado al piso antes de subir |
| 4 | Polvo de golpe fuerte | Impacto → anillo ancho + 2 rocas chicas → nube que sube y se queda | 1,5 s | una vez | Cuadro de impacto aplastado; disolución larga |
| 5 | Pasos con polvo | Pie toca → 2 bocanadas chicas | 0,4 s | una vez, repetible | Chicas y rápidas, a ras |
| 6 | Vapor de taza | Taza caliente → 3 cintas que se cruzan y desaparecen | 2 s | ciclo | Cintas que nacen desfasadas; se van a poca altura |
| 7 | Chorro de tetera | Silbido/hervor → hueco invisible → chorro blanco que sube | 2 s | ciclo | El hueco junto al pico (es lo real) |
| 8 | Vela apagada | Llama se encoge y se apaga → una cinta sube y se enrosca → se va | 3 s | una vez | Una sola cinta, lenta, que termina en rizo |
| 9 | Incienso / cigarrillo | Brasa → hilo recto → S → enredo | 4 s | ciclo | Tres zonas claras; muy lento, en tres |
| 10 | Fogata | Fuego → columna de bolas oscuras abajo, grises arriba | 3 s | ciclo | Luz cálida desde abajo; bolas que frenan al subir |
| 11 | Chimenea con viento | Tubo → columna que se acuesta | 4 s | ciclo | Base en arco, franja horizontal arriba |
| 12 | Bocanada de cañón / disparo | Fogonazo → chorro adelante (con anillo) → nube que flota | 2,5 s | una vez | 3 cuadros explosivos y luego casi quieto |
| 13 | Anillo de humo | Bocanada corta → dona que viaja, crece, se frena y se abre en C | 3 s | una vez | Giro interno; la C final |
| 14 | Explosión con humo | Destello → bola → enrollado arriba → negro que pasa a gris → se rompe en pedazos | 2,5 s | una vez | Negro abajo, gris arriba; agujeros al final |
| 15 | Hongo de explosión | Bola sube → dona arriba → tallo → sombrero que se aplana | 4 s | una vez | Bordes que se enroscan hacia abajo |
| 16 | Bomba de humo de color | Lata cae y suelta → chorro denso → nube grande que rueda | 4 s | una vez (cola en ciclo) | Color intenso con sombra del mismo color más oscuro |
| 17 | Derrape | Rueda gira → nube blanca detrás que crece y se queda | 3 s | una vez | La nube se queda donde nació (no sigue al auto) |
| 18 | Estela de cohete | Cohete pasa → estela que se ensancha y se deshace en jirones | 3 s | una vez | La estela vive más que el cohete |
| 19 | Escape de auto | Arranque → bocanada (negra si acelera, blanca en frío) | 1,5 s | una vez | Chorro corto horizontal que pasa a subir |
| 20 | Aliento en el frío | Persona exhala → bocanada → se va | 1,2 s | una vez | Sale a la altura de la boca y desaparece rápido |
| 21 | Niebla al ras | Manto que entra por un lado y rueda | 6 s | ciclo | Muy lento; rizos suaves arriba |
| 22 | Transición de humo | Chorro desde un borde → llena pantalla → se abre al nuevo clip | 1,2 s | una vez | Cobertura total en 0,4–0,5 s |
| 23 | Transición de estallido | Explosión al centro → cubre → se abre desde el centro | 1 s | una vez | Centro se vacía primero |
| 24 | Texto que sale del humo | Bocanada → al abrirse, el texto | 2,5 s | una vez | El texto aparece tapado, nunca a la vista |
| 25 | Texto que se deshace en humo | Viento (líneas) → letras se rompen en jirones hacia un lado | 2,5 s | una vez | Empieza por un lado y avanza |
| 26 | Tercio inferior con humo | Bocanada lateral → la barra sale de ella | 3 s | una vez | El humo se queda flotando detrás un poco |
| 27 | Humo mágico | Varita/destello → cinta que serpentea → rodea y se va en motas brillantes | 2 s | una vez | Movimiento con intención, no sube por calor |
| 28 | Polvo en el golpe (música) | Golpe → puff bajo y ancho bajo el texto | 0,5 s | una vez | Corto para encadenar en cada golpe |

---

## 6. Resumen para el generador (reglas listas para usar)

1. **Causa visible siempre**: fuente (pico, brasa, llama, rueda, objeto que cae). Nada nace del aire.
2. **Columna:** cinta lisa abajo → S → bolas; semiángulo ~8–10° (6–15°); las bolas frenan al subir (≈ altura^−1/3).
3. **Bocanada:** 10–15 % aparecer, 25–35 % crecer, 50–65 % disolverse. Ease-out largo.
4. **Disolución:** agujeros → pedazos → achicarse sin dejar de moverse → motas. Nunca un «pop».
5. **Impacto:** primero a ras, alto ≈ 1/4–1/6 del ancho, luego sube.
6. **Anillo:** puff corto (<4) = dona limpia; largo = dona con cola; se frena, crece, se abre en C.
7. **Viento:** se acuesta y se deshace ~5 veces más rápido.
8. **Color cuenta la historia:** vapor blanco que se va rápido; gris de leña; negro pesado que se aclara al subir.
9. **2–3 bandas**, luz de un lado fijo, la bola de adelante sombrea a la de atrás.
10. **En dos** el cuerpo; en uno solo el estallido; en tres la niebla y el hilo de incienso.

---

## Fuentes

Leídas directamente:
- https://en.wikipedia.org/wiki/Plume_(fluid_dynamics)
- https://en.wikipedia.org/wiki/Vortex_ring
- https://en.wikipedia.org/wiki/Kelvin%E2%80%93Helmholtz_instability
- https://en.wikipedia.org/wiki/Mushroom_cloud
- https://www.fireengineering.com/firefighter-training/the-art-of-reading-smoke-understanding-the-color/
- https://design.tutsplus.com/tutorials/how-to-animate-explosion-effects--cms-30960

Solo por el resumen del buscador (no abiertas):
- https://doc.comsol.com/6.3/doc/com.comsol.help.models.cfd.incense_stick/models.cfd.incense_stick.pdf (turbulencia a 40–50 cm del incienso)
- https://user.engineering.uiowa.edu/~fluids/Posting/Video_Gallery/video_ch09/v9_3.html (cigarrillo laminar → ondulado → turbulento)
- https://van.physics.illinois.edu/qa/listing.php?id=2179 (la columna acelera y se vuelve turbulenta)
- https://le289293.blogspot.com/2020/12/fx-blog-smoke-plume.html (notas sobre Elemental Magic de Gilland; la página dio 404 al abrirla)
- https://www.routledge.com/Elemental-Magic-Volume-I-The-Art-of-Special-Effects-Animation/Gilland/p/book/9780240811635
- https://theseus.fi/bitstream/handle/10024/137717/Salla_Oona.pdf (tesis con sección humo, vapor, polvo)
- https://apps.dtic.mil/sti/pdfs/AD0645931.pdf (informe BRL 1965: los anillos en el aire decaen y se deforman)
- https://flowvis.org/OldGalleries/2012/Team-1/Reports/Ohmart_Devin.pdf (velocidad del anillo ≈ inversa del radio; anillos lentos crecen más)
- https://avo.alaska.edu/pdfs/B2047_p101to106.pdf (flujo de ceniza que corre por el suelo, se vuelve liviano y se despega)
- https://people.maths.bris.ac.uk/~maajh/PDFPapers/BullVolcAshClouds.pdf (escalas de expansión radial t^4/5 y t^3/4)
- https://indianapublicmedia.org/amomentofscience/clouds-kitchen.php (el vapor se ve a ~1 cm del pico)
- https://ricuti.com.ar/ciru/nubes_en.html (el vapor vuelve a evaporarse ~1 m arriba)
- https://scicentric.org/is-steam-a-gas-science (hueco invisible junto al pico)
- https://www.vehicleservicepros.com/training-and-resources/tech-tips/blog/21083831/ask-the-expert-what-can-exhaust-smoke-tell-me (colores del escape)
- https://www.vfxvoice.com/the-return-of-hand-drawn-and-stylized-effects-animation/ (explosiones a mano en tonos; partículas en dos tonos; anime en dos)
- https://www.adobe.com/uk/creativecloud/animation/discover/cel-shading (cel shading = bloques de color)
- https://lesterbanks.com/tag/after-effects-smokey-text-effect/ (humo plano cel en After Effects)
- https://axebps-redlib.hf.space/r/animation/comments/1cfejwg/question_is_there_any_way_i_can_make_this (piezas secundarias con su propio tiempo; anecdótico)
- https://www.bloopanimation.com/lesson/animated-cards-2 (tarjeta de polvo al aterrizar)
- https://www.storyblocks.com/templates/search/fire-smoke , https://www.renderforest.com/template/rising-smoke-logo-reveal ,
  https://elements.envato.com/smoke-burst-reveal-XFYMDV8 , https://motionarray.com/after-effects-templates/smoke-logo-reveal-44163
  (solo para ver qué categorías existen)

Los valores marcados «(aprox.)» son reglas prácticas propias (observación común y escalas clásicas de Morton–Taylor–Turner
y de la inestabilidad de Kelvin–Helmholtz), no medidas de una fuente concreta.
