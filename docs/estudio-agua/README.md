# Estudio del agua para los efectos de Flip (2026-11-16)

Pedido de Jorge: «haz un estudio profundo de todas las variedades de agua… y vamos a crear las nuestras desde el
conocimiento… pensando en que son para motion graphics» (y: «analiza también cómo se usa el agua en motion graphics,
para texto, para video, para transiciones…»).

El estudio está en tres partes, cada una con sus números y sus fuentes:

| Parte | Qué cubre |
|---|---|
| [1-agua-pequena.md](1-agua-pequena.md) | Lluvia (forma real de la gota, velocidades, tipos, rayas), lluvia contra suelo, charco, vidrio y hojas; grifo, gota que oscila, gota apoyada, gotas que se juntan; impacto (número de Weber, corona, dedos, chorro de Worthington); agua lanzada (lámina → borde → hilos → gotas), manguera, espray; charcos y ondas; burbujas y espuma; verter y llenar un vaso |
| [2-agua-grande.md](2-agua-grande.md) | Mar en calma (grupos de olas, perfil trocoide, órbitas, brillos), tormenta (escala de Beaufort, borregos, rayas, rocío), rompientes (derrame, tubo, colapso, swash), olas contra roca, río en calma (hervideros, estela en V), rápidos (olas quietas, hoyos, saltos hidráulicos, crecidas), cascadas y vertederos, fuentes y géiser, remolinos, vaso y tina |
| [3-motion-graphics.md](3-motion-graphics.md) | Principios de la animación de agua 2D (forma, principio de la onda, las 6 etapas del salpicón, tiempo, disolverse, squash y stretch), color, convenciones (transiciones con mate, duraciones), catálogo del mercado, **cómo se usa el agua** en texto, video, transiciones, logos, tercios, anuncios, 9:16 y chorros, y los errores que la hacen ver falsa |

## Las reglas (lo que sigue cada pieza que hagamos)

**Historia**
1. Causa visible → acción → consecuencia → se apaga (regla de Jorge). Nada aparece de la nada: cada gota sale de un
   hilo, un dedo o un borde; cada anillo, de un golpe; cada espuma, de un choque.
2. **Orden correcto de las fases**: gota en agua = cráter → corona → chorro central → gota arriba → anillos; agua
   lanzada = lámina → borde grueso → hilos → gotas; burbuja = cúpula → pop → chorrito; golpe en roca = lámina → dedos →
   se cuelga arriba → cae como lluvia → la espuma se escurre. El ojo perdona formas simples, no un orden equivocado.
3. El tamaño de lo que pasa va con la causa: una gota chica no levanta una corona enorme.

**Tiempo**
4. Sale rápido (a unos) → cuelga arriba (la forma sigue cambiando un poco) → cae más rápido → se apaga lento.
5. Lo que cae acelera (espacios 1, 3, 5, 7…). Lo que se extiende frena (charco, anillos, corona): ease-out.
6. Esperas largas + cambios de un dibujo (el corte de un cuello, el pop de una burbuja) = agua. Todo parejo = gelatina.
7. Dos maneras honestas: **velocidad real** (una gota en 2–3 cuadros) o **cámara lenta estilizada** (alargar todo
   10–50 veces conservando orden y proporciones). Nunca mezclar.
8. De a dos casi siempre; a unos lo rápido, la lluvia y el vaso que tiembla.

**Forma**
9. Bordes redondos; las puntas solo en las colas, y se afinan hasta cero. Curvas en S, no C largas.
10. Volumen constante: lo que se estira se adelgaza, lo que se extiende se aplana.
11. Gotas de lluvia redondas o «pan de hamburguesa», nunca lágrima. Al caer rápido, raya; al tocar, disco.
12. Variedad sin simetría: dedos de largo desigual, 3–4 tamaños de gota, ±30 % en las rayas de lluvia.
13. Ondas en un piso visto de costado = elipses; los anillos finos van por fuera y se apagan primero.
14. Perfil de ola trocoide (cresta angosta, valle plano); las olas llegan en grupos (la envolvente avanza a la mitad de
    la velocidad); el labio cae adelante.
15. **Forma fija, textura que corre**: cascada, chorro, rápidos, olas quietas, hoyos. La textura de una cascada cae
    acelerando y la cortina se ensancha y se blanquea abajo. En un remolino lo de adentro gira mucho más rápido (no es
    un disco).

