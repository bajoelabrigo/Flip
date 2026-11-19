"""21612734 E27 (Elemento: estrella y polvo), drawing by drawing. STATUS: NOT STARTED - frames found, no drawing
read yet; resume at drawing 0 (frame 1630). Every entry of DRAWINGS below is still [] (placeholder).
Frames: first speck at 1630 (54.3333 s), a white star splat grows (1631-1635), swells with long fingers (1636-1637),
bursts into drops and dust (1639-1641) that thin out to specks (1642-1646); gone at 1647 (last, empty drawing).
24 drawings/s inside 30 fps: frames 1633, 1638, 1643 hold the drawing before (checked on the overlay sheet), so
14 drawings + the empty one. Centre about (300, 200) sim px; the splat reaches x 200-420, y 120-300 at 1641.
Colours: DRAWINGS = #ffffff (flat white over the dark vignette page).
No text."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


FRAMES = [1630, 1631, 1632, 1634, 1635, 1636, 1637, 1639, 1640, 1641, 1642, 1644, 1645, 1646, 1647]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [[] for _ in FRAMES]   # placeholders: nothing read yet
COLOURS = {"DRAWINGS": "#ffffff"}
