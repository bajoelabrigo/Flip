# Cómo se anima el agua en 2D y en motion graphics — estudio para los líquidos propios de Flip

Para qué es: dejar por escrito los **principios** (no los dibujos de nadie) y una **lista de lo que existe** en el
mercado, para que el generador de líquidos propio (`vfx_liquid_gen.py`) haga piezas planas (color de cuerpo, zonas
gruesas más oscuras, zonas finas más claras, espuma blanca, brillos blancos; dibujo por dibujo, casi todo a dos
fotogramas por dibujo) que sirvan en YouTube, TikTok e Instagram.

Cómo leerlo: lo marcado con **(fuente)** sale de una página de la lista final; lo demás es práctica común del oficio
resumida con mis palabras, para tomarlo como punto de partida y medirlo en ventana.

---

## 1. Principios de la animación de agua en 2D

### 1.1 Simplificar la forma
- El agua real es un caos. El animador de efectos busca las **formaciones principales** (la lámina, el borde que se
  enrolla, las gotas) y las convierte en **formas gráficas simples** **(fuente: Gilland, *Elemental Magic*, citado por
  un blog de estudiante)**.
- **Bordes redondeados, nunca puntas duras** en la masa de agua: el agua tiene superficie tensa y redondea todo
  **(fuente: VFX Apprentice)**. Las puntas finas solo aparecen en las **colas** de las gotas y de los hilos, y siempre
  se **afinan** (se estrechan hasta cero), nunca se cortan de golpe.
- **Curvas en S**: una lámina o un chorro se ve vivo cuando su contorno alterna curvas a un lado y al otro. Una curva
  en C larga y pareja se ve tiesa.
- **Gesto antes que contorno**: primero se dibuja la dirección y la energía (líneas que apuntan hacia donde va el
  agua), después se limpia **(fuente: School of Motion)**.

### 1.2 El «principio de la onda» (overlap y follow-through)
- Una onda recorre la forma desde la base hacia la punta: la base se mueve primero, la punta llega después y sigue
  moviéndose cuando la base ya paró. Así se anima un chorro que se mece, el borde de una ola o una gota que cuelga.
- Las partes de un salpicón **no se mueven juntas**: se solapan en el tiempo. El borde bajo (la «falda») va más rápido
  que la columna principal y sirve de acento **(fuente: School of Motion)**. El atractivo de un salpicón está en ese
  desfase entre el golpe principal y los secundarios **(fuente: blog de estudiante sobre salpicones)**.

### 1.3 La historia de un salpicón: lámina → hilos → gotas
Howard Wimshurst lo divide en seis etapas **(fuente: Lester Banks)**, que coinciden con lo que ya aprobó Jorge
(causa → efecto → se apaga):
1. **Entrada rápida y con dirección**: rayas largas, casi como un borrón, en la dirección del golpe.
2. **Pierde impulso** y frena.
3. **Se rompe**: la lámina pierde cohesión, aparecen agujeros.
4. **Hilos y cuentas**: la lámina se vuelve tiras (ligamentos) con engrosamientos que serán gotas, y huecos grandes.
5. **Cae** por la gravedad; unas pocas gotas con más energía siguen arriba un rato más.
6. **Salpicones secundarios** donde cae el agua.

Más reglas de la misma familia:
- **Tamaño y duración dependen de cuánta agua se desplaza** **(fuente: Gilland vía blog)**: una gota chica = salpicón
  chico y corto; una piedra = corona alta y larga.
- **No llenar de secundarios**: demasiadas gotas y ondas secundarias «ensucian» la animación **(fuente: Gilland vía
  blog)**.
- **Perspectiva**: dibujar el plano del suelo y una elipse base para que la corona y las ondas se apoyen en algo
  **(fuente: Gilland y Quaife vía blog)**. Las ondas en un piso visto de costado son **elipses**, no círculos.

### 1.4 Tiempo (timing)
- **El tiempo vende el salpicón más que el dibujo** (Wimshurst, **fuente: Lester Banks**). El patrón:
  **sale rápido → cuelga arriba → cae más rápido**.
- Un salpicón de mano dura **alrededor de 1 segundo** **(fuente: School of Motion)**. Una gota de lluvia contra el
  piso: **2 a 5 fotogramas**, a menudo sin secundario **(fuente: búsqueda sobre lluvia; Toon Boom arma uno en 5
  dibujos)**.
