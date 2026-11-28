# Estudio: el FUEGO para los VFX propios de Flip Studio

Para qué sirve: hacer **nuestros** efectos de fuego planos, estilo dibujo animado (pocas bandas de color, borde
oscuro, núcleo claro, puntos casi blancos, animados cuadro a cuadro y casi siempre «de a dos»), sin copiar el arte
de nadie. Aquí está lo que hace el fuego de verdad, cómo lo dibujan los animadores de efectos y qué piezas tendría
que tener Stock. Cada pieza sigue la regla de Jorge: **causa visible → acción → consecuencia → se apaga**.

Notas de lectura:
- «De a dos» = cada dibujo se queda 2 cuadros. A 24 cuadros por segundo (cps) son 12 dibujos por segundo; a 30 cps, 15.
- Cuando un número es cálculo mío a partir de una fórmula, lo digo («cálculo propio»). Cuando no lo pude confirmar en
  una fuente, lo digo también.

---

## 1. Cómo se comporta una llama de verdad

### 1.1 Dos clases de llama

| Clase | Ejemplos | Qué se ve |
|---|---|---|
| **De difusión** (el combustible y el aire se encuentran recién en la llama) | vela, fósforo, encendedor, fogata, papel, incendio | Llama **amarilla-naranja**, alta, que baila; azul solo en la base; humo si le falta aire |
| **Premezclada** (el gas ya viene mezclado con aire) | hornilla de cocina, mechero Bunsen con el aire abierto, soplete | Llama **azul**, corta, firme, casi no baila; un cono interior más claro; no hace humo |

Para 2D: la premezclada es casi un dibujo fijo que tiembla un poco (2–3 dibujos de vibración); la de difusión es la
que «vive»: lenguas que suben, se separan y se apagan.

### 1.2 Por qué el fuego sube

El gas caliente pesa menos que el aire y sube (flotación). Ese chorro que sube arrastra aire de los costados, por eso
la llama **se angosta hacia arriba** (lágrima). Sin gravedad (en el espacio) una vela hace una llama **redonda y azul**:
la forma de lágrima la da solo la subida del aire caliente.

Traducción a 2D: **todo** en una llama se mueve hacia arriba (o hacia donde empuja el viento). La base es ancha y
estable; la punta es delgada y caótica.

### 1.3 Las tres zonas de una llama grande (fogata, hoguera)

Los estudios de McCaffrey (NIST) dividen la llama en:
1. **Zona continua** (abajo): siempre hay llama. Es el «cuerpo».
2. **Zona intermitente** (al medio-arriba): la llama aparece y desaparece; aquí nacen las **lenguas que se sueltan**.
3. **Penacho** (arriba): ya no hay llama, solo gas caliente y humo que se enfría y frena.

Traducción a 2D: el cuerpo (abajo) cambia poco entre dibujos; la parte intermitente es donde se cortan pedazos; arriba
del todo solo hay humo y chispas. **El núcleo se queda cerca de la fuente, las puntas son las que se vuelven locas.**

### 1.4 El «bombeo» (puffing): estrangulamiento y soplo

Una llama grande no sube pareja: hace un ciclo que se repite.
1. Se **hincha** en la base.
2. Se forma un **anillo de remolino** alrededor (como un anillo de humo) que la **estrangula** a media altura (el «cuello»).
3. La parte de arriba **se desprende** como una burbuja o lengua.
4. Esa burbuja sube, se achica y se apaga; la base vuelve a hincharse.

**Cada cuánto pasa (la cifra más útil de todo el estudio):** la frecuencia baja con el tamaño del fuego,
aproximadamente **f ≈ 1,5 / √D** (f en veces por segundo, D = ancho de la base en metros; varios estudios dan
entre 1,5 y 1,7).

| Fuego | Ancho de base | Bombeos por segundo | Cuadros por bombeo a 24 cps | Dibujos de a dos |
|---|---|---|---|---|
| Vela | ~1 cm | 10–20 (medido en laboratorio) | 1–2 | — (se ve como temblor) |
| Encendedor / fósforo | ~1–2 cm | ~10 | ~2 | — |
| Antorcha | ~10 cm | ~4,7 | ~5 | 2–3 |
| Fogata | ~50 cm | ~2,1 | ~11 | 5–6 |
| Hoguera grande | ~2 m | ~1,1 | ~23 | 11–12 |
| Frente de incendio | ~10 m | ~0,5 | ~48 (2 s) | ~24 |

