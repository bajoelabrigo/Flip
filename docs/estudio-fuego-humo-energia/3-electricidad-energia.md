# Estudio: electricidad y energía para los VFX propios de Flip

Para el generador de efectos 2D de estilo plano (bandas de color planas, centro blanco muy caliente, borde de color que
brilla, dibujado cuadro por cuadro). Todo está resumido con palabras propias a partir de las fuentes del final; no se
copia arte de nadie. La regla de Jorge vale para todo: **cada efecto cuenta una historia: causa que se ve → acción →
consecuencia → se apaga.**

**Conversión que se usa en todo el documento:** a 24 cuadros por segundo (fps) un cuadro dura **41,7 ms**; a 30 fps,
**33,3 ms**. «En unos» = un dibujo distinto en cada cuadro; «en doses» = cada dibujo se queda dos cuadros (12 o 15
dibujos por segundo).

Lo que está marcado como **(práctica)** no viene de una medición sino de cómo trabajan los animadores o de mi propia
recomendación para que se vea bien; lo demás tiene número de una fuente.

---

## 1. La física y lo que de verdad se VE

### 1.1 El rayo: la secuencia completa

Un rayo de nube a tierra es una cadena de pasos. Casi todos duran menos que un cuadro de video, así que en la animación
hay que **estirar el tiempo** a propósito, pero respetando el orden:

| Paso | Qué pasa | Números reales | Cómo se ve a ojo |
|---|---|---|---|
| 1. Líder escalonado | Un canal débil baja de la nube a saltos | Saltos de ~50 m (de 3 a 200 m según el estudio), cada salto dura ~1 µs, con pausas de ~50 µs entre saltos | Casi invisible a ojo: es tenue y rápido. Las cámaras rápidas lo ven bajar ramificándose como raíces |
| 2. Ramas | El líder se abre en muchas ramas; casi todas no llegan | Las ramas más brillantes y más bajas son las que «atraen» la conexión; cuando una conecta, las demás dejan de crecer | Ramas finas, más tenues que el tronco, que se quedan cortadas en el aire |
| 3. Líder de conexión | Desde el suelo (árboles, edificios, puntas) sube una chispa corta al encuentro | No siempre se tocan punta con punta: en un caso grabado se unieron 67 m más abajo de la punta del que subía | Un hilito que sube del objeto que va a recibir el golpe: es la **causa visible** perfecta |
| 4. Descarga de retorno | El golpe brillante: la corriente sube por el canal ya hecho | Viaja a ~100 000 km/s (un tercio de la luz); dura menos de 100 µs (60–70 µs por golpe); el aire llega a ~30 000 °C | El destello blanco-azulado que deja la imagen grabada en el ojo. Todo el canal se enciende **a la vez** |
| 5. Golpes siguientes | Un «líder dardo» baja otra vez por el mismo canal, sin ramas, y llega otro golpe | Lo típico: 3 o 4 golpes por rayo (promedio medido 4,4; récord 47). Entre golpes, de unos pocos ms a varios cientos; lo común, **40–60 ms** | El **parpadeo** del rayo. Los golpes siguientes usan el mismo camino y **no tienen ramas** |
| 6. Luz que sigue | En la mitad de los rayos con varios golpes, alguno deja una luz continua | **40–500 ms** de luz continua; el canal queda conductor otros 7–100 ms | El rayo «se queda» encendido un momento antes de apagarse |
| 7. Fin | La luz visible se apaga antes de cada golpe siguiente; el calor (infrarrojo) dura hasta ~1 s | Duración total del rayo: mediana de **0,52 s** (otras fuentes: ~0,2 s) | El canal se oscurece y desaparece; queda un recuerdo en el ojo |

**Traducido a cuadros (24 fps), una versión fiel pero legible:**

- Líder bajando: **3–6 cuadros** (en la realidad es 1 cuadro o menos; lo estiramos para que se entienda de dónde viene).
  Ramas finas y tenues que avanzan a saltos, en unos.
- Conexión: **1 cuadro** con el hilito que sube del suelo encontrándose con la punta.
- Golpe principal: **1–2 cuadros** a brillo máximo, todo el canal a la vez, y el destello que ilumina la escena.
- Parpadeo: 2 o 3 golpes más, uno cada **1–2 cuadros** (40–60 ms ≈ 1–1,5 cuadros), con cuadros oscuros o tenues en
  medio. Los golpes siguientes repiten **el mismo dibujo del tronco**, sin las ramas.
- Luz que sigue: **2–8 cuadros** del tronco más fino y menos brillante.
- Apagado: **2–4 cuadros** en que el canal se adelgaza y se corta en pedazos.