- **A unos y a doses**: el arranque va **a unos** (un dibujo por fotograma, para que el golpe sea seco) y después pasa
  **a doses** (un dibujo cada dos fotogramas) **(fuente: School of Motion)**. A 24 o 30 fps eso es 12–15 dibujos por
  segundo en la parte lenta. Lo que ya hace nuestro generador está en línea con esto.
- **La gota en el aire**: sube, **cuelga** un momento, se pasa un poquito y cae más rápido **(fuente: School of
  Motion)**. Dos gotas desfasadas dibujan un arco más bonito que una sola.
- Cada pedazo pierde energía al viajar: arcos que se van achatando **(fuente: School of Motion)**.

### 1.5 Espaciado, pausas y «manchas» (smears)
- En la salida, mucha distancia entre dibujos (rápido); arriba, dibujos muy juntos (la pausa); al caer, se separan de
  nuevo.
- **Pausa no es congelar**: en la parte alta la forma sigue cambiando un poquito (se redondea, se estira) para no verse
  muerta.
- **Smear** (dibujo estirado): en los 1–2 fotogramas más rápidos la gota o el chorro se dibuja como una raya larga que
  cubre el recorrido. Sirve para que algo muy veloz no «salte».

### 1.6 Disolverse (dissipation)
- Los pedazos **se encogen, les crece una cola, se parten en gotas más chicas y desaparecen** **(fuente: School of
  Motion)**. Encoger **proporcionalmente** (sin deformarse raro) y partir en piezas cada vez menores.
- **Las burbujas y gotas se achican a medida que se alejan de la masa principal** y van en la misma dirección del
  flujo **(fuente: VFX Apprentice)**.
- Final típico: lento. Nunca cortar a cero de un fotograma a otro: o se encoge, o se hunde en el agua, o se apaga.

### 1.7 Squash y stretch de las gotas
- Gota que cae rápido: **estirada** en la dirección del movimiento (forma de lágrima con la cola hacia atrás).
- Gota que toca el piso: se **aplasta** en un disco y el disco se abre en corona o en una mancha.
- Gota quieta o lenta: **redonda**, con la masa abajo. Al limpiar, mover la masa para que se redondee arriba y luego
  abajo da sensación de peso **(fuente: School of Motion)**.
- El agua **no es miel**: tiene poca viscosidad, hace hilos finos y se mueve rápido. Si se estira lento y grueso se
  ve como aceite **(fuente: learnplayteach)**.

### 1.8 Cuántos dibujos
- Más dibujos da más suavidad, pero no resuelve todo; el doble fotograma ayuda a la sensación de golpe y velocidad
  **(fuente: 80.lv, efectos 2D estilizados)**.
- Lluvia: no hace falta animar cada gota; basta con **unas 4 hojas de lluvia distintas al azar en ciclo**, en varias
  capas de profundidad **(fuente: foro de Toon Boom)**. Un ciclo de ondas puede ser de unos 15 dibujos
  **(fuente: OpenGameArt)**.

---

## 2. Diseño de color del agua estilizada

### 2.1 Cuántos tonos
- El estilo cel/anime usa **bandas planas**: un color base, una sombra y a veces un brillo, sin degradados
  **(fuente: búsqueda sobre cel shading)**. Para nuestro estilo: **4–5 tonos** bastan:
  1. **Cuerpo** (color base).
  2. **Oscuro** para lo grueso o profundo.
  3. **Claro** para lo fino (bordes de lámina, colas, hilos).
  4. **Espuma blanca**.
  5. **Brillo blanco** (o casi blanco).

### 2.2 Dónde va cada tono
- Dos maneras de sombrear que se combinan **(fuente: newsletter de Nicco Knack)**: como un **objeto sólido** (lado
  de la luz y lado de sombra) o por **profundidad** (más oscuro donde hay más agua).
- En agua lenta, la sombra se puede **juntar hacia el centro** para sugerir profundidad **(misma fuente)**.
- **Brillos** donde pega la luz y **siguiendo la curva** del agua: una tira larga en el lado iluminado, o **brillos en
  V** que apuntan hacia donde corre (cascada, chorro) **(misma fuente)**.