(Las filas de antorcha a frente de incendio son cálculo propio con la fórmula. McCaffrey midió ~3 Hz en la zona
intermitente de sus quemadores de laboratorio.)

**Lección central:** **cuanto más grande el fuego, más lento se mueve.** Una fogata bombea dos veces por segundo; un
incendio, una vez cada dos segundos. Un fuego pequeño animado lento parece gigante; uno gigante animado rápido parece
de juguete. Para una vela, los 10–20 Hz reales son más rápidos que lo que se puede dibujar: se dibuja un **temblor
suave** de la punta (2–4 dibujos que se alternan) y, cada tanto, una lengua que se estira y vuelve.

### 1.5 Altura de la llama

La altura media de una fogata sigue una fórmula de ingeniería (Heskestad): **L ≈ 0,235·Q^0,4 − 1,02·D** (Q en kW, D en
m). Una fogata de ~50 kW y 0,5 m de base da unos **0,6 m** de llama (cálculo propio). Las puntas sueltas suben más
que esa media. En una vela, lo que manda la altura es el grosor de la mecha.

Traducción a 2D: en una fogata la llama mide más o menos **1 a 1,5 veces el ancho de la base**; las lenguas sueltas
llegan a 1,5–2 veces antes de desaparecer.

### 1.6 Velocidad con que sube

El gas de la llama sube a una velocidad del orden de **√(g·L)**: para una llama de 1 m, unos **2–3 m/s**; para una
vela (3 cm), unos **0,3–0,5 m/s** (cálculo propio, orden de magnitud). En la zona intermitente la velocidad es casi
pareja; en el penacho de humo **frena** a medida que sube.

Traducción a 2D: una lengua suelta de una fogata recorre su propia altura en **~0,3–0,5 s** (8–12 cuadros a 24 cps)
mientras se achica. El humo de arriba va **cada vez más lento** (facilidad de salida, «ease-out»).

### 1.7 Color y temperatura

En una vela (Wikipedia, zonas):
- **Base azul** (~800 °C): ahí el combustible se quema limpio; el azul es luz de la reacción química, no de calor.
- **Zona oscura** justo sobre la mecha (~600–1000 °C): cera en vapor que todavía no arde.
- **Zona amarilla-blanca**, la más brillante (~1200 °C): **hollín** (partículas de carbón) incandescente. Es la más
  luminosa pero **no** la más caliente.
- **Velo exterior** casi invisible (~1400 °C): la parte más caliente.

En un fuego grande: lo más cercano al combustible se ve **blanco-amarillo**, encima **naranja**, y las puntas **rojas**,
que ya se están enfriando; arriba de todo, **humo oscuro** (hollín que no llegó a quemarse). Un fuego con poco aire
(casa, neumático) es más frío (600–850 °C), más rojo y más humeante.

Temperaturas de referencia: brasa de carbón 750–1200 °C; madera y gasolina ~1000 °C; soplete de propano 1200–1700 °C;
oxiacetileno hasta ~3300 °C (blanco-azulado).

Traducción a 2D (la paleta en bandas):

| Banda | Dónde | Color | Para qué |
|---|---|---|---|
| Punto blanco | pequeño, pegado a la fuente | blanco-crema | el «calor» |
| Núcleo | dentro, cerca de la base | amarillo claro | da la forma estable |
| Cuerpo | la mayor parte | naranja | la silueta |
| Borde / puntas | contorno y lenguas sueltas | rojo-naranja oscuro o rojo vino | se enfría, cierra la forma |
| (opcional) base azul | solo en vela, fósforo, hornilla | azul | dice «gas» o «llama limpia» |
| Humo | arriba de todo | gris-marrón oscuro, semitransparente | consecuencia; muerte |

Regla: **los colores van del centro-abajo (claro) hacia fuera-arriba (oscuro)**. Cada banda interior es una forma
más chica, más baja y más tranquila que la de afuera.

### 1.8 Lenguas que se sueltan

Al estrangularse la llama, la parte de arriba se corta y sube sola. Esa lengua: sube, **se achica**, se pone **más
roja** y se **apaga en el aire** en unas décimas de segundo. Nunca desaparece de golpe; se consume.

### 1.9 Brasas, chispas y pavesas

- **Color = temperatura:** una chispa de acero sale **blanco-naranja** y se apaga pasando a **rojo opaco** y luego
  invisible. Se enfría por el aire y por su propia luz.