Total: **~12–20 cuadros (0,5–0,8 s)**, que coincide con la mediana real de 0,52 s.

### 1.2 La forma del rayo

- **Quebrado y fractal:** cada tramo largo, visto de cerca, tiene a su vez quiebres más chicos. Medido como fractal, el
  rayo es «poco ramificado» (dimensión ~1,2: casi una línea con algunas ramas), mientras que una figura de Lichtenberg
  densa llega a ~1,7–1,8 (casi llena una superficie). Eso sirve de regla: **un rayo del cielo = pocas ramas; una
  descarga sobre una superficie = muchísimas ramas.**
- **Ramas más finas = más tenues.** Las ramas que no conectan quedan más oscuras y se detienen; el tronco que conecta es
  el más grueso y brillante.
- **Ramas hacia abajo:** las ramas apuntan en la dirección de avance (hacia el suelo en un rayo nube-tierra), abiertas
  como raíces, nunca hacia atrás.
- **Color:** el golpe es **blanco-azulado**. En plano: centro blanco puro, una banda celeste, un borde azul-violeta.

### 1.3 Arcos entre dos puntos

- **Escalera de Jacob:** el arco nace donde los dos alambres están más cerca (abajo), calienta el aire, el aire caliente
  sube y se lleva el arco; cuando la separación es demasiado grande, el arco se corta y vuelve a nacer abajo. **Es una
  historia completa en sí misma: nace → sube → se estira → se rompe → renace.** Ciclo **(práctica)**: ~1–2 s por subida.
- **Bola de plasma:** filamentos desde el centro hasta el vidrio; se mueven solos (en buena parte porque el gas calentado
  sube y los arrastra) y **todos corren hacia el dedo** que toca el vidrio, porque por ahí la corriente encuentra un
  camino más fácil. Buena idea de interacción: algo que «atrae» la electricidad.
- **Bobina de Tesla:** «serpentinas» ramificadas que salen de una punta, se retuercen y duran muy poco (los iones se
  separan, se recombinan y el aire los mueve). Si la potencia sube despacio salen menos ramas y más arco; si sube rápido,
  chispas rectas como espadas.
- **Arco de soldadura:** muy caliente (8 000–11 000 K): un punto blanco-azulado cegador y chispas.
- **Electricidad estática:** una chispa cortita entre un dedo y un metal: 1–2 cuadros y listo.

**En 2D:** el arco entre A y B se **redibuja cada cuadro** (en unos) con otra forma, pero siempre con los extremos
clavados en A y B. Entre una forma y otra, los quiebres grandes cambian poco y los chicos cambian todo: así se ve que
«serpentea» en vez de ser ruido. De vez en cuando (**(práctica)** cada 6–12 cuadros) el arco «salta» a otro punto de
contacto cercano.

### 1.4 Chispas

- Son partículas de metal caliente: brillan por calor. Las de acero salen a **1 500–1 700 °C**.
- **Color según se enfrían:** blanco → amarillo → naranja → rojo oscuro → se apagan. Las de titanio son blancas
  cegadoras; las de algunas aleaciones, cortas y rojo oscuro.
- **Vida:** cada chispa se calienta, a veces **revienta en pedacitos (se bifurca)** y luego se enfría. El acero con mucho
  carbono da chispas muy ramificadas («en arbusto»).
- **Movimiento balístico:** salen rápido en línea recta, la gravedad las curva hacia abajo y pueden rebotar en el suelo.
- **En 2D:** una chispa no es un punto, es un **trazo** (la estela que deja en un cuadro: largo = velocidad). Vida
  **(práctica)** de 6–20 cuadros; el trazo se acorta al frenar y el color pasa de blanco a naranja a rojo. Ninguna
  fuente dio una duración medida.

### 1.5 Otros fenómenos (más lentos: candidatos para «en doses»)

| Fenómeno | Lo que se ve | Números |
|---|---|---|
| **Figura de Lichtenberg** | Helecho ramificado que crece desde un punto sobre una superficie. Las positivas: núcleo denso y ramas a todos lados; las negativas: más chicas, borde circular, sin ramas | Dimensión ~1,7–1,8. Más voltaje = más grande y más ramas. En la piel de quien recibe un rayo desaparecen en ~24 h |
| **Fuego de San Telmo** (corona) | Resplandor azul o violeta, como llamitas, en puntas (mástiles, antenas, alas), con un zumbido | Continuo, puede durar minutos. Aparece en puntas porque ahí el campo eléctrico es más fuerte |
| **Rayo globular** | Esfera brillante que flota | Dura **1–30 s** (un caso medido: 1,64 s); tamaño de pomelo o de cabeza; casi siempre rojo, naranja o amarillo; en el 85 % de los relatos el tamaño y el brillo no cambian |
| **Aurora** | Cortinas que ondulan, quietas a ratos y de pronto onduladas como una tela | Verde (oxígeno, 557,7 nm) abajo, rojo (630 nm) arriba, borde de abajo rojizo-violeta. El verde se enciende y apaga en ~0,7 s; el rojo en ~107 s. Las auroras «pulsantes» laten cada pocos segundos hasta decenas |

