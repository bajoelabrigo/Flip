"""23506208 E23 (Transicion: manchas negras), drawing by drawing, read by eye off the grid and written by hand. Sim px.
--box 0,0,640,360.
STATUS: NOT STARTED -- no drawing yet; resume at frame 1784 (the first white; 1766-1783 are all cream, 1783 still
empty). Seen on a 256 px contact sheet only (positions not read yet):
- 1784-1790: a white splash rises from the bottom-left corner over the cream and spreads right as a wavy white
  sheet with round cream holes/drops inside it (1790: white covers the left two thirds, a long white tongue to the
  top right, cream drops in it).
- 1791 on: black blobs come in from the bottom-left over the white (black in front of white), growing into a wavy
  black sheet; 1806-1808 the black covers almost all, with white edges/drops left at the right and top and a row of
  small white dots on a diagonal; under it the next shot (dark fire footage with the end-card text) is already
  showing, so E23 ends about 1808-1810 (fire section from ~60.3 s).
Plan: lists WHITE (#ffffff) and BLACK (#040404 from a flat-area pixel at 1800), ORDER white then black; ref_frames
lists every frame as a new drawing (on ones).
"""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(pts):
    return ("p", pts)


def HP(pts):
    return ("hp", pts)


FRAMES = list(range(1784, 1785))
TIMES = [round(f / 30.0, 4) for f in FRAMES]

WHITE = [
    # 0  (1784)  not drawn yet
    [],
]

BLACK = [
    # 0  (1784)
    [],
]

DRAWINGS = WHITE
DRAWINGS_black = BLACK
ORDER = ["DRAWINGS", "DRAWINGS_black"]   # back to front: the black blobs come in over the white
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_black": "#040404"}
STYLE = "flat"