- **Chispas de amoladora o soldadura:** salen en línea recta tangente al disco y caen en **arcos parabólicos**
  (gravedad + freno del aire); se ven como **rayas** (estelas). Al principio salen juntas y rápidas; lejos se separan
  en dos grupos: las rápidas y calientes, y las lentas y frías. Las de acero al carbono **revientan** en pequeñas
  ramas (como una mini estrella de fuegos artificiales), se desvían y se apagan rápido después del estallido.
- **Brasas de fogata:** suben con la columna de calor, **más rápido en el centro**, frenan arriba y luego **flotan y
  bajan** un poco, haciendo zigzag. Salen **en ráfagas**, cuando hay una subida fuerte del fuego (un tronco que cae, una
  ráfaga de viento), no en un chorro parejo.

Traducción a 2D: la chispa es un punto o una raya corta que cambia de color **blanco → amarillo → naranja → rojo →
nada** en 8–20 cuadros. Las brasas se sueltan **en grupos** sincronizados con los bombeos de la llama.

### 1.10 El viento

El viento **inclina** la llama: con más viento se acuesta más y queda más cerca del suelo (la inclinación crece con la
raíz de la relación viento²/tamaño del fuego, según varios estudios). En un incendio empujado por viento las llamas
quedan casi horizontales al encenderse. El viento también hace que el frente **avance a pulsos**, con ráfagas.

Traducción a 2D: el eje de la llama es una curva en S que se dobla; la base se queda fija y la punta va con el viento.
Las ráfagas se animan como **empujones**: la llama se acuesta 4–6 dibujos y vuelve con un pequeño rebote.

### 1.11 El humo y el final

Cuando el fuego se queda sin combustible: la llama baja, se vuelve **más roja y más chica**, las lenguas se separan
cada vez más seguido de una base que ya casi no existe, aparece **más humo** (combustión incompleta), y quedan
**brasas** que brillan y se apagan. Al soplar una vela sale un hilo de **humo blanco** que sube recto y luego se
enrosca.

Eso es la «muerte» natural de cualquier pieza: **llama → llama chica y roja → humo + brasas → nada**.

---

## 2. Variedades de fuego (qué se ve en cada una)

