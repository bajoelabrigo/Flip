"""28720706 E07 (Explosión: anillo de humo -- two thin streaks shoot in from the sides, meet in a spiky flash, the
flash opens into an oval ring with tails, the ring swells into a wide lumpy cloud drawn only as an outline with cell
walls inside, then thins to broken lines and goes out), drawing by drawing: 8 drawings every 1/30 s (38.0667 s on),
read by eye off the grid and written by hand as P outlines, holes and strokes. Drawn from the flat white copy
(«NO GLOW», right); the glow copy (left) is the same drawing in magenta/pink with a magenta glow (GLOW_COPY).
--box 335,115,595,240. Sim px."""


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


TIMES = [round(38.0667 + k / 30.0, 4) for k in range(8)]

DRAWINGS = [
    # 0 two thin streaks
    [S([(364, 212), (372, 206), (385, 200)], [0.8, 2, 0.8]), S([(568, 162), (578, 157), (585, 153)], [0.8, 2, 0.8])],
    # 1 they shoot in
    [P([(363, 213), (380, 203), (398, 198), (410, 196), (430, 190), (445, 183), (460, 178), (440, 190), (420, 200),
        (400, 205), (380, 208)]),
     P([(518, 180), (535, 175), (550, 170), (565, 160), (560, 170), (545, 177), (530, 181)])],
    # 2 a spiky flash where they meet
    [P([(368, 203), (395, 193), (420, 186), (437, 170), (445, 160), (460, 165), (475, 158), (490, 162), (500, 170),
        (530, 170), (560, 165), (577, 172), (550, 180), (520, 185), (500, 190), (495, 198), (480, 196), (470, 202),
        (458, 195), (440, 197), (420, 200), (400, 205), (385, 207)])],
    # 3 an oval ring, thick underneath, with tails
    [D(487, 175, 60, 40), HD(487, 172, 53, 33),
     S([(362, 176), (395, 178), (425, 180)], [0.8, 2, 1.0]), S([(555, 168), (575, 172), (590, 176)], [1.0, 2, 0.8])],
    # 4 a wide lumpy cloud drawn as an outline with cell walls
    [P([(368, 186), (381, 148), (410, 136), (460, 128), (502, 132), (535, 140), (560, 148), (585, 165), (589, 190),
        (577, 211), (535, 215), (485, 217), (435, 215), (397, 211), (377, 202)]),
     HP([(392, 170), (400, 150), (420, 142), (435, 150), (430, 170), (415, 185), (398, 190)]),
     HP([(452, 150), (470, 138), (500, 140), (512, 152), (505, 170), (480, 178), (458, 170)]),
     HP([(528, 160), (545, 148), (570, 152), (582, 170), (578, 195), (555, 205), (535, 195), (525, 178)]),
     HP([(440, 200), (460, 190), (490, 188), (512, 195), (500, 207), (470, 210), (445, 208)]),
     HP([(388, 200), (405, 196), (420, 202), (405, 207)])],
    # 5 only the outer line, broken
    [S([(372, 186), (380, 152), (405, 140), (438, 140), (465, 134), (497, 132), (538, 140), (572, 157), (584, 190),
       (572, 211), (538, 207), (488, 210), (455, 215), (422, 223), (388, 211), (372, 186)],
       [2, 2.5, 2, 1.5, 1.0, 1.5, 2, 2.5, 2.5, 2.5, 2, 1.5, 2, 2.5, 2.5, 2]),
     S([(455, 175), (490, 160), (520, 170)], [0.5, 1.0, 0.5])],
    # 6 fragments
    [S([(372, 190), (375, 160), (395, 143), (420, 138)], [0.8, 1.5, 1.2, 0.5]),
     S([(395, 212), (420, 220), (440, 222)], [1.0, 2, 1.0]), S([(470, 214), (490, 212), (505, 208)], [1.0, 2, 1.0]),
     S([(560, 150), (580, 170), (585, 195)], [0.5, 1.0, 0.5]), S([(540, 210), (565, 210)], [0.5, 1.5])],
    # 7 last threads
    [S([(375, 175), (380, 155), (395, 145)], [0.4, 0.7, 0.4]), S([(470, 214), (495, 212)], [0.5, 0.8]),
     S([(575, 205), (585, 190)], [0.4, 0.6])],
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
# the glow copy of the pack (left): magenta body, magenta glow
COLOURS_GLOW_COPY = {"DRAWINGS": "#ff69e1"}
GLOW_COPY = ("#7d0059", 8, 0.8)