### 1.6 Qué tan rápido cambia

- Toda la electricidad (rayo, arco, chispa estática, serpentinas) cambia **en cada cuadro**: va **en unos**. Un tutor de
  animación tradicional de efectos lo dice tal cual: el rayo lo anima en unos, y mete **cuadros vacíos** entre los
  dibujos que se apagan para que se sienta como un relámpago.
- Lo que tiene calor o masa (chispas que caen, plasma que sube, aurora, rayo globular, corona) cambia más lento: puede ir
  **en doses** sin perder vida.

---

## 2. ENERGÍA (estilizada: no es física, pero tiene sus reglas)

La energía de anime y videojuegos no imita nada real; sus reglas son las de la animación: **anticipación → golpe →
continuación → se apaga.** VFX Apprentice lo ordena en dos tipos de tiempo:

- **Impulso:** un pico claro de intensidad. O es instantáneo (sin anticipación, «¡pum!») o es un **crescendo** (varias
  cosas crecen hasta el pico).
- **Ritmo:** intensidad que varía sin un pico (bucles: un aura, un orbe flotando). Puede ser parejo o «disruptivo»
  (cambios que mantienen la atención).
- Un ataque completo mezcla los dos: **ritmo** en la carga, **impulso** al disparar, **ritmo** mientras viaja,
  **impulso** al impactar.
- Regla del latido: un pulso más rápido que **60 por minuto** se siente agresivo (ataques); más lento, amable (curación,
  premios).

### 2.1 Carga (charge-up)

- **Lo que se ve:** partículas o líneas que **convergen** hacia un punto, un brillo que crece, a veces un temblor; y justo
  antes del disparo, un pequeño **encogimiento** (anticipación).
- **Ejemplo medido de un artista de efectos:** la esfera de carga crece **despacio hasta el 120 %** de su tamaño, se
  encoge **de golpe a 0** y vuelve **al 100 %** en el cuadro en que sale el rayo. Esa contracción es la «toma de aire»
  antes del grito.
- **Curva:** lenta y acelerando (como una exponencial), nunca lineal. **(práctica)** Carga de 0,7–2 s (17–48 cuadros a
  24 fps); el encogimiento final, 2–3 cuadros; la suelta, 1 cuadro.
- **En 2D:** las partículas que llegan son trazos que apuntan al centro y se aceleran al acercarse; desaparecen al
  tocarlo y cada llegada hace crecer un poco el núcleo. El núcleo late cada vez más rápido.

### 2.2 Orbe / bola de energía

- **Partes:** núcleo blanco que late, una o dos bandas de color, borde que parpadea, vetas que giran alrededor, chispitas
  que saltan.
- **Ritmo:** el núcleo late (**(práctica)** cada 8–16 cuadros), las vetas giran en doses, el borde titila en unos.
- **Historia:** nace de una chispa → crece → flota latiendo → se suelta (disparo) o colapsa en un destello y chispitas.

### 2.3 Rayo tipo «kamehameha»

- **Capas que separan los artistas de juegos:** núcleo (la barra recta), tapa redonda en el origen, envoltura con hebras
  en espiral que corren hacia adelante, impacto con anillos que se expanden, y chispas en el origen y en el impacto.
- **Regla común:** todos tienen **un centro blanco y una cáscara de color**.
- **Borde que tiembla:** el ancho del rayo varía a lo largo y en el tiempo (en unos o doses), y las hebras de la
  envoltura se doblan y se rompen al correr.
- **Final:** el rayo se adelgaza desde atrás hacia adelante (o el núcleo se apaga primero y la cáscara después), y la tapa
  se deshace en un estallido de chispitas.
- **(práctica) tiempos a 24 fps:** anticipación 12–36 cuadros; el frente del rayo cruza la pantalla en 3–6 cuadros; rayo
  sostenido 12–48 cuadros; impacto 1–2 cuadros de destello + 8–16 de anillos y humo; apagado 6–12.

### 2.4 Onda expansiva (anillos)

- **Lo que se ve:** un anillo que sale disparado del punto de impacto, **rápido al principio y frenando** (sale fuerte y
  pierde fuerza), mientras se adelgaza y se desvanece. A veces dos o tres anillos uno detrás de otro, cada uno más débil.
