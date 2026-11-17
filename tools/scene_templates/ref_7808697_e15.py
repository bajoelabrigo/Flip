"""7808697 e15 (a puff that blows open into a thin ring of puffs, then into specks), drawing by drawing: 14 drawings
(30.45 s on, the catalog's bottom-left tile, read every 0.1 s), read by eye off a grid of the tile (box 30,245 -
180,360, scale 1.6) and written by hand. Sim px of a FULL 640x360 frame: the tile (213x120 sim px, corner at sim
(0, 240)) is scaled up 3x, x_full = (x - 0) * 3, y_full = (y - 240) * 3; `_T` does that for the numbers typed in tile
sim px. Plain white, no shading: a small bumpy puff in the middle swells, a hole opens in it and widens until it is
a thin ring of puffs, the ring breaks into crumbs and the crumbs into specks that fade (the tile loops at 32.45 s)."""

import math

from ref_7808697_kit import D, HD

STYLE = "flat"
COLOURS = {"DRAWINGS": "#ffffff"}

TIMES = [30.45, 30.55, 30.65, 30.75, 30.85, 30.95, 31.05, 31.15, 31.25, 31.35, 31.45, 31.55, 31.65, 31.75]

_C = (105, 300)          # the ring's centre in the tile, sim px (read off the grid; it does not move)


def _T(v):
    return v * 3


def PUFF(r, n, b, hole=0.0, hb=0.0, a0=0.0):
    """A bumpy disc round the centre: body of radius r with n bumps of radius b on its edge, and a hole of radius
    `hole` with n bumps of radius hb biting into its inner edge (all read off the grid in tile sim px)."""
    cx, cy = _T(_C[0]), _T(_C[1] - 240)
    out = [D(cx, cy, _T(r), _T(r))]
    out += [D(cx + _T(r) * math.cos(a0 + 2 * math.pi * k / n), cy + _T(r) * math.sin(a0 + 2 * math.pi * k / n), _T(b), _T(b))
            for k in range(n)]
    if hole:
        out.append(HD(cx, cy, _T(hole), _T(hole)))
        out += [HD(cx + _T(hole) * math.cos(0.3 + a0 + 2 * math.pi * k / n),
                   cy + _T(hole) * math.sin(0.3 + a0 + 2 * math.pi * k / n), _T(hb), _T(hb)) for k in range(n)]
    return out


def CRUMBS(r, dots):
    """The broken ring: crumbs at (angle in degrees, 0 = right, 90 = down; radius) round the centre."""
    cx, cy = _T(_C[0]), _T(_C[1] - 240)
    return [D(cx + _T(r) * math.cos(math.radians(a)), cy + _T(r) * math.sin(math.radians(a)), _T(s), _T(s * 0.8))
            for a, s in dots]


DRAWINGS = [
    # 0  a small bumpy puff
    PUFF(7, 7, 2.2),
    # 1
    PUFF(11, 9, 3),
    # 2
    PUFF(17, 11, 4),
    # 3  a pinhole opens in the middle
    PUFF(23, 13, 4.5, hole=2),
    # 4
    PUFF(27, 15, 4.5, hole=9, hb=2),
    # 5  the hole widens
    PUFF(30, 16, 4.5, hole=17, hb=3),
    # 6
    PUFF(31, 17, 4, hole=22, hb=3),
    # 7  a ring of puffs
    PUFF(34, 19, 3.5, hole=27, hb=2.5),
    # 8  thin, its edge breaking up
    PUFF(37, 22, 2.5, hole=33, hb=1.5) + CRUMBS(40, [(10, 1.5), (70, 1.2), (150, 1.5), (200, 1.2), (260, 1.4), (320, 1.2)]),
    # 9
    PUFF(38, 24, 2, hole=35, hb=1.2) + CRUMBS(41, [(30, 1.2), (110, 1.4), (175, 1.2), (240, 1.4), (300, 1.2)]),
    # 10  the ring breaks into crumbs
    CRUMBS(39, [(0, 2.5), (18, 2), (35, 2.5), (55, 2), (75, 2.5), (95, 2.5), (115, 2), (135, 2.5), (155, 2.5),
                (175, 3), (195, 2.5), (215, 2), (240, 2), (262, 2.5), (285, 2), (310, 2.5), (335, 2)]),
    # 11
    CRUMBS(40, [(5, 2), (30, 1.8), (60, 2), (90, 2.2), (120, 1.8), (150, 2), (172, 2.5), (200, 2), (230, 1.6),
                (262, 2), (290, 1.6), (320, 2), (345, 1.6)]),
    # 12  specks
    CRUMBS(42, [(10, 1.4), (45, 1.2), (85, 1.5), (125, 1.2), (165, 1.6), (205, 1.2), (250, 1.4), (290, 1.1),
                (330, 1.3)]),
    # 13
    CRUMBS(44, [(20, 1), (80, 1.1), (150, 1), (200, 1.2), (260, 1), (320, 0.9)]),
]