- **Espuma**: líneas blancas «espumosas» que muestran movimiento e intensidad, marcan la base de una cascada o unen
  dos masas de agua; la espuma puede dejar una sombra suave abajo **(misma fuente)**. En agua tranquila, espuma
  **muy fina** en la orilla, no un borde grueso **(fuente: Unity, shaders de naturaleza)**. La espuma aparece donde
  el agua choca con algo **(fuente: búsqueda de agua cartoon)**.
- **Borde de luz** (rim): una línea clara en el borde contrario a la luz despega el agua del fondo; útil cuando el
  fondo es oscuro.

### 2.3 Transparente u opaco
- Mucha transparencia **hace que se vea falso** y complica todo **(fuentes: VFX Apprentice, foro de Roblox)**. En
  juegos el agua suele ser **opaca** y la profundidad se sugiere con color y sombras **(VFX Apprentice)**.
- Opaco para lo rápido y fuerte (chorros, ataques, cascadas); transparencia baja para agua lenta y suave
  **(fuente: Nicco Knack)**.
- **Pixar** simplificó el sombreado de sus personajes de agua porque los reflejos «correctos» distraían
  **(fuente: paper de Pixar sobre *Elemental*)**: menos es más también para nosotros.
- Para Flip: el **cuerpo opaco** con alfa limpio en el borde, y si se quiere ver el video detrás, que sea con la
  opacidad de la capa o un modo de fusión, no con un relleno semitransparente dibujado.

### 2.4 Estilo plano «liquid motion» vs. efectos de anime
| | Liquid motion / flat design | FX de anime / Disney |
|---|---|---|
| Línea | Casi nunca hay contorno | Contorno, a menudo de color o claro, que separa capas **(Nicco Knack)** |
| Tonos | 1–3, colores saturados, muchas veces no azules (marca, pintura) | 3–5, con espuma y brillo |
| Forma | Blobs redondos, morphing suave, interpolado | Dibujo por dibujo, con roturas y gotas |
| Tiempo | Curvas suaves, a unos (todo interpolado) | A unos y doses, con golpes y pausas |
| Uso | Transiciones, fondos, revelado de logos | Salpicones, chorros, olas con historia |

Los «blobs líquidos» planos se hacen en After Effects con trazados animados o capas de forma, o morphing de formas
más distorsión turbulenta **(fuentes: Lester Banks/Evan Abrams, PremiumBeat, Noble Desktop)**. Nuestra ventaja es
el término medio: la **historia y las roturas del FX de anime** con el **acabado plano y limpio del motion**.

---

## 3. Convenciones de los líquidos en motion graphics

- **Transiciones líquidas**: casi siempre son **mates** (una forma con alfa, o en blanco y negro) que tapan el plano A
  y destapan el B. En Premiere: los dos clips en pistas separadas, el mate encima, «Track Matte Key» con «Matte Alpha»;
  los dos clips tienen que **solaparse** todo lo que dura la transición **(fuente: foro de AEJuice)**. Con mates en
  blanco y negro se usa «Matte Luma» **(fuentes: Shotstack, Adobe)**.
- **Duración**: los paquetes de mates líquidos dicen **1 a 2 s** **(fuente: VideoHive, «Liquid Transitions»)**. Lo
  normal es que la pantalla quede **totalmente tapada a mitad** de la transición (ahí va el corte).
- **Revelados de logo líquidos**: **6 a 15 s**, con lugar para el logo y uno o dos textos **(fuentes: VideoBolt,
  Renderforest, MotionElements)**. Formatos: 16:9 (1920×1080), cuadrado y 4:5 (1080×1350) **(VideoBolt)**.
- **Formas y elementos líquidos sueltos** (gotas, salpicones, blobs) se venden con **fondo transparente** para poner
  encima del video **(fuente: Motion Array, pack de logos líquidos)**.
- **Superposiciones de lluvia**: se ponen encima en modo **Pantalla (Screen)**; si vienen con fondo negro, Pantalla o
  Sumar; bajar la opacidad o desenfocar un poco las hace creíbles **(fuentes: Lens Distortions, Free Visuals)**. Las
  gotas en un vidrio piden otro trato (desenfoque detrás y oscurecer con Multiplicar) **(fuente: misma búsqueda)**.
  **No abusar**: la lluvia de más se ve «sobreproducida» **(misma búsqueda)**.
