# Drawing a reference effect by hand, drawing by drawing

The method approved by Jorge (2026-11-16) for the «Videos de base»: each drawing of the reference effect is rebuilt by
hand from positions read BY EYE off a coordinate grid, written down as numbers. Nothing is traced from the video.

## Coordinates and tools (run from `tools/scene_templates` with `py`)
- SIM px: the frame scaled to 640 wide (1080p / 3, 540p / 1.5) → 640x360.
- `py ref_frames.py <video> <t0> <t1>` — the time of each new drawing (frames where enough pixels change). Over
  moving footage it lists every frame: then read the cadence by eye. Hand-drawn packs are on ones (every 2 frames at
  60 fps) or at 24 drawings/s inside 30 fps (a drawing held one frame longer every so often) — TIMES takes care of it.
- `py ref_grid.py <video> <t> <out.png> --box x0,y0,x1,y1 --step 10 --scale 3` — a frame with a grid in sim px.
- `py ref_overlay.py <module> <video> <times-file|t0+n> <out_dir> --box ... [--only 3,4] [--scale 2] [--step 20]` — the
  reference frame with the outline of YOUR drawing in red on top. Iterate until the red outline follows the liquid in
  every drawing: at least two full correction passes, every drawing looked at. To read a drawing with no outline,
  run it on a module whose drawing is `[]`.
- `ref_draw.py` renders the drawings; `ref_4498638_m1.py`, `_m09.py`, `_m10.py` are good examples.

Read every drawing with ref_grid/ref_overlay only (they use the same frame reader, so a drawing always lines up
with the frame it was read from); do not mix in frame numbers from other decoders — on ones a one-frame slip doubles
one drawing and drops the next.

## The module
```python
"""<video> <element> (...), drawing by drawing: N drawings (t0 s on), read by eye off the grid and written by hand
as strokes and drops. Sim px."""
def S(pts, hws): return ("s", pts, hws)          # stroke: centre-line points + half-width at each point
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)   # drop / blob: ellipse
def HS(pts, hws): return ("hs", pts, hws)        # cut a stroke-shaped hole (applied in order)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang) # cut an elliptical hole
def P(outline): return ("p", outline)            # fill a closed outline (points read round the edge, smoothed)
def HP(outline): return ("hp", outline)          # cut a hole of that outline
TIMES = [...]          # reference time of each drawing
DRAWINGS = [           # one entry per drawing, from the first where anything shows ([] allowed)
    # 0  what happens
    [S([...], [...]), D(...)],
]
DRAWINGS_<name> = [...]   # only if part of the liquid is another colour: same length, back-to-front order
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_<name>": "#000000"}   # the colour of each list, as seen
# optional: STYLE = "flat" (plain colour) | "core" (cel shadow + white highlights, the engine adds them);
#           PALETTE = (body, shadow, highlight, edge); GLOW = (colour, radius px, opacity)
#           a see-through tint: put it in its own list DRAWINGS_<name> and set OPACITY_<name> = 0.0–1.0
# text on screen (not drawn): TITLE = {"text": "LINE 1
LINE 2", "cx": 320, "cy": 190, "size_px": 40,
#           "colour": "#ffffff", "t_in": <s in the video>, "t_out": <s>}  — exactly these keys
#           words that appear one by one: TITLES = [ {same keys}, ... ], one dict per word or line; add "front": True when the text sits over the liquid
```
- Draw the SILHOUETTE of the liquid (its shadow and highlights count as body; not a soft glow). The engine adds
  shading, highlights and glow — draw the shape only. Holes: HS/HD after the body. A wipe that covers the screen is
  big strokes/drops plus holes, following its real edge.
- Big sheets, splashes and blobs: P with the outline read point by point round the edge (each finger and bay its
  own points; 20–80 points). NEVER fill with rows of strokes: it leaves stepped edges.
- A P that reaches the frame bottom: put those points at y=374 (off screen); at y=362 the smoothing bulges the corners.
- Half-widths in sim px, true to the reference. Taper thin ends (0.5–1.5). Enough points for curves (curls need
  many). Keep the detail (curls, strands, drops); simplify only specks under ~1 px.
- Write with the Write tool or `open(p, "w", encoding="utf-8", newline="")` (LF). It must import.

## Repeats
- A piece shown again identical (same shapes, motion and colours, e.g. a catalogue thumbnail): not redrawn.
- Shown again in other colours: drawn as its own module (Jorge, 2026-11-18: «haz todo»).
- Shown again flipped left to right: a module that calls `ref_mirror.mirror_module("<original module>", globals(),
  t0=<its start>)` (our own numbers flipped), not redrawn.

## Rules
- NEVER copy pixels or trace the reference programmatically (no thresholds/contours of the video to make shapes).
  Every number is read by eye and typed by hand. The overlay is only for checking. Read positions only off the
  image grids (ref_grid / overlay): no character or text maps of the frame, no sampled pixel rows or thresholded views.
- Logos and brand marks of the pack are not drawn (the liquid round them is). Text stays a text clip: note its
  words, position, size, colour and timing instead.
- Footage showing through the liquid is a HOLE (HP/HS/HD) in the liquid lists, never a list of its own in a
  stand-in colour. Never fill a drawing by copying and widening another one: each is read from its own frame.
- Do NOT launch helper agents of your own (it multiplies the cost); work through your elements one by one and
  save each module as soon as it is done, so nothing is lost if the session stops.
- Grid crops must start on a grid line, with every label centred on its own line and none hidden under the
  axis labels (a crop starting at y 115 hid the 120 line and readings came out 5–15 px low).
- Look at grids at the smallest scale that is readable (crop with --box instead of big full frames). Keep each image
  under ~550 px wide at scale 2.5–4: wider sheets are shown scaled down and positions read off them drift 5–20 px.
- Use your own scratch folder for images; touch no other file; do not commit; do not run the app.
- Report: per element the file, number of drawings, t0, the --box, colours of each list, any text, and what the
  drawings could not capture.