| Variedad | Causa visible | Acción | Consecuencia | Cómo muere | Detalles que la hacen creíble |
|---|---|---|---|---|---|
| **Vela** | mecha y cera | llama en lágrima con temblor suave, base azul diminuta | luz cálida | se sopla: la llama se inclina, se corta y sale un hilo de humo | casi no bombea; oscila de lado lentamente |
| **Fósforo** | cabeza que roza la caja | **destello**: un estallido de gas y chispas en ~5 ms (un solo cuadro de destello), humo blanco | la llama se calma en ~1 s a una lágrima pequeña | se sacude: la llama se estira hacia atrás y se apaga; humo | el destello es **más grande** que la llama después; la cabeza queda negra |
| **Encendedor** | chispa de la piedra | 2–3 chispas, ¡puf! llama azul abajo, amarilla arriba | llama alta y firme | se suelta el botón: la llama se encoge hacia la boquilla en 3–4 dibujos | más estable que el fósforo |
| **Antorcha** | trapo con aceite en un palo | base redonda gruesa, punta delgada alta, bombeo ~4–5 por s | humo oscuro arriba | baja, se vuelve roja, humea | punta que cambia de lado entre dibujos |
| **Fogata** | leña cruzada | varias lenguas que se cruzan, bombeo ~2 por s, brasas en ráfagas | humo, luz que parpadea en el piso | brasas rojas que respiran (brillan y bajan) | lenguas de distinto tamaño, nunca simétricas |
| **Hoguera grande** | pila grande | columnas que se retuercen, ~1 bombeo por s, muchas chispas | humo negro espeso | se derrumba, quedan brasas | todo **lento**; las formas grandes se dividen en pequeñas arriba |
| **Papel que se quema** | fósforo en una esquina | frente que **avanza** por el borde (~1 mm/s en papel real; se acelera en video), línea brillante delante, **línea negra de carbón** detrás | el papel se **enrosca** hacia arriba y queda ceniza gris | la ceniza se desprende en pedazos que flotan | el borde que avanza es irregular, con «dientes» |
| **Frente de incendio** | pasto seco | pared de llama que avanza y se inclina con el viento, ~0,5 bombeos por s | humo oscuro enorme, brasas lanzadas adelante | queda suelo negro con brasas | escala: la llama se mueve **lentísimo** |
| **Hornilla de gas** | perilla que gira | anillo de llamitas **azules** que se encienden en cadena alrededor (una tras otra, ~0,2–0,3 s la vuelta) | anillo firme | se cierra: se encogen todas juntas, ¡pop! | casi sin bombeo; temblor fino |
| **Bola de fuego / explosión** | chispa, barril, golpe | destello blanco (1–2 cuadros), bola que **crece rápido** (a velocidad casi pareja) y al mismo tiempo **sube**, se enrolla en un hongo (anillo que gira hacia dentro y hacia abajo) | humo negro que sale por las orillas y tapa la bola | el fuego queda **dentro** del humo, se apaga desde fuera hacia dentro; el humo se abre y se aclara | la bola NO es un círculo: es una nube de bultos; crece con «ease-out» |
| **Lanzallamas** | boquilla | chorro que sale fino y se **abre** en abanico, se curva hacia arriba al perder fuerza | la punta se rompe en bolas que suben | se suelta el gatillo: el chorro se corta en la boquilla y la última parte sigue volando y se apaga | loop corto de a dos |
| **Reguero de gasolina** | chispa en un extremo | la llama **corre** por la línea (rápido, ~10–20 cuadros para cruzar la pantalla) y deja una fila de llamas detrás | fila que arde, más alta donde empezó | se apaga en el mismo orden en que se encendió | la cabeza del reguero es más alta y brillante |
| **Anillo / círculo de fuego** | el mismo reguero en círculo, o un golpe en el centro | se cierra el círculo | cerco de llamas que encierra algo (producto, texto) | baja todo junto o se apaga en espiral | las llamas se inclinan hacia fuera o hacia el centro según el viento |
| **Fuego mágico** | mano, runa, objeto | llama que se forma en el aire, colores no naturales (azul, verde, violeta) | espirales, chispas que orbitan | se cierra sobre sí y estalla en chispas | **conservar la física**: sigue subiendo, sigue teniendo núcleo claro |
| **Llama en texto o logo** | chispa que toca la letra | el fuego nace en un punto y recorre el contorno | las letras quedan en llamas (o se queman) | revelado: el fuego se va y deja el texto; o el texto se consume a ceniza | las llamas salen **del borde de arriba** de cada letra |
| **Chispas de amoladora / soldadura** | disco o electrodo | chorro de rayas en abanico, arcos que caen, rebotes en el piso | algunas estallan en ramitas | se apagan pasando a rojo | rayas largas (por movimiento), no puntos |
| **Brasas que suben** | fuego fuera de cuadro (abajo) | puntos naranjas que suben en zigzag, en ráfagas | flotan, frenan | se apagan a rojo y desaparecen | tamaños y velocidades distintos; algunos se van de foco |
| **Fuegos artificiales** | cohete con estela | sube, frena arriba, **estalla** en estrellas | estrellas caen en arcos, parpadean | se apagan pasando a rojo, queda humo | son **chispas**, no llama: van en el catálogo de «chispas» |

Números de referencia:
- Destello de un fósforo al encenderse: unos **5 milisegundos** (filmado a alta velocidad). En video es **1 cuadro**
  (como mucho 2) de destello.
- Cabeza del fósforo que termina de arder: unos **2,3 s**.
- Papel: el frente avanza a **0,5–0,8 mm/s** en las pruebas de laboratorio (hoja horizontal, sin viento). Hacia arriba
  y con la llama empujando va mucho más rápido. En un efecto se exagera: **2–3 s** para quemar la pantalla.
- Bola de fuego: el diámetro crece a velocidad casi constante mientras arde; la duración crece apenas con la cantidad
  de combustible (como la raíz cúbica de la masa). Recuerdo, sin confirmar en la fuente: diámetro ≈ 5,8·m^(1/3) m y
  duración ≈ 0,45·m^(1/3) s (m en kg). En 2D: destello 1–2 cuadros, crecimiento 6–10, hongo y humo 20–40, total
  **1,5–3 s**.

---

## 3. Cómo se anima el fuego en 2D (efectos dibujados)

### 3.1 Las formas