- **En 2D:** **(práctica)** 6–14 cuadros; el radio sigue una curva que frena (los primeros 2–3 cuadros recorren la
  mitad); el grosor baja a cero; un poco de deformación para que no sea un círculo perfecto de computadora.

### 2.5 Aura

- Llamas de energía alrededor de una silueta que suben y se desprenden por arriba, con chispas o «burbujas» que suben.
  Es un **bucle** de ritmo: lenguas que nacen abajo, suben, se afinan y se cortan arriba. En doses.

### 2.6 Estelas, círculos mágicos, destellos, láser, líneas de velocidad

- **Estela de energía:** lo que deja un objeto rápido: banda que se afina y se corta en pedazos detrás de él.
- **Círculo mágico:** se **dibuja** (la línea recorre el círculo), luego aparecen los anillos interiores y los signos,
  gira lento, late, y al terminar se rompe en pedazos o se encoge a un punto.
- **Destello / brillo (glint):** estrella de 4 puntas que crece y se encoge en **4–8 cuadros**; buena para el remate.
- **Láser:** línea fina y recta, centro blanco, muy estable (no tiembla como un rayo); nace como un punto, se extiende
  en 1–2 cuadros y se corta.
- **Líneas de poder / velocidad:** rayas radiales hacia el centro o paralelas, redibujadas en unos o doses; dan la
  sensación de fuerza sin mover nada.

### 2.7 Explosión de energía y «cuadros de impacto»

- **Cuadro de impacto:** uno o pocos cuadros en que la imagen se pasa a **blanco y negro duro o a colores invertidos**, o
  el trazo se vuelve mucho más agresivo. Las fuentes solo dicen «una fracción de segundo»; en la práctica **1–3 cuadros**.
- **Explosión dibujada:** un destello brillante que se expande y se apaga rápido, y luego el cuerpo de la explosión
  sostenido en doses o treses (un animador la hizo a 24 fps «casi todo en doses y treses»).
- **Pausa de golpe (hit stop):** en juegos de pelea los efectos se ajustan a la pequeña pausa del impacto: congelar 2–4
  cuadros justo en el golpe aumenta el peso.

---

## 3. Cómo se anima en 2D

### 3.1 Construir un rayo con una línea quebrada

**Desplazamiento del punto medio (recursivo):**

1. Se parte de la línea recta A–B.
2. Se toma el punto medio y se lo corre hacia un costado (perpendicular a la línea) una cantidad al azar.
3. Quedan dos tramos; a cada uno se le hace lo mismo, pero con **la mitad** de desplazamiento.
4. Se repite 4–6 veces (16–64 tramos). Al reducir a la mitad en cada nivel aparece el aspecto fractal: quiebres grandes
   y, dentro de ellos, quiebres chicos.

**Variante del tutorial de Tuts+ (rayos de juego):** un punto de quiebre cada ~4 unidades de largo, cada uno corrido
hasta ±80 unidades, pero **suavizado** (cada desplazamiento se acerca al anterior) para que no quede ruido puro; y el
desplazamiento se va a cero en el último 5 % para que el rayo **llegue exactamente** al destino.

**Ramas:**

- Tuts+: **3 a 5 ramas** que nacen en puntos al azar del tronco, a **±30°** alternando de lado, con el largo que le
  queda al tronco desde ese punto.
- Reglas de la física para elegir: las ramas apuntan hacia donde va el rayo; cada rama es **más fina y más tenue** que su
  madre (**(práctica)**: 50–60 % del grosor y 60–70 % del brillo); casi ninguna llega; las ramas pueden tener sub-ramas
  (1–2 niveles alcanza para un rayo; 4–6 niveles para una figura de Lichtenberg).
- Un rayo que **crece** (el líder bajando) no se puede dibujar entero y luego revelar al azar: hay que hacerlo crecer
  por la punta, tramo a tramo, y decidir las ramas mientras crece.

### 3.2 Redibujar cada cuadro o mantener

- **Arco continuo:** forma nueva cada cuadro (en unos), extremos fijos.
- **Rayo con varios golpes:** el **tronco se mantiene** (es el mismo canal, como en la realidad) y lo que cambia entre
  golpes es el brillo y las ramas (que desaparecen después del primero). Si el tronco cambiara de forma en cada golpe
  parecería otro rayo, no un parpadeo.
- **Mezcla:** el tronco se queda 2–3 cuadros y solo los quiebres chicos cambian en cada cuadro.

### 3.3 Parpadeo

- Patrón realista: **brillante (1–2) – oscuro (1) – brillante (1) – tenue (1) – brillante (1) – se apaga**.
- Los cuadros oscuros pueden ser **vacíos de verdad**: es justo lo que recomienda el animador tradicional.

