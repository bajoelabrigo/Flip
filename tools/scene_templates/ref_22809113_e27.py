"""22809113 E27 (Electricidad: arcos sueltos -- a short cyan arc flicks in high on the left (49.70), sweeps over the
top as a long thin arc (49.77), runs on round the top right and frays into a jagged knot at its end (49.83), jumps to
the left side as a long jagged arc down to the bottom (49.87), swings round the bottom into a long double arc that
reaches to the right (49.90), breaks into short pieces (49.93) and specks (50.00), gone at 50.03; after a pause the
same sweep plays again in thin white arcs without the cyan (50.37-50.67), gone at 50.70), drawing by drawing:
31 drawings (49.70 s on, every frame of the original; 49.7333, 49.80, 49.9667 and their white copies are holds,
50.0333-50.3333 is empty). Read by eye off the grid and written by hand; the white sweep is the cyan sweep's drawings
taken by reference (same shapes, same places, same holds, 0.6667 s later: checked by overlay). The cyan sweep is a
white core list in front of a cyan rim list (the core widened by 1.2 px) with the cyan halo GLOW; the white sweep
uses the same white core in front of a pale grey edge list (DRAWINGS_edge) with no halo. --box 180,80,420,320 at 2.0
(right end 300,200,440,300 at 3). The dark background, its watermark and the logo are not drawn. Sim px.

STATUS: drawn, overlay-checked (red outline) on every drawing of both sweeps.
Frames: cyan 49.70 (held 49.7333), 49.7667 (held 49.80), 49.8333, 49.8667, 49.90, 49.9333 (held 49.9667), 50.00,
50.0333 gone; white 50.3667 (held 50.40), 50.4333 (held 50.4667), 50.50, 50.5333, 50.5667, 50.60 (held 50.6333),
50.6667, 50.70 gone.
How drawn: each arc and jag is a thin tapered stroke (B, core half-width 0.5-1.8) along its centre line; pieces and
specks are short strokes and small discs.
What is checked: each drawing's outline against its own frame (ref_overlay), the white sweep against its own frames.
Not captured: the soft cyan bloom (GLOW); hair-thin side flicks under ~2 px on the jagged knot (49.83) and the
jagged arc (49.87).
"""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def B(pts, w=0.7, a=0.3, b=0.3):
    """an arc / jag: centre line, half-width w, tapered ends"""
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


TIMES = [round(49.7 + f / 30.0, 4) for f in range(31)]

_C0 = [S([(197, 129), (203, 121), (210, 114), (218, 107), (225, 101), (230, 97)], [0.5, 1.8, 1.6, 1.2, 0.8, 0.3]),
       B([(182, 150), (181, 165)], 0.4)]

_C2 = [B([(209, 116), (218, 106), (226, 100), (240, 91), (250, 87), (258, 84), (269, 81), (283, 83), (297, 84),
          (311, 87), (322, 91), (327, 94)], 0.7),
       B([(242, 96), (254, 91), (267, 85)], 0.9),
       B([(285, 75), (293, 74)], 0.8),
       S([(316, 89), (322, 91), (327, 94)], [0.5, 1.4, 0.4])]

_C6 = [B([(283, 214), (283, 217)], 0.8), B([(294, 212), (293, 225)], 0.8), B([(292, 240), (296, 244)], 1.0),
       B([(301, 236), (301, 239)], 0.8), B([(295, 252), (300, 256)], 0.9), B([(311, 252), (315, 254)], 0.8),
       B([(314, 258), (315, 261)], 0.8), B([(322, 252), (326, 256)], 1.1), B([(329, 265), (339, 266)], 1.1),
       D(325, 267, 0.6, 0.6), B([(365, 265), (371, 263)], 1.1), D(382, 260, 0.6, 0.6),
       B([(375, 276), (381, 275)], 0.7), B([(352, 279), (359, 279)], 0.7), B([(400, 255), (406, 252)], 0.9),
       B([(397, 260), (402, 258)], 0.8), D(410, 259, 0.5, 0.5), D(412, 248, 0.5, 0.5)]