- **En el corte o en el golpe de la música**: el salpicón o el blob que tapa la pantalla se coloca para que el momento
  de pantalla llena caiga **justo en el corte**, y el corte en un golpe del ritmo. Encaja con nuestras plantillas de
  ritmo.

---

## 4. Catálogo: qué efectos de agua quiere un creador

Duración = la típica en una pieza de Stock. «Ciclo» = se repite sin salto. Para todos: alfa limpio, 16:9 y 9:16.

### Gotas y pequeños
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Gota que cae | Una gota se estira al caer y revienta en el piso | 0,5–1 s | Una vez | Estirar al caer, aplastar al tocar, corona chica y una onda |
| Goteo (drip) | Gotas que se juntan en un borde y se sueltan | 1–3 s o ciclo | Ambos | La gota cuelga y engorda antes de caer; el hilo se afina y corta |
| Gotas que resbalan | Gotas en un vidrio que bajan zigzagueando y se juntan | 3–10 s | Ciclo | Movimiento a saltos (se frena, arranca), dejan un rastro |
| Gotas en la lente | Gotas quietas en la cámara | 5–10 s | Ciclo | Pocas, de tamaños variados, borde claro; casi quietas |
| Charco / onda | Ondas en elipses que se abren y se apagan | 1–2 s | Una vez o ciclo | Elipses en perspectiva, dos ondas desfasadas, se afinan al abrirse |

### Salpicones y agua lanzada
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Salpicón (corona) | Algo cae al agua y sube una corona | 0,8–1,5 s | Una vez | Las 6 etapas de Wimshurst; tamaño según el agua desplazada |
| Salpicón lateral | Un golpe de costado, abanico de agua | 0,6–1,2 s | Una vez | Dirección clara, smear en el arranque |
| Agua lanzada (balde, vaso) | Masa que sale, se abre en lámina, se rompe | 1–2 s | Una vez | Lámina → hilos → gotas, se nota la mano/el envase |
| Racimo de gotas | Un estallido de gotas sueltas | 0,5–1 s | Una vez | Tamaños variados, arcos distintos, pocas grandes |
| Salpicón al golpe | Un salpicón corto para marcar un ritmo | 0,3–0,6 s | Una vez | Entrada a unos, muy seca, se va rápido |

### Chorros y corrientes
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Chorro de manguera | Un chorro que sale, se abre y cae en arco | 2–5 s o ciclo | Ambos | La punta se rompe en gotas; el cuerpo ondula (principio de onda) |
| Vertido (pour) | Líquido que cae de un envase y llena algo | 1,5–4 s | Una vez | El hilo se adelgaza al caer; espuma donde golpea |
| Fuente | Chorro vertical que sube y cae en paraguas | ciclo 1–2 s | Ciclo | Cima que se abre en gotas, espuma abajo |
| Géiser | Columna que explota hacia arriba | 2–4 s | Una vez | Anticipación (burbujeo), salida rápida, cuelga, cae |
| Cascada | Lámina que cae con espuma abajo | ciclo 1–2 s | Ciclo | Brillos en V, espuma en la base, niebla |
| Río / corriente | Agua que fluye de costado | ciclo 2–4 s | Ciclo | Ondas que muestran la dirección; bajar el ritmo en lo profundo |

### Olas y superficies
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Ola tranquila | Superficie que sube y baja | ciclo 2–4 s | Ciclo | Movimiento lento, espuma muy fina |
| Mar picado | Olas que chocan | ciclo 2–3 s | Ciclo | Varias capas a distintas velocidades |
| Ola que rompe | La cresta se enrolla y rompe en espuma | 1,5–3 s | Una vez | Cresta que se adelanta a la base, espuma que explota |
| Remolino | Agua que gira hacia un centro | ciclo 1–2 s o una vez | Ambos | Espiral que se acelera al centro (el «vórtice» de VFX Apprentice) |

### Lluvia y aire
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Lluvia suave | Rayas finas y pocas | ciclo 1–2 s | Ciclo | 3 capas de profundidad, rayas inclinadas |
| Lluvia fuerte | Mucha lluvia, salpicones en el piso | ciclo 1–2 s | Ciclo | Salpicones de 2–5 fotogramas al azar |
| Lluvia en el vidrio | Gotas que caen y resbalan | ciclo 5–10 s | Ciclo | Mezcla de gotas quietas y algunas que bajan |
| Vapor / niebla | Humo blanco que sube | ciclo 2–4 s | Ciclo | (Es más de la familia humo) |

