"""21798952 E22 (a flame whip: a thin tongue that curls down from the top then a diagonal flame with a round blob at its
foot, 49.9-50.2 s), drawing by drawing: 2 drawings (49.9 s on; on ones at 30 fps, here every 9th frame), read by eye off
the grid and written by hand as closed outlines. Sim px (640x360). Dark red body (DRAWINGS), yellow hot part
(DRAWINGS_yellow), red glow. Not captured: the frame at 50.0-50.1 s (the whip thins to a hair line), the frames in
between, the red specks it sheds."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [49.9, 50.2]

DRAWINGS = [
    [P([(330, 150), (342, 150), (352, 158), (356, 172), (352, 185), (360, 198), (372, 208), (368, 214), (360, 205),
        (354, 215), (366, 232), (373, 248), (368, 240), (358, 222), (345, 215), (340, 205), (335, 190), (328, 180),
        (325, 168), (326, 158)])],
    [P([(322, 235), (328, 228), (338, 224), (350, 222), (362, 212), (372, 200), (385, 185), (395, 170), (405, 152),
        (410, 150), (408, 165), (402, 180), (392, 198), (380, 212), (368, 226), (355, 236), (340, 240), (328, 242)])],
]

DRAWINGS_yellow = [
    [P([(333, 152), (342, 152), (347, 165), (345, 178), (350, 190), (356, 203), (352, 212), (342, 208), (337, 195),
        (335, 178), (332, 165)])],
    [P([(328, 236), (338, 230), (350, 230), (362, 220), (375, 205), (388, 188), (400, 165), (404, 158), (396, 180),
        (385, 200), (370, 218), (356, 232), (342, 238)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffe81a"}
STYLE = "flat"
GLOW = ("#ff2a10", 4, 0.4)