### 3.4 El brillo como bandas apiladas (estilo plano)

Sin desenfoque: el «resplandor» se dibuja con la misma línea varias veces, de la más gruesa a la más fina:

| Banda | Grosor relativo | Color (ejemplo eléctrico azul) |
|---|---|---|
| Halo exterior | 6–8 × | azul-violeta oscuro, a veces transparente |
| Borde | 3–4 × | azul |
| Interior | 2 × | celeste |
| Núcleo | 1 × | blanco puro |

- En las uniones, el blanco del núcleo tapa todo: las juntas no se «queman» de más (lo que en juego se arregla con
  fusión «máximo» en vez de «suma»).
- Las ramas finas pueden quedarse **sin núcleo blanco** (solo celeste y borde): así se leen más tenues sin cambiar la
  opacidad.

### 3.5 Destellos y cuadros de impacto

- Un cuadro (o dos) en que **toda la escena** se aclara o se invierte al llegar el golpe del rayo: es el rayo
  **iluminando la escena**, una consecuencia que se ve.
- **Cuidado (seguridad):** las pautas de accesibilidad (WCAG) piden **no más de 3 destellos en cualquier segundo**, y
  son más estrictas con los destellos **rojo saturado**. Un rayo con 4 golpes a pantalla completa en medio segundo pasa
  ese límite: limitar los destellos de pantalla entera a **3 por segundo** y hacer el resto del parpadeo solo en el
  rayo, no en toda la imagen.

### 3.6 Cuadros de barrido (smear)

- Un solo cuadro con la forma estirada o repetida que muestra un movimiento demasiado rápido para leerse en doses. Regla:
  **1–2 cuadros como máximo**, y después una pose clara. Para energía: el frente del rayo al salir, el orbe al ser
  lanzado, la onda en su primer cuadro.

### 3.7 Curvas para cargar y soltar

- Carga: **lenta al principio, cada vez más rápida** (y cada vez más brillo y temblor).
- Suelta: instantánea (de un cuadro al siguiente).
- Onda, explosión, chispas: **salen rápido y frenan**.
- Apagado: más lento que la suelta: la energía no desaparece de golpe, se gasta.

### 3.8 Cómo se apaga (el final de la historia)

- **Rayo:** se adelgaza (primero se va el halo, después el borde, al final queda el hilo blanco), y el hilo se **rompe en
  pedazos** que se apagan uno por uno. Las ramas se van antes que el tronco.
- **Arco:** el arco se corta en el medio y cada mitad se encoge hacia su punto, con una chispita en cada extremo.
- **Energía:** se encoge a un punto que da un último destello y se convierte en **chispitas** que flotan y se apagan; o
  se desarma en pedazos que se disipan.
- **Tuts+:** en su demo, un rayo pierde 3 % de opacidad por actualización y se apaga en ~30 actualizaciones (~0,5 s a
  60 por segundo). En estilo plano no conviene bajar la opacidad: mejor **quitar bandas** y **cortar el trazo**.

### 3.9 Qué lo hace ver falso

- **Ruido sin estructura:** quiebres todos del mismo tamaño (falta la jerarquía grande/chico del punto medio).
- **Movimiento demasiado suave:** la electricidad interpolada o en doses parece goma. Va en unos.
- **Todo igual de brillante:** ramas tan gruesas y brillantes como el tronco.
- **Ramas para atrás** o en ángulos parejos (todas a 45°).
- **Sin causa ni consecuencia:** un rayo que aparece de la nada y no ilumina ni marca nada.
- **Desaparecer de golpe** sin adelgazar ni romperse.
- **Parpadeo cambiando el camino:** cada golpe con otra forma = parecen rayos distintos.
- **Bucles que se notan:** un arco que se repite cada 12 cuadros; mejor bucles largos (2–4 s) o forma nueva siempre.
- **Colores sin centro blanco:** sin el blanco no se siente caliente.

---

## 4. Usos en motion graphics

| Uso | Qué es | Duración típica **(práctica)** | Bucle o una vez |
|---|---|---|---|
| Transición «flash» | Un rayo cruza la pantalla, destello blanco de 1–2 cuadros, en el destello se cambia de plano | 0,5–1 s | Una vez |
| Barrido crepitante | Una línea eléctrica recorre la pantalla y detrás aparece el plano nuevo | 0,6–1,2 s | Una vez |
| Revelado de texto o logo | La corriente recorre el contorno de las letras, las letras se encienden con un parpadeo y quedan con un chisporroteo leve | 1,5–3 s (+ bucle de cola) | Una vez + bucle |
| Intro de título con energía | Carga → explosión → título | 2–4 s | Una vez |
| Bordes y marcos eléctricos | Arcos que corren por el borde de la pantalla o de una caja | Bucle de 2–4 s | Bucle |
| Power-up para gaming | Aura + líneas de poder + destello al terminar | 1–3 s | Una vez o bucle |
| Destellos y ondas al ritmo | Un golpe de energía en cada golpe de la música | 0,25–0,5 s por golpe | Una vez (repetida) |
| Overlays | Rayos y chispas sueltos para poner encima del video | 1–5 s | Bucle o una vez |