### Bajo el agua
| Efecto | Qué es | Duración | Tipo | Qué lo hace bueno |
|---|---|---|---|---|
| Burbujas | Burbujas que suben y se mecen | ciclo 2–4 s | Ciclo | Tamaños variados, las chicas más rápidas, zigzag suave |
| Luz bajo el agua | Rayos y la red de luz del fondo (cáusticas) | ciclo 3–5 s | Ciclo | La luz viene de arriba; cáusticas suaves **(learnplayteach, Adobe Community)** |
| Superficie desde abajo | La superficie vista desde adentro | ciclo 3 s | Ciclo | Brillos que se mueven |

### Transiciones y revelados (ver la sección 5)
Ola que barre, salpicón que tapa, goteo que baja, blob que se transforma, chorro que cruza, llenado, burbujas,
tinta en el agua, revelado de texto, marco de agua.

### Hielo (familia vecina)
Escarcha que crece en el borde, cubos que caen y salpican, gotas de condensación. Sirve para anuncios de bebidas.

---

## 5. Cómo se usa el agua en motion graphics, caso por caso

Para cada uso: cómo se ve, duración, ciclo o una vez, cómo se pone en capas y qué lo hace bueno.
«Mate» = una forma que decide qué se ve (alfa: lo transparente no se ve; luma: lo negro no se ve).

### 5a. Texto
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Texto revelado por líquido | Una ola o una mancha pasa y deja el texto detrás | 1–2 s | Una vez | El líquido como mate del texto, o el líquido encima tapando la entrada del texto | El texto aparece **cuando** el líquido pasa, no antes |
| Texto lleno de agua | Las letras se llenan desde abajo con una superficie que ondula | 2–4 s (llenado) y luego ciclo | Una vez + ciclo | Una capa de agua con ondas, recortada por la forma del texto (mate de alfa del texto). En AE se hace con Wave Warp **(Noble Desktop, Junoschool)** | La superficie sigue ondulando quieta; un brillo arriba; burbujas chicas |
| Ola dentro de las letras | Solo la ola que corre por dentro | ciclo 2–3 s | Ciclo | Igual que arriba | Que no se vea el corte del ciclo |
| Texto que gotea / se derrite | De la base de las letras cuelgan gotas que caen | 2–4 s | Una vez o ciclo | Gotas como capa aparte pegada al borde de abajo del texto | Las gotas salen de donde hay más «peso», no de todas las letras igual |
| Texto que salpica | Las letras caen y salpican al llegar | 1–2 s | Una vez | Salpicón encima, sincronizado con el golpe de cada letra | Un salpicón por letra o palabra, desfasados |
| Letras golpeadas por gotas | Gotas que caen sobre el texto y salpican | 2–4 s | Una vez o ciclo | Gotas y salpicones encima; el texto se mueve un poquito al golpe | Cada golpe hace algo (la letra se hunde un pelo) |
| Texto que sale del agua | El texto sube desde una superficie y chorrea | 2–3 s | Una vez | Superficie abajo como mate (tapa lo de abajo), chorreo encima del texto | Que el agua resbale por las letras al salir |

### 5b. Video (metraje)
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Barrido de agua | Una ola cruza y debajo aparece el clip siguiente | 1–1,5 s | Una vez | Mate de alfa o luma; los dos clips solapados **(AEJuice, Shotstack)** | Pantalla llena justo en el corte; borde con espuma |
| Salpicón en el corte | Un salpicón grande encima del corte, sin tapar todo | 0,5–1 s | Una vez | Superposición con alfa | Que tape lo justo para esconder el salto |
| Marco de agua | Borde de agua que ondula alrededor del video | ciclo 2–4 s | Ciclo | Capa con alfa encima; el centro vacío | Que no tape lo importante; más en vertical (zona segura de TikTok) |
| Lluvia encima | Lluvia sobre el video | ciclo | Ciclo | Modo Pantalla u opacidad baja **(Lens Distortions)** | Poca y en capas; un poco de desenfoque |
| Gotas en la lente | Gotas sobre la cámara | ciclo 5–10 s | Ciclo | Con alfa; idealmente desenfoque del video detrás de cada gota | Pocas y de tamaños distintos |
| Aspecto bajo el agua | Tinte azul, ondulación, luz que baila, burbujas | ciclo | Ciclo | Capa de ajuste (tinte + ondulación) + cáusticas en Pantalla + burbujas con alfa | Movimiento lento; luz desde arriba |
| Video dentro del líquido | El video se ve solo dentro de un chorro, una gota o una ola | 1–3 s | Una vez | El líquido como mate de alfa del video; brillos y espuma encima | Que el borde siga teniendo espuma/brillo, si no se ve recortado |

