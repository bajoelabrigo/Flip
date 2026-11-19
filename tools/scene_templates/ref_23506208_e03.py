"""23506208 E03 (Transición: goteo azul y blanco), drawing by drawing (frames 663 on, 22.100 s, on ones), read by eye
off the grid and written by hand. Sim px. --box 0,0,640,360.
STATUS: drawings 0-2 done (frames 663-665, 22.100-22.167 s); NOT finished. Resume at frame 666 (22.200 s, index 3)
up to about frame 690 (23.0 s): the blue drips grow down over the swimmers, white drips follow inside them (from
about frame 668), then the asparagus shot shows through drips of their own and the white drains away (to ~690).
What is drawn so far: blue drips hang from the top edge (A at the left, D, E and a wide C at the right that joins E
at the top), each with a black line on its left edge and a white highlight stroke inside along it.
Lists (back to front): DRAWINGS_black (the edge lines), DRAWINGS_blue (the drips), DRAWINGS (white highlights;
later the white drips).
Not captured: the logo; the tiny blue speck at the top near x 650-700 px of frame 663."""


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


FRAMES = list(range(663, 666))
TIMES = [round(f / 30.0, 4) for f in FRAMES]

BLUE = [
    # 0  three drips touch down from the top: A at the left, a speck B, C at the right
    [P([(-5, -5), (118, -5), (118, 20), (117, 45), (112, 60), (104, 66), (95, 66), (80, 58), (60, 46), (40, 34),
        (20, 20), (0, 8), (-5, 6)]),
     P([(345, -5), (347, 6), (354, 12), (362, 10), (366, -5)]),
     P([(500, -5), (505, 10), (512, 30), (525, 48), (542, 57), (560, 45), (585, 30), (610, 17), (645, 5), (645, -5)])],
    # 1  A lengthens; D and E come in between; C bulges down over the arm
    [P([(-5, -5), (138, -5), (140, 20), (143, 45), (145, 70), (142, 88), (133, 98), (122, 99), (110, 88), (95, 75),
        (75, 62), (50, 45), (25, 28), (0, 12), (-5, 10)]),
     P([(180, -5), (184, 10), (195, 28), (210, 44), (225, 52), (238, 50), (244, 35), (245, 10), (245, -5)]),
     P([(328, -5), (332, 20), (336, 45), (343, 62), (355, 70), (368, 68), (380, 58), (392, 40), (405, 20), (414, -5)]),
     P([(488, -5), (490, 15), (488, 40), (485, 65), (487, 82), (500, 88), (515, 82), (528, 72), (555, 60), (583, 48),
        (615, 36), (645, 24), (645, -5)])],
    # 2  E and C join at the top round the arm
    [P([(-5, -5), (153, -5), (157, 20), (161, 40), (165, 65), (167, 90), (167, 115), (160, 130), (148, 133),
        (136, 124), (115, 105), (90, 86), (65, 67), (40, 48), (15, 30), (0, 18), (-5, 16)]),
     P([(175, -5), (178, 10), (186, 30), (197, 50), (210, 70), (225, 88), (240, 97), (250, 93), (255, 75), (256, 40),
        (256, -5)]),
     P([(316, -5), (319, 20), (322, 50), (326, 80), (330, 110), (336, 128), (345, 128), (352, 105), (360, 80),
        (375, 55), (389, 40), (405, 32), (422, 30), (440, 36), (452, 48), (458, 70), (461, 96), (466, 112),
        (478, 118), (495, 110), (515, 95), (540, 78), (583, 51), (615, 35), (645, 22), (645, -5)])],
]

BLACK = [
    # 0
    [S([(0, 6), (30, 21), (60, 38), (90, 57)], [1.5, 2, 2, 1]),
     S([(503, 5), (507, 25), (518, 45), (540, 60)], [1.5, 2, 2, 1.5])],
    # 1
    [S([(0, 7), (30, 23), (60, 43), (90, 63), (108, 77)], [1.5, 2, 2, 2, 1]),
     S([(181, 8), (190, 28), (205, 46), (222, 57)], [1.5, 2, 2, 1.5]),
     S([(327, 0), (330, 30), (336, 60)], [1.5, 2, 1.5]),
     S([(485, 0), (485, 30), (481, 60), (484, 85)], [1.5, 2, 2, 1.5])],
    # 2
    [S([(0, 9), (35, 35), (70, 61), (105, 89), (135, 113), (150, 128)], [1.5, 2, 2, 2, 2, 1]),
     S([(175, 5), (185, 30), (198, 55), (212, 76), (230, 95)], [1.5, 2, 2, 2, 1]),
     S([(315, 0), (317, 40), (321, 80), (326, 115), (334, 130)], [1.5, 2, 2, 2, 1]),
     S([(452, 48), (456, 75), (460, 100), (470, 120)], [1.5, 2, 2, 1])],
]

WHITE = [
    # 0
    [S([(0, 10), (30, 25), (60, 42), (85, 58), (95, 64)], [2.5, 3, 3, 2.5, 1]),
     S([(350, 8), (357, 12), (364, 9)], [1, 2, 1]),
     S([(508, 10), (512, 25), (520, 40), (532, 50), (543, 56)], [1, 2.5, 3.5, 3, 1])],
    # 1
    [S([(0, 12), (30, 28), (60, 48), (90, 68), (106, 81)], [2, 3, 3, 2.5, 1]),
     S([(186, 12), (195, 28), (208, 42), (222, 52)], [1, 3, 3, 1]),
     S([(331, 6), (334, 25), (338, 45), (342, 62)], [1, 3, 3, 1]),
     S([(492, 8), (494, 20), (491, 32)], [1, 3, 1])],
    # 2
    [S([(0, 14), (35, 40), (70, 66), (105, 94), (130, 114), (144, 127)], [2, 3, 3.5, 3.5, 3, 1]),
     S([(180, 8), (190, 30), (202, 52), (215, 72), (228, 88)], [1, 3, 3.5, 3, 1]),
     S([(320, 7), (322, 40), (325, 75), (330, 110), (334, 126)], [1, 3, 3, 3, 1]),
     S([(458, 80), (462, 100), (470, 117)], [1, 3, 1])],
]

DRAWINGS = WHITE
DRAWINGS_black = BLACK
DRAWINGS_blue = BLUE
ORDER = ["DRAWINGS_black", "DRAWINGS_blue", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_black": "#161616", "DRAWINGS_blue": "#62b6dd", "DRAWINGS": "#ffffff"}
STYLE = "flat"
