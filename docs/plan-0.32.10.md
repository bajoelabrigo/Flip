# Plan 0.32.10 — chequeo en ventana de efectos, transiciones, LUT y filtros de la app

Jorge (2026-12-08): «Ok, ahora vas a chequear en ventana cada efecto, transición, lut que tenemos en nuestra aplicación,
lo que no pertenece al stock porque eso ya lo hemos chequeado, chequéalo si se pueden editar, si funcionan como deben
etc». Y: «También agregas los filtros a las pruebas».

Alcance: lo que viene con la app (no Stock): 101 efectos, 39 transiciones, 6 LUT de fábrica y los importados (pestaña
Filtros › Looks / Importados), 23 plantillas de efectos y 147 efectos de audio. Scripts en el scratchpad (`fxcheck.py`,
`trcheck.py`, `trjump2.py`, `restcheck.py`, `audcheck.py`, `filtclick.py`) con la portable 0.32.9-b.

| # | Qué | Cómo | Estado |
|---|---|---|---|
| 1 | 101 efectos: poner, mover cada parámetro, ver el panel, quitar | `fxcheck.py` + hojas del panel (`uisheet2.py`) | hecho; 3 rotos (abajo) |
| 2 | 39 transiciones: poner, parámetros, alargar a 2 s, quitar; saltos al empezar y terminar | `trcheck.py`, `trjump2.py` | hecho; 4 rotas (abajo) |
| 3 | 6 LUT de fábrica, intensidad al 50 % | `restcheck.py luts` | hecho, todos bien |
| 4 | Filtros › Looks: clic en cada tarjeta, se reemplaza (no se apila), se marca | `filtclick.py` | hecho, bien |
| 5 | Filtros › Importar LUT… (diálogo nativo) y categoría Importados | mensajes al diálogo | hecho, bien |
| 6 | 23 plantillas de efectos | `restcheck.py templates`; las 9 de recorte abren «Cut out subject» (Caos caleidoscópico hecha entera: 3 puntos, 181 cuadros, ~8 min) | hecho: 14 sin recorte bien; las 9 de recorte con la 0.32.10-a: un recorte y las 10 se aplican al instante, deshacer las quita. Las de destellos (Flash Storm, Comic Pop, Storm Drop) siguen un pulso de 120 BPM si el clip no tiene sonido (avisa) |
| 7 | 147 efectos de audio: exportar 3 s y comparar con la voz sin efecto, cada parámetro | `audcheck.py` | hecho; solo Señor oscuro › Distorsión no se oía (limitador, de-esser, llenar canal y puerta no cambian la voz de prueba porque no la necesitan: pico 0,57, casi sin «s», canales iguales) |

## Arreglos

| Qué | Arreglo | Estado |
|---|---|---|
| Lápiz (sketch_pencil) daba un negativo | sobreexposición de color (dodge) con el desenfoque | 3e516; visto en ventana (0.32.10-a) |
| Bokeh (bokeh_dream) dejaba manchas negras | base suave donde ninguna luz pasa el umbral | 3e516; visto en ventana (0.32.10-a) |
| Bisel (layer_bevel) no hacía nada en una capa a cuadro completo | `padding` para que haya borde | 3e516; visto en ventana (0.32.10-a) |
| Barrido izquierda/derecha al revés (comparado con arriba/abajo y Deslizar) | intercambiados | 3e516; visto en ventana (0.32.10-a) |
| Deslizar con deformación: arco negro al empezar y terminar | la onda entra y sale con la transición | 3e516; visto en ventana (0.32.10-a) |
| Giro: el clip de llegada terminaba girado/agrandado y saltaba | ángulo propio para cada clip, llega derecho y a tamaño | 3e516; visto en ventana (0.32.10-a) |
| Color de pelo desde Efectos teñía todo el cuadro | pasa por Retoque › Cabello (máscara del pelo) | b3ca2; visto en ventana (0.32.10-a) |
| Plantillas de efectos con recorte: otra sobre el mismo clip (o tras deshacer) recortaba de nuevo (~8 min) | el recorte se recuerda por la fuente (ruta, entrada, salida) | 89ac8; visto en ventana (0.32.10-a) |
| Señor oscuro: Distorsión no se oía (trituradora a 10 bits) | 6 bits, como el walkie | visto en ventana (0.32.10-a) |

Lo que funciona así a propósito: ajustes de color y controles de expresión neutros al ponerlos; efectos de profundidad
piden «Estimar profundidad»; efectos con «progreso»/«cantidad» en 0 no se ven hasta subirlo; títere (ae.puppet) pide
pinos en el lienzo; accesorios de cara piden un accesorio importado; cambio de cara pide una foto; las plantillas de
efectos que recortan al sujeto abren primero «Cut out subject».