### 5c. Transiciones
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Ola que barre | Una ola cruza la pantalla | 1–1,5 s | Una vez | Mate (pantalla tapada a la mitad) | Cresta con espuma, gotas que se adelantan |
| Salpicón que cubre | Un salpicón crece hasta tapar todo y se abre | 0,8–1,2 s | Una vez | Mate | Entrada rápida, pausa corta tapada, salida que se rompe en gotas |
| Goteo hacia abajo | Pintura/agua que chorrea desde arriba y tapa | 1–1,5 s | Una vez | Mate | Chorros de largos distintos, el último más lento |
| Blob que se transforma | Manchas redondas que crecen, se unen y tapan | 1–1,5 s | Una vez | Mate | Uniones suaves (morphing), colores de marca |
| Chorro que cruza | Un chorro grueso atraviesa la pantalla y deja el clip nuevo | 0,8–1,5 s | Una vez | Mate + gotas encima | El chorro viene **de algún lado** (borde) y se rompe al final |
| Llenado (pour-fill) | La pantalla se llena de líquido desde abajo | 1–2 s | Una vez | Mate con superficie ondulada | La superficie sube con ondas y burbujas |
| Burbujas | Burbujas que suben y se juntan hasta tapar | 1–1,5 s | Una vez | Mate | Muchas chicas más unas grandes que tapan |
| Tinta en el agua | Una nube de tinta que se expande | 1–2 s | Una vez | Mate luma (en blanco y negro) **(Adobe, Videezy)** | Se expande lento con bordes que se enrulan; truco de Adobe: el clip saliente en blanco y negro para que el color «se pinte» |

Regla común: **la parte más tapada en el medio, sobre el corte y en el golpe de la música**. Los paquetes del mercado
traen además barridos de pintura, remolinos y aperturas circulares **(VideoHive «Fluid Transitions»)**.

### 5d. Logos, intros y cierres
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Logo formado por agua | Líquido que corre, se junta y queda con la forma del logo | 5–8 s | Una vez | El logo como mate del líquido; al final el logo real aparece encima | El agua «se convierte» en el logo con un brillo final |
| Logo por gota | Cae una gota, revienta y aparece el logo **(Motion Array)** | 4–7 s | Una vez | Salpicón encima del logo | El logo sale justo en el estallido |
| Logo en remolino | Un remolino que se transforma en el logo **(VideoHive)** | 6–10 s | Una vez | Igual | Giro que se frena al formar el logo |
| Logo salpicado | El logo cae en agua o lo golpea un salpicón | 3–6 s | Una vez | Salpicón encima, ondas abajo | Un golpe, no varios |
| Cierre | El logo se derrite o se va por un goteo | 3–5 s | Una vez | Igual, al revés | Final limpio, termina en vacío |

Los del mercado duran **6–15 s** y vienen en 16:9, cuadrado y 4:5 **(VideoBolt, Renderforest, MotionElements)**.