- **Lágrima:** base redonda ancha, punta delgada. Es la forma de partida de casi todo.
- **Curva en S:** el eje de la llama no es recto; ondula. En cada dibujo la onda **sube un poco** (principio de onda:
  la forma viaja de abajo hacia arriba, como una bandera de pie).
- **S → C → S:** la silueta pasa de S a C y vuelve a S. Así se ve que la llama «respira» sin girar.
- **Ganchos y cortes en C:** el contorno no es un globo liso; se le «muerden» curvas en C, y donde se juntan dos C
  queda una punta afilada (gancho). Los ganchos y las C deben ser **de tamaños distintos**.
- **Pedazos que se separan arriba:** en un dibujo la punta se estrangula, en el siguiente queda suelta, en los
  siguientes sube, se achica y desaparece.

### 3.2 El ciclo de una lengua (cuatro fases)

1. **Subida:** la lengua crece desde la base.
2. **Hinchazón:** engorda en la parte de arriba.
3. **División:** se estrangula y se corta.
4. **Reducción:** el pedazo suelto se achica hasta nada; la base empieza la siguiente subida.

Un ejemplo de tutorial pone las claves en los cuadros 1, 3, 5, 7, 9, 11 (intermedios en los pares) para un ciclo de
**12 cuadros**, y lo duplica para tener 24. Un animador del foro Realtime VFX usa un loop de **16 cuadros** reproducido
de a dos.

### 3.3 Cuántos dibujos y qué ritmo

| Tipo | Dibujos del loop | De a dos → duración a 24 cps | Notas |
|---|---|---|---|
| Vela, llama de logo pequeña | 6–8 | 0,5–0,7 s | temblor suave; puede ir de a tres para calmarla |
| Antorcha, encendedor | 8–10 | 0,7–0,8 s | |
| Fogata | 10–12 | 0,8–1 s | una lengua suelta cada 5–6 dibujos, alternando lados |
| Hoguera, pared de fuego | 12–16 (o 24 de a dos) | 1–1,3 s (o 2 s) | más lento = más grande |
| Lanzallamas, chorro | 6–8 | 0,5–0,7 s | rápido, se ve violento |

Ritmos: el **fuego rápido** (pequeño, nervioso, con viento) cambia mucho entre dibujos; el **lento** (grande,
pesado) cambia poco y las lenguas tardan más en subir. Para que un loop no «salte», la **base no puede crecer** más que
en el primer dibujo y el último dibujo tiene que llevar al primero (comprobar con papel cebolla).

A 30 cps: de a dos son 15 dibujos por segundo; un loop de 12 dibujos dura 0,8 s. Conviene hacer los loops en un
número de cuadros que divida bien la duración de la pieza (24, 48; o 30, 60).

### 3.4 Cómo se disipa (la regla de oro)

**Nunca desaparece de golpe.** Un pedazo de llama:
1. se separa (dibujo 1),
2. sube y se angosta (2–3),
3. se vuelve un hilito o una gotita (4),
4. desaparece (5).

Mientras sube, **pierde las bandas interiores primero** (el núcleo amarillo se va antes y queda solo el borde rojo).
Una llama que «hace pop» y se borra se ve falsa al instante.

El fuego también se apaga **de abajo hacia arriba**: primero se va la base y las lenguas quedan subiendo solas un
momento.

### 3.5 Las capas de color

- 2 a 4 bandas planas: borde oscuro (rojo), cuerpo (naranja), núcleo (amarillo), punto blanco.
- Cada banda interior es una forma propia, **más chica y más baja** que la de afuera, y con menos movimiento (el núcleo
  casi no se mueve; el borde, mucho).
- En efectos de anime el color es plano, sin sombra degradada; el brillo se suma después en composición (un resplandor
  suave alrededor, un degradado encima). En la tradición de los efectos de anime también se pone una **capa de luz
  naranja en «multiplicar» o «agregar» sobre el fondo** para que el fuego ilumine lo de alrededor.
- Con o sin contorno: sin línea en planos lejanos; con línea amarilla o roja en planos cercanos.

### 3.6 Elementos secundarios

- **Chispas:** salen en los bombeos, nunca en chorro parejo.
- **Humo:** arriba, más lento, más oscuro, de a tres (más pesado).
- **Calor que ondula** (la imagen de atrás tiembla sobre la llama): una deformación suave encima del fuego.
- **Luz en el piso y en lo cercano:** un óvalo naranja que parpadea con el mismo ritmo que los bombeos.
- **Brasas en el suelo:** puntitos que «respiran» (brillan y bajan cada ~1 s).