**Color** (cuerpo opaco, luz siempre del mismo lado)
16. Cuerpo; oscuro donde el agua es gruesa (base, núcleo, tubo); claro donde es fina (lámina, labio, bordes, colas);
    espuma blanca donde hay aire (choques, uniones, pie de una caída, borde de una lámina); brillos blancos siguiendo la
    curva (en V en una cascada o un chorro). Los brillos de verdad duran 2–4 cuadros y saltan.
17. Poca espuma en lo tranquilo, mucha en lo violento; la cantidad de blanco dice la fuerza (Beaufort).

**Uso en motion graphics**
18. Transición = el agua tapa **toda** la pantalla justo a la mitad (ahí va el corte, y el corte en el golpe de la
    música); dura 1–1,5 s; sale rompiéndose en gotas.
19. Elementos sueltos con fondo transparente, en 16:9 y en 9:16 (en vertical lo importante en el centro; el agua entra
    por abajo o los costados).
20. Con texto o logo: el texto aparece **en** el golpe (golpe → salpicón → texto), nunca antes.
21. Lluvia y gotas en la lente: pocas, en capas de profundidad; no tapar el video.

## Catálogo: lo que vamos a hacer

Estado: ✅ aprobado por Jorge · 🔁 hecho, falta revisar · ⏳ por hacer. Todo sin subir a Stock (lo decide Jorge).

### A. Gotas
| Pieza | Historia | Tipo | Estado |
|---|---|---|---|
| Chorro que se parte | chorro que sube, cuellos, gotas que caen y se apagan | una vez | ✅ |
| Goteo | gota que cuelga elástica, cuello, satélite, retroceso | una vez | ✅ |
| Gota que salta del charco | chorro de Worthington desde un charco | una vez | ✅ |
| Gota al agua (cámara lenta) | cae → cráter → corona con dedos desiguales → gotitas → chorro central suelta una gota → anillos elípticos | una vez | 🔁 `gota_agua` (reemplaza a «corona» y «ondas») |
| Gota al suelo duro | se aplasta, abanico rasante de 4–12 gotitas, mancha que se seca | una vez | ⏳ |
| Gotas en el vidrio | cuentas quietas; una arranca, baja a tirones en zigzag, se come otras, deja estela | ciclo | ⏳ |
| Gotas que se juntan | puente → maní → tiembla → redonda; gota que se posa en cascada (hija de la mitad) | una vez | ⏳ |
| Burbuja que revienta | cúpula → pop (anillo de puntitos) → chorrito con 1–3 gotas → anillo | una vez | ⏳ |

### B. Lluvia
| Pieza | Historia | Tipo | Estado |
|---|---|---|---|
| Llovizna | rayitas cortas y tenues, muy inclinadas | ciclo | ⏳ |
| Lluvia | 3 capas de rayas + salpicones de 2–3 dibujos en el suelo | ciclo | 🔁 `lluvia` |
| Aguacero / tormenta | rayas largas en dos ángulos, suelo hirviendo, rachas | ciclo | ⏳ |
| Lluvia en un charco | anillos que se cruzan sin chocar, coronitas, burbujas | ciclo | ⏳ |

### C. Salpicones y agua lanzada
| Pieza | Historia | Tipo | Estado |
|---|---|---|---|
| Salpicadura | gota que cae y salpica en láminas | una vez | ✅ |
| Racimo lanzado | racimo que se separa en gotas | una vez | ✅ |
| Anillo | gota que cae y abre un anillo (vista de arriba) | una vez | ✅ |
| Agua lanzada (vaso) | masa → lámina en abanico → borde con dedos y agujeros → hilos en cuentas → gotas en parábola | una vez | ⏳ `lanzada`: con partículas sale una garra de varas rígidas; hay que dibujar la lámina (raster) y soltar las gotas del borde |
| Agua sacudida | hilos cortos por dedo → 2–6 gotas en abanico + nube fina | una vez | ⏳ |
| Salpicón lateral | golpe de costado, abanico con smear en el arranque | una vez | ⏳ |
| Salpicones al ritmo | 4–6 variantes cortas (0,3–0,6 s) para poner en cada golpe | una vez | ⏳ |

### D. Chorros y vertidos
| Pieza | Historia | Tipo | Estado |
|---|---|---|---|
| Cascada | caño que vierte, cortina con espuma, choque abajo | ciclo | ✅ |
| Manguera | arranca → tramo liso, tramo ondulado, cuentas en parábola → al cortar, la cola cae | una vez y ciclo | ⏳ |
| Vertido que llena un vaso | chorro que se adelgaza, nube blanca donde pega, nivel que sube, se calma | una vez | ⏳ |
| Fuente | columna que se abre en sombrilla y cae en cortinas | ciclo | ⏳ |
| Géiser | burbujeo → disparo → columna sostenida → lluvia → vapor lento | una vez | ⏳ |