### 5e. Tercios, títulos, UI, anuncios y redes
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Tercio inferior líquido | La caja entra como una ola o blob y el nombre aparece encima | 1 s entrada + quieto + 1 s salida | Una vez (con tramo quieto) | Caja líquida con alfa; texto encima | En el tramo quieto, una ondulación muy suave, no quieto muerto |
| Botón / suscríbete con agua | Un botón que se llena o salpica al apretarse | 1–2 s | Una vez | Alfa | Salpicón chico en el «clic» |
| Vertido de bebida | Líquido que cae al vaso y lo llena | 2–4 s | Una vez | Alfa, detrás y delante del producto | Espuma donde pega, burbujas que suben **(Runway: vertidos, gas, hielo, corona)** |
| Salpicón alrededor del producto | Un anillo de agua que gira alrededor de una lata o botella | 1–3 s | Una vez | **Dos capas**: la parte de atrás detrás del producto y la de adelante delante | Que se note qué parte pasa por delante |
| Gotas de condensación | Gotas en una lata fría, alguna resbala | ciclo 4–8 s | Ciclo | Alfa encima del producto | Es el detalle de «antojo» de los anuncios de bebida **(Runway, Fiverr)** |
| Formato 9:16 | Todo lo anterior armado en vertical | — | — | — | Lo importante en el centro; el agua entra de abajo o de los lados (arriba y abajo los tapa la interfaz de la red). Los anuncios verticales de bebidas usan salpicones rápidos con giros **(Contra)** |
| Salpicones al ritmo | Salpicones cortos en cada golpe de la música | 0,3–0,6 s cada uno | Una vez (varios) | Alfa | Varias versiones para no repetir el mismo; encaja con «Ritmo» de las plantillas de Flip |

### 5f. Chorros (como elemento que lleva o revela cosas)
| Uso | Cómo se ve | Duración | Tipo | Capas | Qué lo hace bueno |
|---|---|---|---|---|---|
| Chorro de manguera | Sale de un borde, cruza y cae | 2–4 s | Una vez o ciclo | Alfa | La causa se ve (sale de algo), la punta se rompe, al cortar el último tramo cae solo |
| Chorro que trae un texto | El chorro llega y donde pega aparece el título | 1,5–3 s | Una vez | Chorro encima; salpicón donde pega; texto aparece en el golpe | Golpe → salpicón → texto, en ese orden |
| Chorro que limpia/revela | El chorro barre la pantalla y deja ver otra imagen debajo | 1–2 s | Una vez | Mate con la forma del rastro mojado | El rastro queda, como pared lavada |
| Vertido que llena una forma | Cae líquido y llena un logo o una caja | 2–4 s | Una vez | La forma como mate | La superficie sube con ondas |
| Fuente | Chorro vertical en ciclo, de fondo | ciclo 1–2 s | Ciclo | Alfa | Ciclo sin salto |

---

## 6. Errores comunes que hacen que el agua 2D se vea falsa
1. **Muy espesa**: se estira lenta y gruesa → parece miel o aceite **(learnplayteach)**.
2. **Todo se mueve junto**: sin desfase entre partes no hay vida **(School of Motion)**.
3. **Sin pausa arriba**: subir y caer al mismo ritmo se ve mecánico **(Wimshurst)**.
4. **Gotas que aparecen o desaparecen de golpe**: tienen que salir de la masa y encogerse al final (regla de Jorge: nada
   aparece de la nada).
5. **Demasiados secundarios**: gotitas y ondas por todos lados ensucian **(Gilland)**.
6. **Puntas duras en la masa** o colas cortadas: el agua redondea; solo las colas se afinan **(VFX Apprentice)**.
7. **Todas las gotas iguales**: tamaños variados dan profundidad **(VFX Apprentice)**.
8. **Movimiento sin motivo**: el agua siempre va hacia abajo o hacia donde la empujan **(VFX Apprentice)**.
9. **Demasiada transparencia** o reflejos de más **(VFX Apprentice, Roblox, Pixar)**.
10. **Ondas redondas en un piso visto de costado**: tienen que ser elipses **(Gilland y Quaife)**.
11. **Luz que no viene de ningún lado**: los brillos de todas las piezas, del mismo lado.
12. **Ciclos con salto o repetidos a la vista**: variar posiciones y tiempos al azar **(Framer, foro de Toon Boom)**.
13. **Lluvia de más** encima del video **(búsqueda de lluvia)**.
14. **Tamaño que no coincide con la causa**: una gota chica no levanta una corona enorme **(Gilland)**.

---

## 7. Qué tomar para el generador de Flip (resumen)
- Cada pieza con historia: **causa visible → golpe a unos → pausa → caída más rápida → secundarios pocos → encoger y
  apagarse**.
- Tonos: cuerpo, oscuro en lo grueso, claro en lo fino, espuma blanca en choques y uniones, brillos blancos siguiendo
  la curva, todos del mismo lado. Cuerpo opaco.
