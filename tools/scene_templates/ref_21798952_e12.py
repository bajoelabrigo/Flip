"""21798952 E12 (a thin flame whip that lashes over the title, curls round and ends as a flame on the underline,
29.2-29.7 s), drawing by drawing: 4 drawings (29.2 s on; on ones at 30 fps, here every 3rd frame), read by eye off the
grid and written by hand as closed outlines. Sim px (640x360). Dark red rim (DRAWINGS), yellow hot part
(DRAWINGS_yellow), red glow. Not captured: the in-between frames, the thin slivers at 29.7 s, the title text
("EASY" / "TO CUSTOMIZE", footage here)."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [29.2, 29.3, 29.5, 29.6]

DRAWINGS = [
    # 0  29.200  the whip comes down over the Y
    [P([(318, 137), (335, 132), (352, 150), (370, 172), (388, 190), (392, 215), (398, 242), (386, 225), (380, 200),
        (362, 190), (345, 178), (325, 165), (315, 150)])],
    # 1  29.300  higher: a tongue from the top of the picture
    [P([(332, 70), (350, 62), (378, 65), (382, 85), (368, 105), (360, 125), (372, 150), (382, 180), (386, 196),
        (372, 180), (358, 160), (348, 140), (345, 118), (335, 100), (328, 85)])],
    # 2  29.500  an arc round the right of the Y
    [P([(430, 65), (445, 80), (448, 110), (440, 135), (425, 150), (405, 160), (420, 140), (430, 115), (425, 90),
        (410, 72)])],
    # 3  29.600  the arc and a flame on the underline
    [P([(440, 92), (445, 115), (430, 150), (400, 185), (370, 200), (340, 215), (325, 205), (350, 190), (385, 165),
        (420, 125), (435, 100)]),
     P([(265, 230), (280, 212), (310, 205), (340, 208), (372, 200), (370, 220), (350, 235), (320, 245), (290, 248),
        (268, 242)])],
]

DRAWINGS_yellow = [
    [P([(326, 145), (340, 142), (352, 158), (366, 176), (372, 188), (360, 188), (345, 175), (330, 162)])],
    [P([(338, 75), (355, 68), (370, 72), (366, 90), (350, 98), (340, 90)])],
    [P([(432, 72), (442, 90), (440, 118), (430, 130), (432, 105), (426, 85)])],
    [P([(280, 228), (300, 214), (330, 212), (350, 214), (352, 226), (330, 236), (300, 240)])],
]

COLOURS = {"DRAWINGS": "#ee1a0a", "DRAWINGS_yellow": "#ffe81a"}
STYLE = "flat"
GLOW = ("#ff2a10", 6, 0.45)