- **Capas:** los efectos de luz van en modo **Suma (add) o Trama (screen)** sobre el video, o con canal alfa. En plano, el
  halo oscuro (azul-violeta) queda mejor con alfa que con suma (en suma, el oscuro desaparece).
- **16:9 y 9:16:** el rayo vertical es natural en 9:16; en 16:9 conviene diagonal o de lado a lado. Los bordes y marcos
  tienen que rehacerse por formato, no estirarse. Dejar libre la zona de los botones en TikTok/Instagram (abajo y a la
  derecha).
- Los paquetes que venden las tiendas de motion graphics (solo mirados para saber QUÉ existe) se agrupan así: rayos
  horizontales y verticales, transiciones eléctricas, rayos dibujados a mano estilo cómic, chispas, «ondas de energía»,
  estelas, ráfagas, ondas expansivas en varios colores, cargas de energía, todo con canal alfa.

---

## 5. Catálogo propuesto (lo que un creador querría)

Duraciones a 24 fps. Cada uno con su historia (causa → acción → consecuencia → se apaga).

### Electricidad (en unos)

| # | Efecto | Historia | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|---|
| 1 | **Rayo del cielo** | Líder baja ramificándose → conecta → golpe → 2–3 parpadeos → luz que sigue → se rompe | 0,6–0,9 s | Una vez | Ramas tenues que se cortan, tronco igual en cada golpe, destello sobre la escena |
| 2 | **Rayo que cae en un punto** | Hilito sube del objeto → rayo cae ahí → chispas y marca quemada → humito | 1–1,5 s | Una vez | La causa visible (hilito) y la consecuencia (marca) |
| 3 | **Rayo horizontal / entre nubes** | Recorre de lado ramificándose, parpadea | 0,6–1 s | Una vez | Ramas en la dirección de avance |
| 4 | **Arco entre dos puntos** | Chispa de encendido → arco que serpentea → se corta | 1–3 s (cuerpo en bucle) | Bucle con entrada/salida | Extremos clavados, quiebres grandes estables y chicos nerviosos |
| 5 | **Escalera de Jacob** | Nace abajo → sube → se estira → se rompe → renace | 1–2 s por ciclo | Bucle | La historia completa en cada ciclo |
| 6 | **Bola de plasma** | Filamentos que vagan → todos corren a un punto (el «dedo») → se sueltan | 2–4 s | Bucle | Filamentos que suben y responden a algo |
| 7 | **Serpentinas de bobina** | Salen de una punta, se retuercen, duran poco | 2–4 s | Bucle | Muchas cortas y pocas largas |
| 8 | **Chispa estática** | Dos puntos se acercan → chispa de 1–2 cuadros → chispitas | 0,3–0,5 s | Una vez | Cortísima y nítida |
| 9 | **Cortocircuito** | Destello en un cable → lluvia de chispas que caen, rebotan y se enfrían de blanco a rojo → humo | 1–2 s | Una vez | Chispas balísticas que cambian de color |
| 10 | **Soldadura** | Punto blanco-azul cegador que parpadea + chispas continuas | 2–4 s | Bucle | El punto ilumina alrededor; las chispas se enfrían |
| 11 | **Figura de Lichtenberg** | Helecho que crece desde un punto sobre una superficie → brilla → se apaga dejando la marca | 1–2 s | Una vez | Muchísimas ramas finas (densa), crecimiento por las puntas |
| 12 | **Electricidad recorriendo un contorno** | La corriente corre por el borde de texto/logo/caja → al cerrar, todo se enciende | 1,5–3 s | Una vez + bucle de chisporroteo | Velocidad pareja, chispa en la punta que avanza |
| 13 | **Marco eléctrico** | Arcos cortos que corren por los cuatro bordes | 2–4 s | Bucle | Sin repetición visible; rehecho para 16:9 y 9:16 |
| 14 | **Corona / fuego de San Telmo** | Resplandor violeta en las puntas de un objeto, que titila y zumba | 2–4 s | Bucle (en doses) | Solo en puntas, nunca en lo liso |
| 15 | **Aura eléctrica** | Pequeños arcos que saltan sobre la silueta de algo | 2–3 s | Bucle | Arcos cortos con extremos sobre el borde |
| 16 | **Transición relámpago** | Rayo cruza → destello blanco 1–2 cuadros → plano nuevo → restos de chispas | 0,5–1 s | Una vez | El corte escondido en el destello |

