"""7808697 e20 (a ring of small puffs that breaks into a dotted ring and drifts apart), drawing by drawing: 11
drawings (27.0 s on, the catalog's bottom-middle tile, read every 0.1 s), read by eye off a grid of the tile (box
235,248 - 405,360, scale 1.4) and written by hand. Sim px of a FULL 640x360 frame: the tile (213x120 sim px, corner
at sim (213, 240)) is scaled up 3x, x_full = (x - 213) * 3, y_full = (y - 240) * 3. White puffs: the ring (centre
read at tile sim (324, 298)) is a chain of small round puffs, read one by one as (angle, size) round it; it spreads
a little, the puffs shrink and drop out, the left and bottom ones last, until a few specks are left (the whole
piece - a puff that opens into this ring - loops every 2.6 s in the catalog; only the dotted-ring stage, not shown
solo anywhere else, is drawn)."""

import math

STYLE = "flat"
COLOURS = {"DRAWINGS": "#f3fbfd"}

TIMES = [27.0, 27.1, 27.2, 27.3, 27.4, 27.5, 27.6, 27.7, 27.8, 27.9, 28.0]

_C = (324, 298)   # tile sim px


def DOTS(rx, ry, dots):
    """Puffs round the centre: (angle in degrees, 0 = right, 90 = down; radius), ring radii rx, ry - tile sim px."""
    cx, cy = (_C[0] - 213) * 3, (_C[1] - 240) * 3
    return [("d", cx + rx * 3 * math.cos(math.radians(a)), cy + ry * 3 * math.sin(math.radians(a)), s * 3, s * 3 * 0.9, 0.0)
            for a, s in dots]


DRAWINGS = [
    # 0  a close chain of puffs
    DOTS(41, 38, [(0, 6), (20, 6), (40, 5), (60, 6), (80, 6), (100, 7), (120, 7), (140, 6), (160, 7), (180, 7),
                  (200, 6), (220, 6), (240, 5), (260, 5), (280, 5), (300, 4), (320, 5), (340, 6)]),
    # 1
    DOTS(42, 39, [(0, 5), (25, 5), (50, 4), (75, 5), (95, 6), (115, 6), (140, 5), (165, 6), (185, 6), (205, 5),
                  (230, 4), (260, 3), (285, 4), (310, 3), (335, 5)]),
    # 2  gaps open, the top thins first
    DOTS(43, 40, [(5, 4), (30, 3), (60, 3), (85, 4), (110, 5), (135, 4), (160, 5), (180, 6), (200, 5), (235, 3),
                  (270, 2.5), (300, 3), (330, 3), (350, 4)]),
    # 3
    DOTS(44, 41, [(0, 4), (25, 3), (55, 2.5), (85, 4), (110, 4), (140, 3), (170, 4), (185, 5), (205, 4), (250, 2),
                  (285, 2), (320, 2.5), (345, 3.5)]),
    # 4  a dotted ring
    DOTS(45, 42, [(10, 3), (40, 2.5), (80, 3.5), (110, 3), (150, 2.5), (178, 5), (190, 4), (210, 3.5), (240, 2),
                  (300, 2), (335, 3)]),
    # 5
    DOTS(46, 43, [(15, 3), (50, 2), (85, 3), (120, 2.5), (175, 4.5), (190, 3.5), (215, 2.5), (300, 1.5), (340, 2.5)]),
    # 6
    DOTS(47, 44, [(20, 2.5), (60, 2), (88, 3), (125, 2), (178, 4), (195, 3), (225, 2), (345, 2)]),
    # 7
    DOTS(48, 45, [(25, 2), (90, 2.5), (130, 1.5), (180, 3.5), (200, 2.5), (230, 1.5), (350, 1.5)]),
    # 8  the last puffs on the left and bottom
    DOTS(49, 46, [(95, 2), (180, 3), (200, 2), (240, 1.5), (15, 1.5)]),
    # 9
    DOTS(50, 47, [(100, 1.5), (182, 2.5), (205, 1.5), (245, 1), (20, 1)]),
    # 10  specks
    DOTS(51, 48, [(185, 2), (210, 1.2), (250, 0.8), (25, 0.8)]),
]
