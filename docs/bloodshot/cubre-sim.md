# Coverage of inv-movimiento.md: sim.js, smoke.js, water.js

Own code; no Bloodshot code was copied. "Seen" = drawn and looked at. Sheets: `E:\FlipStudio\pruebas\bloodshot\salida\hoja-sim-<name>.jpg`, scenes `escenas\sim-<name>.js`.

| Rows | Where | Seen in / limits |
|---|---|---|
| A1, A2 | sim `record` (`loop`) | loop checked by numbers only |
| A3 | sim `timeMap` | traza (slow motion); reverse by numbers only |
| A4 | sim `calm pulse shake reached`, `.events` of everything | traza |
| A5, A6 | sim `swirl breeze vortex push together`, `noise3` | tela (`breeze`); vortex, push, swirl not seen. `emit` and `puffs` take a fixed wind only |
| A7 | sim `solids`, `solidOf`; floor, ball, box, rod, bowl, cup | tela, roto, liquido |
| A8 | only a "blew up" error in the solvers | |
| B15, B16 | sim `dents`; water `stains` (wet, soot, print) | crece; liquido (only wet seen) |
| C1, C3, C6 | sim `shatter(...).fall`, `rough`; `.into` for loose pieces in physics.js | roto; orden |
| C2 | `shatter(rod, { grain })` | roto |
| C5 | sim `vase` | roto, traza |
| C7, C8 | sim `pane` (`web dice shards`, `.lines`) | vidrio |
| C9 | `.into(physics)` | orden (falling pile, not a turning box) |
| C11 | sim `gem` | not seen |
| D1-D5, D9 | sim `soft().cloth`, `FABRICS`, `pins`, `breeze`, `self`, `settle` | tela, tela2 |
| D6 | `tear`, `weak`; no loose threads | tela2 |
| D7 | partly: `hem`, `thick` | |
| D10, D11, D12 | `rope`, `jelly`, `balloon` (no bursting) | blando |
| D14 | `hair`, `grass` | tela2 |
| E1, E2, E3 | water `liquid`, `skinOf`, `pour` | liquido, agua, agua2; surface stays a little lumpy when still |
| E4 | water `crown` (shaped, not simulated) | agua, agua2 |
| E5, E13 | water `ripples`, `wake`; no echo from the walls of the bowl | agua, agua2 |
| E6 | water `ocean` | mar (three.js only); not tried with trace.js |
| E7 | partly: detail fades far away; no coast, no spray | mar |
| E8 | water `wetGlass` | ventana |
| E9 | water `stains` | liquido |
| E11 | partly: foam on the crests of `ocean` | mar |
| E12 | water `LIQUIDS`, `liquidMaterial` | whiskey and milk seen |
| F1 | smoke `fire` (fire, candle, torch) | fuego; torch not seen |
| F2, F3, F4, F5, F10 | smoke `puffs` + `smoke` | humo, orden |
| F6 | smoke `blast` | fuego |
| F7, G1, G2, G3 | sim `emit` | particulas, orden |
| F8, F9 | smoke `bolt` (`stay` = arc) | fuego; the trunk is rather straight |
| F11 | water `frost`; no ice with things inside | ventana |
| G4 | water `sand` | liquido (heap); `holes` not seen |
| G7, G8, G9 | sim `grow` (tree, vine, wind) | crece; filling a shape by `goals` not seen |
| H2 | sim `bendy` | crece |
| H4, H5 | sim `bvh` | read back by numbers with a two-frame file; no real recording tried |
| H6 | sim `jump` | crece; no balance check |

## Left out
| Rows | Why |
|---|---|
| A9 | the recording stays in memory while the video renders |
| B1-B14, I1-I21 | rigid bodies and sound: not this job. B10 (glue) exists only inside `shatter`, with its own solver |
| C4, C10 | low value; `rough` is enough |
| D8 | our links keep their length, so the cloth folds by itself; no extra small wrinkles |
| D13, D15 | low; clothes on a body need its shape, filmed cloth needs tracking |
| E10 | drips on any object: needs a map of its surface |
| E14, G5, G6, G10 | low value, or too slow in a browser |
| H1, H3 | already in the kit |
| H7, H9 | writing rules, for the guides of characters |
| H8 | needs a pose model |