### Energía (núcleo en unos, cuerpo en doses)

| # | Efecto | Historia | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|---|
| 17 | **Carga** | Partículas que convergen → brillo creciente → encoge → ¡suelta! | 1–2 s | Una vez | Curva que acelera, el encogimiento antes de soltar |
| 18 | **Orbe de energía** | Nace de una chispa → crece → flota latiendo → colapsa en chispitas | 2–4 s (cuerpo en bucle) | Bucle con entrada/salida | Núcleo que late, vetas que giran, borde que titila |
| 19 | **Rayo de energía (beam)** | Carga → disparo con barrido → rayo sostenido con borde que tiembla → impacto → se adelgaza | 2–4 s | Una vez | Centro blanco + cáscara, hebras en espiral, tapa que estalla |
| 20 | **Onda expansiva** | Destello → anillo que sale rápido y frena → 2.º anillo más débil → se disuelve | 0,4–0,7 s | Una vez | Curva que frena, grosor que baja a cero |
| 21 | **Explosión de energía** | Cuadro de impacto → destello → bola que crece en doses → anillos → chispitas que flotan | 1–1,5 s | Una vez | 1–3 cuadros de impacto y pausa de golpe |
| 22 | **Aura de poder** | Lenguas que nacen abajo, suben y se cortan arriba + chispas que suben | 2–3 s | Bucle | Ritmo parejo, desprendimientos arriba |
| 23 | **Power-up** | Líneas de poder hacia el centro → aura que se enciende → destello final | 1,5–2,5 s | Una vez | Crescendo claro, remate con brillo |
| 24 | **Estela de energía** | Un punto que viaja deja una banda que se afina y se corta | 0,5–1,5 s | Una vez | Se rompe en pedazos detrás |
| 25 | **Círculo mágico** | Se dibuja → anillos y signos → gira y late → se rompe o se encoge | 2–4 s | Una vez (cuerpo en bucle) | Que se dibuje, no que aparezca |
| 26 | **Destello (glint)** | Estrella de 4 puntas que crece y se encoge | 0,2–0,3 s | Una vez | Remate de logos y textos |
| 27 | **Chispitas que flotan** | Puntos que suben titilando y se apagan | 1–3 s | Bucle | El final natural de cualquier energía |
| 28 | **Láser** | Punto → línea recta que se extiende en 1–2 cuadros → quema → se corta | 0,5–1 s | Una vez | Recto y estable, todo lo contrario al rayo |
| 29 | **Golpe al ritmo** | Mini onda + destello en el centro, sincronizable con la música | 0,25–0,5 s | Una vez | Corto para que quepa entre golpes; máx. 3 destellos de pantalla por segundo |
| 30 | **Cortina de aurora** | Cortina verde con borde rojizo que ondula lenta y de pronto se ondula rápido | 4–8 s | Bucle (en doses) | Verde abajo, rojo arriba; ondas que recorren la tela |

---

## Fuentes

Leídas (WebFetch):

- https://www.weather.gov/safety/lightning-science-dart-leaders — líderes dardo, 2–3 golpes siguientes, parpadeo, sin ramas.
- https://en.wikipedia.org/wiki/Lightning — velocidad del golpe, temperatura, mediana de 0,52 s, 3–4 golpes, color blanco-azulado (leída solo la primera parte).
- https://en.wikipedia.org/wiki/Lichtenberg_figure — formación, positivas y negativas, marcas en la piel.
- https://code.tutsplus.com/so-erzeugen-sie-schockierend-gute-2d-blitzeffekte--gamedev-2681t — algoritmo de rayo 2D, ramas, brillo, apagado, texto eléctrico.
- https://www.vfxapprentice.com/blog/the-soul-of-effects-what-is-timing-in-vfx — impulso y ritmo, anticipación, clímax, caída, regla de los 60 por minuto.
- https://d34kmbgkaszffl.cloudfront.net/blog/breaking-down-a-stylized-energy-beam-vfx — capas de un rayo de energía (núcleo, tapa, envoltura, impacto, partículas).

Solo por el resumen del buscador (WebSearch):