### 3.7 Lo que delata un fuego falso

- La llama es **simétrica** o todas las lenguas tienen el mismo tamaño.
- Contorno **demasiado perfecto** (un globo de pasta de dientes).
- Se mueve **igual de rápido** sin importar el tamaño.
- Pedazos que **desaparecen de golpe**.
- El núcleo se mueve tanto como las puntas (la base tiene que ser la parte quieta).
- El loop «salta» en el mismo punto cada vez (un tirón que se repite).
- Fuego **sin causa** (aparece de la nada) o **sin final** (se corta).
- Colores al revés (rojo en el centro, amarillo afuera) o demasiados degradados.
- Chispas que suben derecho y a la misma velocidad.
- Fuego que no ilumina nada a su alrededor.

---

## 4. Usos en gráficos animados (motion graphics)

| Uso | Cómo es | Duración típica | Loop o una vez |
|---|---|---|---|
| **Transición quemando** | la imagen A se consume desde un punto o un borde: línea brillante (amarilla-blanca) en el frente, una franja roja, luego **carbón negro** que se hace agujero y deja ver la imagen B; pavesas y humo | 1–2 s | una vez |
| **Transición con bola de fuego** | una bola de fuego llena la pantalla y al disiparse ya está la imagen B | 0,8–1,5 s | una vez |
| **Logo o texto que se revela quemándose** | una chispa enciende el borde; el fuego recorre el contorno y al irse deja el logo | 2–4 s | una vez |
| **Título en llamas** | el texto aparece (chispa → ¡puf!) y queda ardiendo; al final se apaga y humea | 3–6 s con loop al medio | entrada + loop + salida |
| **Bordes / marcos de fuego** | llamas en el borde de abajo o en los lados del cuadro | loop de 1–2 s | loop |
| **Tercio inferior con llama** | una línea de fuego corre de lado a lado y deja la barra con el nombre | 3–5 s | entrada + loop + salida |
| **Fuego detrás de un producto** | pared o anillo de llamas detrás de un objeto | loop de 2–4 s | loop |
| **Ráfaga al ritmo** | estallido corto de llama y chispas en cada golpe de la música | 0,4–0,8 s | una vez, repetible |
| **Superposición de brasas** | brasas que suben por todo el cuadro | loop de 4–10 s | loop |

Cómo se arman (lo que se usa en los programas y en los packs del mercado):
- Se entregan **con canal alfa** (fondo transparente), o sobre negro para modo de fusión **«agregar» / «trama»**
  (screen), que deja ver el fuego claro encima del video. El estilo plano con borde rojo oscuro se ve mejor en modo
  normal con alfa; el resplandor de alrededor va aparte en «agregar».
- **Mates de recorte** (track matte): la transición de quemar usa un mapa que crece (el «agujero»), un borde brillante
  derivado de ese mapa y el carbón como otra banda; así se puede usar con cualquier imagen.
- Los packs del mercado traen piezas de 4K a 30 cps, con sonido, y permiten **cambiar el color** de la llama (con
  bandas planas es fácil: cambiar 3–4 colores).
- **16:9 y 9:16:** un borde de fuego, un tercio y un fondo tienen que existir en las dos formas (o adaptarse con el
  ajuste Short/Video). Las piezas sueltas (bola de fuego, chispa) se ponen donde el usuario quiera.

---

## 5. Catálogo propuesto para Stock (cada uno con su historia)