_CYAN = [
    # 0 49.70 a short thick arc high on the left
    list(_C0),
    # 1 49.73 (held)
    list(_C0),
    # 2 49.77 a long thin arc over the top
    list(_C2),
    # 3 49.80 (held)
    list(_C2),
    # 4 49.83 it runs on round the top right and frays into a jagged knot
    [B([(237, 91), (250, 85), (260, 82), (275, 80), (290, 80), (302, 82), (312, 86), (322, 92), (330, 100), (338, 107),
        (344, 113), (349, 121)], 0.7),
     B([(349, 121), (347, 128), (344, 133), (338, 131)], 1.0),
     B([(338, 124), (340, 132), (338, 145)], 1.0),
     B([(345, 132), (350, 140), (353, 147)], 0.7),
     S([(352, 147), (355, 148), (357, 150)], [0.5, 1.2, 0.4])],
    # 5 49.87 a long jagged arc down the left side to the bottom
    [B([(336, 137), (340, 140), (345, 144), (337, 150), (332, 155), (325, 155), (322, 165), (320, 172), (315, 177),
        (309, 179), (302, 182), (297, 185), (289, 186), (285, 191), (285, 200), (289, 206), (292, 209), (291, 217),
        (294, 227), (296, 235), (300, 242), (302, 250), (309, 255), (317, 259), (327, 261), (332, 262)], 1.2),
     B([(282, 232), (288, 245)], 0.6), B([(315, 252), (330, 260)], 0.7), B([(322, 263), (330, 265)], 0.6),
     B([(286, 178), (288, 186)], 0.5), B([(292, 207), (296, 211)], 0.6)],
    # 6 49.90 it swings round the bottom into a long double arc to the right
    [B([(281, 200), (283, 212), (286, 225), (290, 232), (296, 239), (302, 245), (309, 250), (315, 252), (322, 255)],
       0.8),
     B([(295, 200), (294, 215), (291, 222), (297, 230), (300, 237), (307, 242), (311, 247)], 0.8),
     B([(295, 252), (302, 257), (311, 262), (322, 265), (340, 266), (355, 266), (364, 264), (380, 262), (395, 259),
        (405, 255), (415, 252)], 0.9),
     B([(350, 277), (370, 272), (390, 267), (407, 260)], 0.6),
     D(305, 255, 2.5, 1.8), B([(364, 264), (366, 262)], 1.0), B([(392, 262), (402, 256)], 1.0)],
    # 7 49.93 short pieces
    list(_C6),
    # 8 49.97 (held)
    list(_C6),
    # 9 50.00 specks
    [B([(291, 241), (296, 244)], 0.8), D(292, 221, 0.5, 0.5), B([(335, 266), (338, 266)], 0.6), D(326, 269, 0.5, 0.5),
     B([(340, 279), (343, 280)], 0.7), B([(367, 266), (370, 264)], 0.6), D(399, 259, 0.5, 0.5),
     D(406, 254, 0.5, 0.5)],
]

_EMPTY = [[] for _ in range(10)]          # 50.0333-50.3333 nothing on screen


def _rim(items, by=1.2):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


# the white sweep (50.3667-50.6667) repeats the cyan drawings 20 frames later; 50.70 gone
DRAWINGS_core = [list(d) for d in _CYAN] + _EMPTY + [list(d) for d in _CYAN] + [[]]
DRAWINGS = [_rim(d) for d in _CYAN] + _EMPTY + [[] for _ in _CYAN] + [[]]               # cyan rim, first sweep
DRAWINGS_edge = [[] for _ in _CYAN] + _EMPTY + [_rim(d, 0.6) for d in _CYAN] + [[]]     # grey edge, white sweep

COLOURS = {"DRAWINGS": "#2ad8e8", "DRAWINGS_edge": "#d6dcdc", "DRAWINGS_core": "#f6ffff"}
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)
