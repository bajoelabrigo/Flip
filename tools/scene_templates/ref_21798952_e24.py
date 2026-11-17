"""21798952 E24 (big flame tongues that lick round the glowing football at 15.45 s, then a small flame flick and a small
flame head that fly along its trail, 15.45-17.3 s), drawing by drawing: 3 drawings (15.45 s on; the reference is on ones
at 30 fps, here one sample per phase), read by eye off the grid and written by hand as closed outlines. Sim px (640x360).
Dark red rim (DRAWINGS), yellow body (DRAWINGS_yellow), red glow. Not captured: the frames in between (a flame flick
every few frames, 16.0-17.3 s: it is a train of ~10 small flames following the ball), the specks, and the ball, trail
and burning footballer (footage)."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [15.45, 16.3, 17.3]

DRAWINGS = [
    [P([(205, 365), (205, 290), (215, 255), (235, 230), (265, 225), (290, 215), (310, 195), (320, 160), (330, 150),
        (345, 170), (350, 200), (340, 235), (328, 265), (335, 290), (355, 320), (385, 350), (395, 365)]),
     P([(275, 5), (330, -5), (400, 15), (420, -5), (480, 10), (520, 25), (510, 45), (480, 70), (455, 80), (445, 55),
        (430, 40), (400, 40), (370, 25), (330, 28), (295, 20)]),
     P([(100, 45), (115, 40), (130, 60), (125, 90), (118, 120), (105, 100), (100, 75)])],
    [P([(378, 265), (385, 255), (398, 245), (412, 232), (425, 215), (430, 208), (428, 222), (420, 238), (410, 252),
        (398, 262), (388, 268)])],
    [P([(305, 215), (312, 205), (325, 200), (340, 200), (355, 205), (370, 208), (380, 212), (365, 215), (350, 218),
        (335, 220), (320, 222)])],
]

DRAWINGS_yellow = [
    [P([(212, 360), (212, 295), (222, 262), (240, 238), (268, 234), (295, 222), (315, 205), (325, 178), (335, 175),
        (340, 205), (330, 240), (318, 268), (325, 295), (342, 325), (370, 350), (380, 365)]),
     P([(290, 8), (335, 6), (395, 20), (415, 5), (470, 15), (495, 28), (485, 45), (465, 62), (455, 45), (430, 28),
        (395, 30), (365, 15), (330, 18)])],
    [P([(383, 262), (392, 254), (405, 242), (418, 226), (412, 244), (400, 256), (390, 264)])],
    [P([(315, 212), (325, 206), (340, 205), (350, 210), (335, 214), (322, 217)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 4, 0.4)