| # | Pieza | Historia (causa → acción → consecuencia → muerte) | Duración | Tipo | Qué la hace buena |
|---|---|---|---|---|---|
| 1 | **Vela** | mecha → se enciende con un destello pequeño → llama que tiembla → se sopla: se inclina, humo blanco en espiral | 4–6 s (loop al medio) | entrada + loop + salida | temblor suave, base azul, humo que se enrosca |
| 2 | **Fósforo** | roce → destello de 1 cuadro + chispas → llama que se calma → se sacude, humo | 2–3 s | una vez | destello más grande que la llama, cabeza negra |
| 3 | **Encendedor** | piedra: 2–3 chispas → ¡puf! → llama firme → se suelta, se encoge a la boquilla | 2–3 s | una vez (+loop) | |
| 4 | **Antorcha** | loop de antorcha ardiendo; salida: baja y humea | loop 0,8 s | loop | punta que cambia de lado |
| 5 | **Fogata** | chispa en la leña → crece → arde con brasas en ráfagas → baja a brasas que respiran | 6–10 s | entrada + loop + salida | lenguas asimétricas, luz en el piso |
| 6 | **Hoguera / pared de fuego** | crece desde abajo → arde lento → se apaga en humo | loop 2 s | loop | lentitud = tamaño |
| 7 | **Hornilla** | perilla → anillo azul que se enciende en cadena → firme → se apaga con «pop» | 2–3 s | una vez + loop | cadena alrededor |
| 8 | **Bola de fuego** | destello → bola que crece y sube → hongo → humo que tapa y se abre | 1,5–3 s | una vez | bultos, no círculo; humo por fuera |
| 9 | **Explosión pequeña (golpe)** | chispa → estallido → humo y chispas | 0,6–1 s | una vez | para ritmo y golpes |
| 10 | **Lanzallamas** | boquilla → chorro que se abre y sube → se corta y la cola vuela y se apaga | 2–3 s | entrada + loop + salida | |
| 11 | **Reguero de fuego** | chispa en un extremo → corre por la línea → fila que arde → se apaga en orden | 2–4 s | una vez | cabeza brillante |
| 12 | **Anillo de fuego** | reguero en círculo o golpe al centro → cerco → baja o espiral | 3–5 s | entrada + loop + salida | para productos y logos |
| 13 | **Papel quemándose (transición)** | chispa en una esquina → frente brillante + carbón → agujero que deja ver la imagen B → pavesas flotan | 1,5–2,5 s | transición | borde dentado, ceniza que se enrosca |
| 14 | **Transición bola de fuego** | estallido que llena el cuadro → se disipa en la imagen B | 1–1,5 s | transición | |
| 15 | **Logo / texto que arde** | chispa en el contorno → el fuego lo recorre → se va y deja el logo (o lo consume a ceniza) | 2–4 s | una vez | llamas desde el borde de arriba de la letra |
| 16 | **Título en llamas** | ¡puf! → texto ardiendo → se apaga, humo | 3–6 s | entrada + loop + salida | |
| 17 | **Borde de fuego** (abajo / lados / marco) | se enciende desde una esquina → arde → baja | loop 1–2 s | loop (+entrada) | versión 16:9 y 9:16 |
| 18 | **Tercio inferior de fuego** | línea que corre → barra → se apaga y humea | 3–5 s | entrada + loop + salida | |
| 19 | **Chispas de amoladora** | disco → abanico de rayas → arcos y rebotes, algunas revientan → se apagan rojas | loop 1 s | loop | rayas, no puntos; dos grupos de velocidad |
| 20 | **Chispas de soldadura** | arco blanco → lluvia de chispas que caen y rebotan | loop 1–2 s | loop | destello azul-blanco en la fuente |
| 21 | **Brasas que suben** (superposición) | fuego fuera de cuadro → brasas en ráfagas, zigzag → se apagan | loop 4–10 s | loop | ráfagas, tamaños distintos |
| 22 | **Fuego mágico** (azul, verde, violeta) | mano o runa → llama que se forma → orbita → se cierra y estalla | 2–4 s | una vez + loop | sigue la física: sube, núcleo claro |
| 23 | **Ráfaga al ritmo** | golpe → estallido corto de llama + chispas → humo | 0,4–0,8 s | una vez | sincronizable con la música |
| 24 | **Brasas en el suelo / restos** | lo que queda después: brasas que respiran + humo fino | loop 3 s | loop | sirve de «final» para otras piezas |
| 25 | **Fuegos artificiales** | cohete con estela → estalla → estrellas que caen → humo | 2–3 s | una vez | son chispas; ir con el catálogo de chispas |

Orden sugerido (de lo simple a lo difícil): vela → fósforo → antorcha → fogata (con eso queda resuelto el «motor» de
lenguas, bandas y disipación) → chispas y brasas → reguero y anillo → papel quemándose (transición) → bola de fuego y
explosión → logo/texto → el resto.

---

## Fuentes