### E. Olas, mar y río
| Pieza | Historia | Tipo | Estado |
|---|---|---|---|
| Ola baja | crestas que rompen hacia adelante, salpican y dejan espuma | ciclo | 🔁 |
| Mar en calma | grupo de olas trocoides, brillos que saltan | ciclo | ⏳ |
| Mar picado (Beaufort 6–8) | borregos, rayas de espuma, rocío a favor del viento | ciclo | ⏳ |
| Ola de tubo | crece → labio → cae → splash-up → espuma que rueda | una vez | ⏳ |
| Ola contra roca | lámina → dedos → se cuelga → lluvia → espuma que se escurre | una vez | ⏳ |
| Orilla (swash) | lengua que sube rápido, baja lenta y deja encaje | ciclo | ⏳ |
| Río tranquilo | rayas lentas, centro más rápido, V detrás de una piedra, hervidero | ciclo | ⏳ |
| Rápidos | olas quietas, pajares de espuma, hoyo que gira al revés | ciclo | ⏳ |
| Catarata | labio fijo, cortina que se ensancha y blanquea, textura que cae acelerando, neblina | ciclo | ⏳ |
| Remolino | espirales de espuma, lo de adentro más rápido | ciclo | ⏳ |

### F. Transiciones (tapan la pantalla entera a la mitad)
| Pieza | Historia | Estado |
|---|---|---|
| Ola que barre | una ola cruza, tapa todo, rompe y se va en espuma | ⏳ |
| Salpicón que cubre | salpicón que crece hasta tapar y se abre en gotas | 🔁 `trans_salpicon` |
| Goteo que baja | chorreones de largos distintos bajan desde arriba, el último más lento | ⏳ |
| Llenado | la pantalla se llena desde abajo con superficie que ondula y burbujas, y se vacía | ⏳ |
| Chorro que cruza | un chorro grueso sale de un borde, barre y se rompe | ⏳ |
| Burbujas | burbujas que suben, se juntan y tapan | ⏳ |

### G. Con texto, logo y video (plantillas con hueco de texto o de video)
| Pieza | Historia | Estado |
|---|---|---|
| Texto que llega con un chorro | chorro pega → salpicón → aparece el título en el golpe | ⏳ |
| Gota que revela el logo | cae una gota, revienta y el logo sale en el estallido | ⏳ |
| Texto que gotea | gotas que cuelgan de la base de las letras y caen | ⏳ |
| Texto que sale del agua | sube desde una superficie y chorrea | ⏳ |
| Tercio inferior líquido | la caja entra como ola, ondula suave quieta, sale | ⏳ |
| Gotas de condensación | gotas en una lata fría; alguna resbala | ⏳ |
| Marco de agua (9:16) | borde que ondula alrededor del video | ⏳ |

## Orden de trabajo
Tandas de 4 para Jorge, cada una con su lado a lado o su hoja:
1. Gota al agua (cámara lenta), agua lanzada (vaso), lluvia (ciclo), salpicón que cubre (transición).
2. Manguera, catarata, ola contra roca, ola que barre (transición).
3. Gota al suelo duro, gotas en el vidrio, burbuja que revienta, llenado (transición).
4. Mar en calma, mar picado, ola de tubo, orilla.
5. Río tranquilo, rápidos, remolino, géiser.
6. Lo de texto, logo y video (necesita plantillas con hueco).
7. El resto (fuente, vertido, agua sacudida, salpicón lateral, salpicones al ritmo, llovizna, aguacero, lluvia en charco,
   gotas que se juntan, goteo que baja, chorro que cruza, burbujas).

## Lo que se añadió al generador para esta tanda
- `Sim.shade`: sombreado propio de una pieza (una superficie plana no es una gota: costado oscuro, interior de la corona
  oscuro, brillo largo en el borde de atrás).
- `Sim.k`: píxeles de salida por píxel de la simulación; la lluvia se dibuja al doble de resolución (las rayas finas
  quedaban como puntitos o temblorosas).
- Un líquido que tapa toda la pantalla (el corte de una transición) mide el grosor desde un borde de afuera.
- `_disc_chain`: trazo redondo que se afina (dedos de la corona, chorro central).
