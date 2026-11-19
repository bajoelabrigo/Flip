"""23506208 E15 (Transición: ola rosa claro diagonal), drawing by drawing (frames 1434 on, 47.800 s, on ones), read by
eye off the grid and written by hand. Sim px. --box 0,0,640,360.
STATUS: in progress -- drawings 0-1 (frames 1434-1435) done and overlay-checked once; RESUME AT FRAME 1436
(47.867 s). Every frame from 1432 to 1460 is its own drawing (ref_frames lists no holds there); 1433 shows nothing yet.
Plan from the 4 fps look: white tongues hang in from the top and sweep down-left in a whirl (1436-1440, white covers
most of the frame, pink left at the bottom left), then the light pink sheet comes over the white in curved tongues
with purple dashes along its edge (1441-1456), white strands thin out and the last go at about 1457; from 1457 a grey
speck in the middle is E16's spatter (not this element). Light pink measured #f5c5fc; purple to be read when it shows.
Lists (back to front): DRAWINGS (the white sheet), DRAWINGS_lpink (the light pink: first the dashes along the white's
edge over the pink, later the light pink sheet), DRAWINGS_purple (the purple dashes along the light pink's edge over
the white). The pink is the screen left by E14, not drawn."""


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


FRAMES = list(range(1434, 1436))
TIMES = [round(f / 30.0, 4) for f in FRAMES]

WHITE = [
    # 0  (1434) white tongues hang in from the top
    [P([(-14, -14), (52, -14), (50, 0), (57, 5), (67, 12), (72, 21), (63, 27), (43, 29), (20, 29), (0, 27), (-14, 26)]),
     P([(171, -14), (172, 0), (190, 6), (210, 12), (228, 17), (231, 16), (225, 11), (215, 5), (205, 0), (205, -14)]),
     P([(365, -14), (367, 0), (387, 17), (407, 37), (427, 57), (440, 68), (447, 71), (450, 62), (448, 47), (440, 28),
        (432, 10), (427, 0), (426, -14)]),
     P([(577, -14), (578, 0), (585, 13), (593, 27), (602, 32), (613, 28), (627, 20), (640, 12), (654, 5), (654, -14)])],
    # 1  (1435)
    [P([(-14, -14), (60, -14), (60, 0), (90, 13), (107, 23), (110, 32), (100, 37), (77, 42), (50, 47), (20, 50), (0, 50),
        (-14, 49)]),
     P([(158, -14), (158, 0), (165, 6), (183, 13), (207, 24), (233, 36), (257, 47), (280, 56), (300, 63), (318, 69),
        (328, 70), (330, 65), (323, 53), (307, 40), (280, 25), (250, 10), (222, 0), (222, -14)]),
     P([(350, -14), (352, 0), (370, 21), (393, 41), (410, 59), (423, 77), (433, 94), (442, 111), (445, 127), (450, 141),
        (453, 146), (463, 137), (472, 117), (475, 94), (472, 71), (463, 44), (453, 21), (448, 0), (447, -14)]),
     P([(561, -14), (562, 0), (567, 21), (572, 44), (577, 67), (583, 77), (593, 79), (607, 71), (620, 59), (633, 47),
        (640, 41), (654, 33), (654, -14)])],
]

LPINK = [
    # 0
    [S([(-2, 30), (15, 32), (35, 32)], [1.5, 1.8, 0.8]),
     S([(175, 7), (190, 12), (203, 16), (212, 19)], [1, 2.5, 2, 0.8]),
     S([(360, 7), (367, 13), (378, 23)], [1, 2.5, 1]),
     S([(382, 27), (395, 38), (408, 50), (416, 58)], [1, 2.5, 2.5, 0.8]),
     S([(422, 65), (428, 70), (431, 72)], [1, 2, 0.8]),
     S([(570, 8), (573, 17), (578, 26)], [1, 2.5, 1])],
    # 1
    [S([(-2, 53), (30, 55), (60, 56), (82, 55)], [1.5, 2, 2, 0.8]),
     S([(162, 7), (183, 15), (207, 26), (233, 38), (257, 49), (280, 58), (300, 65), (310, 69)],
       [1, 2.5, 3, 2.5, 2.5, 2, 2, 0.8]),
     S([(343, 7), (355, 18), (370, 32), (385, 48), (397, 57)], [1, 2.5, 3, 2.5, 0.8]),
     S([(400, 62), (410, 73), (420, 88), (427, 103), (432, 118), (435, 128), (434, 134)], [1, 2.5, 2, 2.5, 3, 2.5, 0.8]),
     D(441, 146, 1, 1),
     S([(553, 7), (557, 20), (560, 35), (563, 50), (568, 65), (572, 77)], [1, 2.5, 2, 2.5, 2.5, 0.8])],
]

PURPLE = [
    # 0
    [],
    # 1
    [],
]

DRAWINGS = WHITE
DRAWINGS_lpink = LPINK
DRAWINGS_purple = PURPLE
ORDER = ["DRAWINGS", "DRAWINGS_lpink", "DRAWINGS_purple"]   # back to front
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_lpink": "#f5c5fc", "DRAWINGS_purple": "#7a4bb0"}
STYLE = "flat"
