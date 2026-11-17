"""21798952 E21 (small streak of flame that darts left, 48.3-48.5 s), drawing by drawing: 2 drawings (48.3 s on; on ones at
30 fps, here every 3rd frame), read by eye off the grid and written by hand as closed outlines. Sim px (640x360). Dark
red streaks (DRAWINGS), yellow hot bits (DRAWINGS_yellow), red glow. Not captured: the loose red sparks round it, the
frames in between (a 0.3 s piece), its path (it flies from x 420 at 48.3 s to x 200 at 48.45 s and fades by 48.6 s)."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [48.3, 48.4]

DRAWINGS = [
    [P([(350, 214), (365, 208), (385, 206), (410, 208), (420, 212), (400, 214), (385, 220), (405, 222), (420, 228),
        (395, 230), (380, 236), (400, 240), (380, 244), (360, 242), (352, 232), (350, 222)])],
    [P([(224, 250), (240, 244), (262, 238), (285, 232), (305, 226), (330, 222), (355, 220), (340, 226), (318, 230),
        (300, 238), (285, 246), (262, 252), (242, 256), (228, 256)])],
]

DRAWINGS_yellow = [
    [P([(352, 212), (362, 210), (368, 222), (366, 238), (356, 236)])],
    [P([(240, 246), (262, 240), (285, 234), (300, 230), (285, 242), (262, 250), (245, 252)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffe81a"}
STYLE = "flat"
GLOW = ("#ff2a10", 4, 0.4)
