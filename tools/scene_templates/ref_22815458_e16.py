"""22815458 E16 (Explosión: arcos eléctricos -- a short jagged electric arc flickers on near the ground, grows into
long crackling arcs that zigzag sideways and climb up the frame, each drawing a new shape, then breaks into a few short
pieces up high and is gone), drawing by drawing: 8 drawings at 24 drawings/s (38.6 s on; frame 1163 is a hold), read
by eye off the grid and written by hand. Thin white strokes (hw about 1, tapered ends) with faint thinner side-arcs
(hw 0.35; in the reference they are dimmer grey); the cyan list is the same strokes a little fatter (the cyan edge),
and a wide soft cyan glow. --box 200,60,440,290. Sim px.

White repeat (flat white lines, no glow) at 39.07-39.37 s, same family; not drawn here."""


def S(pts, hws):
    return ("s", pts, hws)


def A(pts, hw=1.0):
    """A bolt segment: a polyline with the same half-width, thin at both ends."""
    return S(pts, [hw * 0.5] + [hw] * (len(pts) - 2) + [hw * 0.5])


def G(pts):
    """A faint grey side-arc."""
    return S(pts, [0.35] * len(pts))


FR = [1158, 1159, 1160, 1161, 1162, 1164, 1165, 1166]
TIMES = [round(f / 30.0, 4) for f in FR]

DRAWINGS_white = [
    # 0  a short jagged arc near the ground
    [A([(302, 278), (308, 270), (313, 271), (317, 273), (323, 273), (328, 273), (330, 278), (338, 278), (344, 275)])],
    # 1  it stretches out to the left with a step down in the middle
    [A([(258, 258), (274, 259), (289, 259), (299, 257), (302, 275), (312, 270), (324, 269), (331, 265), (339, 269),
        (358, 273)], 1.2)],
    # 2  the arc climbs in a zigzag
    [A([(255, 254), (267, 239), (275, 223), (294, 219), (302, 240), (325, 233), (332, 240), (342, 250), (355, 260),
        (363, 264), (380, 260)], 1.2),
     A([(355, 258), (358, 246), (367, 244)], 1.0),
     G([(257, 245), (270, 249), (276, 232)])],
    # 3  long arcs crawl right and up, with a branch hanging down
    [A([(221, 207), (232, 214), (241, 221), (262, 215), (281, 211), (289, 212), (305, 219), (318, 222), (328, 215), (333, 204), (335, 194),
        (343, 196), (355, 202), (374, 202), (371, 221), (385, 224), (403, 226), (410, 231)], 1.2),
     A([(371, 221), (369, 236), (372, 242), (358, 246), (339, 253)], 1.2),
     A([(358, 246), (356, 256), (356, 266)], 0.8),
     G([(285, 204), (290, 201), (305, 203), (307, 214), (296, 220), (305, 230), (316, 227)])],
    # 4  a big crackling arc over the middle of the frame
    [A([(212, 154), (226, 155), (234, 166), (240, 175), (240, 190), (240, 205)], 1.3),
     A([(236, 160), (240, 152), (250, 165), (262, 182), (285, 176), (312, 157), (318, 170), (330, 189), (337, 170),
        (346, 151), (350, 144), (365, 152), (385, 163), (400, 178), (410, 190), (415, 225)], 1.3),
     A([(335, 219), (337, 206), (345, 215), (356, 215), (368, 197)], 1.1),
     A([(372, 204), (385, 204), (388, 198)], 1.0),
     A([(386, 204), (392, 215), (393, 228), (392, 242)], 1.1),
     A([(325, 240), (332, 240)], 0.8),
     G([(318, 150), (322, 160), (328, 168)]), G([(345, 155), (350, 175), (348, 195), (352, 210)])],
    # 5  it jumps up: a zigzag at the left, a tall loop at the right, a little cross below
    [A([(225, 145), (230, 137), (238, 142), (243, 155), (250, 138), (258, 135), (263, 145), (273, 155), (286, 159),
        (291, 157), (293, 175)], 1.2),
     A([(320, 165), (326, 154), (326, 118), (338, 105), (348, 115), (360, 125), (373, 120), (376, 135), (371, 147),
        (368, 167), (372, 175), (380, 178), (393, 181), (408, 186), (425, 175)], 1.2),
     A([(403, 162), (415, 165)], 1.0),
     A([(320, 203), (330, 200), (338, 195)], 0.8), A([(326, 205), (327, 215)], 0.8),
     G([(352, 120), (360, 140), (372, 160), (378, 178)])],
    # 6  higher still, in three arcs
    [A([(242, 104), (252, 102), (262, 103), (265, 110), (265, 128), (272, 135), (280, 133), (295, 115)], 1.2),
     A([(246, 115), (243, 121), (242, 128)], 0.8),
     A([(297, 95), (307, 100), (315, 115), (320, 108), (328, 105), (342, 103), (350, 108), (357, 108)], 1.1),
     A([(373, 88), (378, 85), (374, 98), (378, 120), (380, 133), (388, 123), (400, 135), (410, 140), (420, 146)],
       1.2),
     A([(403, 163), (400, 170), (403, 178), (401, 186), (402, 193)], 1.0),
     A([(327, 181), (327, 186)], 0.8),
     G([(380, 120), (395, 140), (408, 150)])],
    # 7  broken pieces at the top, one bit at the right; then nothing
    [A([(255, 95), (268, 93), (278, 86), (283, 90), (288, 95), (303, 81), (313, 83), (328, 87), (333, 78)], 1.1),
     A([(266, 101), (278, 104), (288, 105)], 1.0),
     A([(355, 80), (362, 86), (368, 93), (378, 92)], 1.0), A([(377, 101), (379, 104)], 0.8),
     A([(398, 106), (401, 112), (403, 118)], 0.8),
     A([(413, 158), (410, 165), (410, 173)], 1.0)],
]


def _cyan(items):
    """The cyan list: the same strokes a little fatter (the cyan edge of each bolt)."""
    return [("s", it[1], [w * 1.4 + 0.8 for w in it[2]]) for it in items]


DRAWINGS = [_cyan(d) for d in DRAWINGS_white]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 18, 0.55)