- https://www.weather.gov/mlb/what_is_lightning — saltos de ~50 m, ~1 µs, pausas de ~50 µs, golpe en menos de 100 µs.
- https://noaa.gov/node/10764 — récord de 47 golpes.
- https://link.springer.com/article/10.1007/s00703-019-00702-8 — saltos medidos con video rápido; ramas.
- https://www.aldis.at/en/lightning-statistics/subsequent-strokes/ — intervalo entre golpes de pocos ms a varios cientos.
- https://nssl.noaa.gov/education/svrwx101/lightning/detection/ — parpadeo por varios golpes.
- https://doaj.org/article/967b980b98544db3a418afd4e9090e67 — luz visible vs. infrarroja entre golpes (hasta ~1 s).
- https://www.bohrium.com/scholar/rl6617876/N._Kitagawa — luz continua de 40–500 ms.
- https://zendy.io/title/10.1002/2015jd023519 — las ramas más brillantes y bajas atraen la conexión.
- https://news.agu.org/press-release/new-video-captures-lightnings-final-jump — conexión 67 m abajo de la punta.
- https://www.arxiv.org/pdf/1004.1021 — dimensión fractal (rayo ~1,2; Lichtenberg ~1,8).
- https://www.mdpi.com/2504-3110/10/7/497 — Lichtenberg en madera, dimensión 1,5–1,8.
- https://soyerdev.itch.io/gml-draw-thunder-a-recursive-function-in-gamemaker — punto medio recursivo, la mitad por nivel.
- https://forums.unrealengine.com/t/wip-procedural-lightning/9528 — rayo que crece y se ramifica.
- https://ucscphysicsdemo.sites.ucsc.edu/?p=668 y https://physicslabs.colorado.edu/demos/electricity-and-magnetism/electromagnetic-induction/transformers/jacobs-ladder/ — escalera de Jacob.
- https://en.wikipedia.org/wiki/Plasma_globe — bola de plasma.
- https://en.wikipedia.org/wiki/Leader_(spark) — serpentinas y líderes de bobina de Tesla.
- https://pupman.com/listarchives/2009/Feb/msg00134.html — serpentinas de bobina (foro de aficionados).
- https://en.wikipedia.org/wiki/Spark_(fire) — color de las chispas.
- https://cfp.berkeley.edu/research/temperature-motion-tracking-of-metal-sparks — chispas se calientan, revientan y se enfrían.
- https://www.ispatguru.com/spark-testing-of-steels/ — chispas según el acero.
- https://springerlink.bibliotecabuap.elogim.com/article/10.1007/s40194-016-0372-2 — temperatura del arco de soldadura.
- https://www.swpc.noaa.gov/sites/default/files/images/u2/Aurora.pdf y https://www.spaceweatherlive.com/en/help/the-forms-of-aurora.html — colores y movimiento de la aurora.
- https://pass.lawrencehallofscience.org/explanation-of-the-aurorae-in-the-atmosphere/ — 0,7 s y 107 s del verde y el rojo.
- https://rr0.netlify.app/time/1/9/6/8/CondonReport/s6/c07/07 — rayo globular (informe Condon).
- https://www.nbcnews.com/news/amp/wbna54136506 — rayo globular medido (1,64 s).
- https://science.howstuffworks.com/nature/climate-weather/atmospheric/st-elmo-fire.htm — fuego de San Telmo.
- https://www.skillshare.com/en/classes/traditional-animation-how-to-animate-energy-and-lightning-effects/996095661 — rayo en unos, cuadros vacíos al apagarse.
- https://tips.clip-studio.com/es-es/articles/7688?org=1 — electricidad cuadro por cuadro a 12 fps.
- https://www.vfxapprentice.com/courses/fx-timing-principles — anticipación y cuadros de barrido.
- https://80.lv/articles/crafting-a-kamehameha-like-vfx-001agt/ — rayo inspirado en el kamehameha.
- https://blenderartists.org/t/anime-style-beam-attack-fx-tutorial/1172123 — núcleo blanco y cáscara.
- https://80.lv/articles/animating-guilty-gear-inspired-fighting-game-combo-in-maya/ — efectos ajustados a la pausa de golpe.
- https://knowyourmeme.com/memes/cultures/impact-frames — origen del término «cuadro de impacto».
- https://prolificstudio.co/blog/smear-frames/ — cuadros de barrido de 1–2 cuadros.
- https://backup.hollywoodcamerawork.com/explosion-smoke-fx-practice-animation.html — explosión en doses y treses.
- https://www.oreilly.com/library/view/elemental-magic/9780240811635/000_9781136137259_chapter7.html — Gilland: la magia inventa sus propias reglas.
- https://www.w3.org/WAI/WCAG21/Understanding/three-flashes.html — límite de 3 destellos por segundo.
- https://elements.envato.com/electric-transitions-XJRMNW7, https://elements.envato.com/electricity-elements-final-cut-pro-VRUJQEE, https://elements.envato.com/hand-drawn-energy-charges-after-effects-LG47MWP — solo para ver qué tipos de paquetes existen.