Leídas directamente:
- https://en.wikipedia.org/wiki/Flame (color, temperaturas, difusión y premezclada, llama sin gravedad)
- https://en.wikipedia.org/wiki/Candle (zonas de la vela y temperaturas)
- https://www.vfxapprentice.com/blog/how-to-draw-stylized-fire-flames (formas: S, cortes en C, ganchos, errores)
- https://realtimevfx.com/t/traditional-flame-animation/9894 (loop de 16 cuadros de a dos)
- https://tips.clip-studio.com/en-us/articles/8096 (ciclo subida–hinchazón–división–reducción, capas de color)
- https://flashfx.blogspot.com/2015/06 (armar el loop, núcleo quieto, pedazos que se achican, S-C-S, lanzallamas de a dos)
- https://animetudes.com/2021/07/09/the-kanada-style-now/ (efectos de anime: color plano, ritmo de unos/dos/tres)

Solo a través del resumen del buscador:
- https://arxiv.org/pdf/1803.10400 (parpadeo de llamas por flotación, f = 1,5/√D)
- https://repository.lboro.ac.uk/articles/journal_contribution/A_review_of_research_and_experimental_study_on_the_pulsation_of_buoyant_diffusion_flames_and_pool_fires/9547682 (f ≈ 1,68·D^-0,5)
- https://archive.aps.org/dfd/2017/d35/1 (charcos de pocos cm bombean ~10 Hz)
- https://arxiv.org/pdf/1912.03642 (llamas de laboratorio 10–20 Hz, inestabilidad de Kelvin-Helmholtz)
- https://nvlpubs.nist.gov/nistpubs/Legacy/IR/nbsir79-1910.pdf (McCaffrey: zonas continua, intermitente y penacho; ~3 Hz)
- https://homo-deus-lab.pages.dev/lab/fire-engineering/fire-plume/ (fórmula de altura de Heskestad; sin verificar)
- https://emergent-scientist.edp-open.org/articles/emsci/pdf/2019/01/emsci180006.pdf (chispas de amoladora: color, enfriamiento, trayectorias)
- https://cir.nii.ac.jp/crid/1390011231104905472?lang=en (estallido de chispas de acero al carbono)
- https://engineering.uci.edu/news/2024/10/uc-irvine-scientists-track-and-analyze-lofted-embers-cause-spot-fires (brasas que salen en ráfagas)
- https://www.flowvis.org/2016/09/11/marco-gardi-for-get-wet-2016/ (trayectorias de ceniza caliente sobre un fuego)
- https://flowvis.org/OldGalleries/2011/Team-1/Reports/Phee_Matthew.pdf (encendido del fósforo en ~5 ms)
- https://biologyinsights.com/how-long-does-a-match-burn/ (cabeza del fósforo ~2,3 s)
- https://core.ac.uk/download/480424501.pdf (velocidad del frente en papel 0,48–0,81 mm/s)
- https://ntrs.nasa.gov/api/citations/19970020613/downloads/19970020613.pdf (frente de brasa a ~800 °C)
- https://www.icheme.org/media/25181/the-assessment-of-major-hazards-icheme-symposium-series-71-1982-15-lihou.pdf (bolas de fuego: el diámetro crece a ritmo constante)
- https://www.aidic.it/cet/20/82/036.pdf (correlaciones de bolas de fuego del CCPS)
- https://koreascience.kr/article/JAKO200908856860450.page?lang=en (inclinación de la llama con el viento)
- https://research.fs.usda.gov/treesearch/23271 (ángulo de la llama y número de Froude)
- https://frontiersin.org/articles/10.3389/fmech.2019.00034/pdf (pulsos del frente con viento)
- https://texturelabs.org/tutorials/burn-transition-after-effects-tutorial/ (transición quemando: brasas, humo, calor)
- https://creativecow.net/forums/thread/a-more-realistic-burn-film/ (quemado con erosión del borde)
- https://vectree.io/c/digital-animation-workflow (anime de a dos; degradados en composición)
- https://wavemotioncannon.com/2016/09/18/articulating-mob-psychos-flames/ (fuego de anime que se mueve como agua)
- https://wiki.wesnoth.org/Fire_Animation (el fuego se apaga de abajo hacia arriba)
- https://motionarray.com/stock-motion-graphics/hand-drawn-fire-elements-pack-90788/ y
  https://elements.envato.com/fire-elements-motion-graphics-295E7RT (solo para ver QUÉ se vende: packs de fuego
  dibujado con alfa, 4K, 30 cps, color cambiable)

Libro de referencia que no se pudo abrir (O'Reilly da 403): Joseph Gilland, *Elemental Magic* (cap. 4 y 5, fuego,
humo y explosiones).