- Una vez a unos, el resto a doses. Salpicones de ~1 s; transiciones de 1–1,5 s con la pantalla tapada a mitad;
  logos de 5–8 s.
- Cada transición con su **mate** (alfa) más una capa de **espuma y brillos** encima; cada efecto en 16:9 y 9:16.
- Para usos con video dentro del líquido, dar también el mate solo.

---

## Fuentes
(Algunas se leyeron enteras y otras solo por el resumen del buscador; las de Gilland son citas de segunda mano.)

- https://www.schoolofmotion.com/blog/photoshop-animation-splash
- https://lesterbanks.com/?p=50062 (Howard Wimshurst)
- https://le289293.blogspot.com/2020/12/fx-blog-water-splash.html (blog que cita *Elemental Magic* de Gilland)
- https://www.oreilly.com/library/view/elemental-magic/9780240811635/000_9781136137259_chapter4.html
- https://www.awn.com/animationworld/animated-scene-elemental-magic-classical-art-hand-drawn-effects-animation
- https://www.vfxapprentice.com/blog/how-to-draw-stylized-water
- https://www.vfxapprentice.com/blog/everything-know-about-water-fx
- https://niccoknack.kit.com/posts/niccoknack-newsletter-issue-20
- https://80.lv/articles/stylized-animated-2d-effects-tips-and-tricks
- https://learnplayteach.pages.dev/posts/content/animating-liquid-making-water-look-real-ish
- https://community.adobe.com/t5/after-effects/tips-on-making-fluid-looping-2d-water/m-p/11226991
- https://devforum.roblox.com/t/feedback-stylized-animated-water/2580001
- https://graphics.pixar.com/library/ElementalWater/paper.pdf
- https://blog.unity.com/engine-platform/nature-shaders-with-shader-graph-in-2022-lts
- https://morphic.com/resources/how-to/anime-color-palettes
- https://forums.toonboom.com/t/animating-rain-looping-backgrounds/5113
- https://docs.toonboom.com/help/toon-boom-studio/Content/TBS/User_Guide/016_Effects/002_H2_Forces_of_Nature.html
- https://opengameart.org/content/seamless-animated-raindrop-ripples-texture
- https://www.framer.com/marketplace/components/water-impact/
- https://lesterbanks.com/?p=29601 (blobs líquidos, Evan Abrams)
- https://www.premiumbeat.com/blog/adobe-after-effects-video-tutorial-flying-liquid-blobs
- https://blog.nobledesktop.com/learn/after-effects/liquid-animation
- https://www.nobledesktop.com/learn/after-effects/liquid-fill-effect-after-effects
- https://junoschool.pages.dev/article/liquid-fill-animation-after-effects-wave-warp/
- https://forum.aejuice.com/t/liquid-transitions-how-to-wipe-into-footage/217
- https://shotstack.io/learn/luma-matte-transitions/
- https://www.adobe.com/learn/premiere-pro/web/ink-transition
- https://www.videezy.com/abstract/39152-computer-generated-black-ink-transition
- https://videohive.net/item/liquid-transitions/23261496
- https://videohive.net/item/fluid-transitions/58653154
- https://videohive.net/item/liquid-logo-after-effects/50406674
- https://motionarray.com/stock-motion-graphics/liquid-logo-revealers-pack-140281/
- https://motionarray.com/after-effects-templates/liquid-droplets-splash-logo-120892
- https://motionarray.com/motion-graphics-templates/liquid-transitions-pack-150459
- https://elements.envato.com/liquid-transitions-pack-9XSH5GZ
- https://elements.envato.com/water-splash-pack-4AHZPTD
- https://videobolt.net/author/tinomotion/colorful-liquid-reveal-post
- https://videobolt.net/author/shoeeb/simple-liquid-logo-horizontal
- https://www.renderforest.com/template/Fluid-Logo-15
- https://www.motionelements.com/de/after-effects-template-10372012-liquid-metal-logo-reveal
- https://lensdistortions.com/browse/vfx/rain/
- https://www.freevisuals.net/post/how-to-make-a-rain-effect-in-premiere-pro
- https://runway.com/use-cases/beverages
- https://contra.com/p/mNXkRFYc-prime-hydration-cinematic-ai-motion
