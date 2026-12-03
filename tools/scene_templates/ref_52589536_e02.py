"""52589536 E02 (Redes: cinta morada envato, top of the CENTRE pane of the three-pane split screen -- the footage is
not drawn), drawing by drawing, read by eye off the grid and written by hand. Sim px. 24 fps, on ones.
--box 230,20,430,140.
STATUS: done -- 30 drawings: the flame entrance 216-228 on ones, the hold 230-291 (one body, read at 230, 260, 290;
the slight bob ignored; drawings at 245/258/271/284 only for the drifting specks), the swell and shrink 292-305 (every other frame to 302, then on ones), specks 306-307, empty
from 308. Read at 2.2-3x grid crops; checked twice with the red outline on the reference; accepted at about +-5 px.
NOTE: the violet envato band is at the top of the CENTRE pane (x 213-427 sim), as the LIST says -- not the left pane
(the left pane holds E03, the orange triangle).
What happens: three clusters of small violet flame licks with white inner edges pop up in mid-air at y ~112-133
(x ~255-288, 321-335, 386-409; 216), rise into wavy licks (217-218, the right one hooks over), stand as three flame
columns up to y ~58 (219), their tops slant into wedges that reach towards each other (220-221) and merge into a
flaming band on three legs with the envato mark (222-223); the front face fills in (224) and the band is set (225)
with a flame tail curling off its right end (225-228). Hold: a violet 3D band seen from above -- arched top edge from
261,57 up to 325,42.5 and down to 378,57, straight sides to y 89, a curved bottom edge down to y 110 at the centre;
the darker top face (envato mark as a HOLE, x 289-353, y 47-62) meets the lighter front face along a curve from 262,61
down to 317,72.5 and up to 378,61 (the pale inner rim curve between them is counted in the faces). Exit: it swells
(292-300, to x ~247-391, y ~35-120), shrinks back (302-303), tilts ~12-15 deg clockwise as it shrinks (304-305) to a
speck (306-307), gone at 308 (12.83 s).
The LIST is right on the place but the flames start in mid-air at y ~112-133 sim (336-400 in 1080p, not 90-230),
the swell starts at 292 (12.17 s, not 12.42) and the last speck is at 307 (gone 12.83 s, not 12.75).
Lists: DRAWINGS_top (#6a40e0, the darker top face, from 225), DRAWINGS (#7b52f0, the flames 216-224 -- the flaming
band of 222-224 drawn in one colour -- and the lighter front face from 225, the tail and the specks). Back to front.
Text (TITLES, front): «LINK TO» white brush caps (dark purple outline/shadow not modelled), centred 318,87, caps
y ~76-99 (bigger than the LIST's 46 px in 1080p: ~20-23 sim px, letters uneven), letters pop 9.33-9.5;
«yourwebsite.com» dark purple lowercase under it, centred 321,105 (y ~97-113); both shrink out with the band
(t_out 12.71).
Not captured: the soft lilac glow halo round the band, the pale inner rim curve as its own colour (split between the
faces), the white rims on the band's sides and the corner ticks (counted as body), the white inner edges of the flame
licks, the white specks drifting round during the hold, the slight bob of the hold.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («LINK TO») is not copied: the titles say «ENLACE
A» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line widths
(measured with PIL on the same font). Everything above about the text describes the reference. yourwebsite.com is
kept."""
import math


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


# the band on the hold (read on 260): the top face (with the envato mark as a hole) and the front face, which meet
# along the middle of the pale inner rim curve
_TOP = [(261, 57), (270, 52), (278, 49), (294, 45), (309, 43), (325, 42.5), (340, 43), (352, 45), (363, 49),
        (371, 53), (378, 57), (377, 61), (370, 63), (358, 66), (345, 70), (330, 72), (317, 72), (304, 72), (290, 70),
        (278, 66), (268, 63), (262, 61)]
_ENVATO = [(289, 50), (300, 48), (352, 47), (353, 54), (352, 61), (300, 62), (289, 61)]
_FRONT = [(262, 61), (268, 63), (278, 66), (290, 70), (304, 72), (317, 72.5), (330, 72), (345, 70), (358, 66),
          (370, 63), (378, 61), (378, 75), (378, 89), (372, 96), (363, 102), (352, 106), (340, 109), (325, 110),
          (309, 109), (294, 106), (278, 101), (270, 96), (263, 89), (262, 75)]


def _tf(pts, cx, cy, sx, sy, ang):
    a = math.radians(ang)
    ca, sa = math.cos(a), math.sin(a)
    out = []
    for x, y in pts:
        u, v = (x - 319.5) * sx, (y - 76.25) * sy
        out.append((round(cx + u * ca - v * sa, 1), round(cy + u * sa + v * ca, 1)))
    return out


def BTOP(cx=319.5, cy=76.25, sx=1.0, sy=1.0, ang=0.0):
    """The band's top face (our hold drawing) moved to centre cx, cy, scaled sx, sy and turned ang degrees."""
    return [P(_tf(_TOP, cx, cy, sx, sy, ang)), HP(_tf(_ENVATO, cx, cy, sx, sy, ang))]


def BFRONT(cx=319.5, cy=76.25, sx=1.0, sy=1.0, ang=0.0):
    return [P(_tf(_FRONT, cx, cy, sx, sy, ang))]


FRAMES = [216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 230, 245, 258, 271, 284, 292, 294, 296, 298, 300, 302, 303,
          304, 305, 306, 307, 308]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS_top = [
    # 0  (216)
    [],
    # 1  (217)
    [],
    # 2  (218)
    [],
    # 3  (219)
    [],
    # 4  (220)
    [],
    # 5  (221)
    [],
    # 6  (222)
    [],
    # 7  (223)
    [],
    # 8  (224)
    [],
    # 9  (225) the top face is set
    BTOP(),
    # 10  (226)
    BTOP(319.5, 74.5),
    # 11  (227)
    BTOP(),
    # 12  (228)
    BTOP(),
    # 13  (230) the hold (to 291)
    BTOP(),
    # 14-17  (245, 258, 271, 284) the same hold: new drawings only for the drifting white specks (DRAWINGS_edge)
    BTOP(), BTOP(), BTOP(), BTOP(),
    # 18  (292) it starts to swell
    BTOP(320, 75, 1.07, 1.05),
    # 19  (294)
    BTOP(320, 73.5, 1.145, 1.11),
    # 20  (296)
    BTOP(319.5, 75.5, 1.22, 1.17),
    # 21  (298)
    BTOP(318.5, 78, 1.24, 1.24),
    # 22  (300)
    BTOP(319, 76, 1.23, 1.21),
    # 23  (302)
    BTOP(318.5, 75.3, 1.17, 1.18),
    # 24  (303) it shrinks back
    BTOP(321, 78, 1.0, 1.04),
    # 25  (304) small and tilting
    BTOP(323, 79, 0.62, 0.6, 12),
    # 26  (305)
    BTOP(324, 80, 0.22, 0.24, 15),
    # 27  (306)
    [],
    # 28  (307)
    [],
    # 29  (308)
    [],
] # end DRAWINGS_top

DRAWINGS = [
    # 0  (216) three clusters of little violet flame licks pop up in mid-air
    [P([(256, 131), (255, 125), (257, 119), (259, 114), (262, 119), (266, 123), (270, 121), (274, 116), (279, 112),
        (282, 118), (284, 124), (288, 127), (288, 132), (272, 133), (260, 133)]),
     P([(321, 132), (322, 126), (327, 121), (333, 118), (335, 125), (334, 131), (328, 134)]),
     P([(386, 131), (387, 124), (390, 118), (392, 112), (396, 119), (400, 116), (404, 111), (406, 118), (409, 126),
        (408, 132), (396, 134)])],
    # 1  (217) they rise as wavy licks
    [S([(262, 93), (259, 100), (261, 108), (259, 116), (261, 124), (264, 130)], [0.8, 2.5, 3.5, 4.5, 5, 5]),
     S([(285, 91), (280, 99), (282, 107), (279, 115), (281, 123), (283, 130)], [0.8, 2.5, 3.5, 4.5, 5, 5]),
     D(273, 129, 16, 5),
     S([(334, 102), (330, 110), (332, 118), (329, 125), (331, 131)], [0.8, 2.5, 3.5, 4.5, 5]), D(330, 130, 8, 4),
     S([(392, 91), (388, 99), (391, 107), (389, 115), (392, 123), (394, 130)], [0.8, 2.5, 3.5, 4.5, 5, 5]),
     S([(408, 98), (404, 106), (406, 114), (404, 122), (406, 130)], [0.8, 2.5, 3.5, 4, 4]), D(399, 129, 13, 5)],
    # 2  (218) taller; the right one hooks over at the top
    [S([(259, 81), (256, 90), (260, 100), (258, 110), (260, 120), (263, 130)], [0.8, 2.5, 4, 5, 5.5, 5]),
     S([(281, 81), (277, 90), (281, 100), (278, 110), (281, 120), (284, 130)], [0.8, 2.5, 4, 5, 5.5, 5]),
     D(272, 128, 17, 5),
     S([(333, 87), (330, 96), (334, 105), (331, 114), (330, 123), (331, 131)], [0.8, 2.5, 3.5, 4.5, 5, 5]),
     D(330, 130, 9, 4),
     S([(380, 76), (386, 73), (392, 77), (394, 86), (391, 96), (393, 106), (391, 116), (394, 126), (396, 132)],
       [0.6, 1.5, 2.5, 3.5, 4.5, 5, 5.5, 5.5, 5]),
     S([(408, 92), (404, 100), (407, 110), (405, 120), (408, 130)], [0.8, 2.5, 3.5, 4.5, 4.5]), D(399, 129, 14, 5)],
    # 3  (219) three flame columns
    [P([(256, 128), (254, 115), (256, 100), (255, 85), (256, 70), (257, 58), (262, 66), (266, 80), (267, 95),
        (270, 104), (274, 90), (275, 76), (277, 67), (283, 76), (284, 90), (287, 104), (288, 118), (286, 128),
        (272, 131)]),
     P([(322, 131), (321, 122), (325, 114), (329, 104), (330, 94), (332, 84), (336, 79), (344, 77), (341, 82),
        (338, 90), (338, 100), (337, 110), (340, 118), (343, 126), (340, 133), (330, 134)]),
     P([(379, 74), (386, 73), (390, 78), (394, 74), (400, 72), (404, 80), (408, 88), (410, 100), (412, 112),
        (414, 124), (410, 131), (398, 133), (386, 132), (383, 122), (385, 110), (384, 98), (386, 88), (383, 80)])],
    # 4  (220) their tops slant over into wedges
    [P([(255, 57), (262, 62), (272, 68), (282, 73), (288, 77), (287, 90), (286, 104), (288, 116), (286, 128),
        (276, 131), (262, 130), (256, 122), (254, 108), (255, 94), (253, 80), (254, 68)]),
     P([(321, 82), (332, 79), (344, 75), (357, 71), (350, 78), (342, 84), (338, 92), (338, 102), (337, 112),
        (341, 120), (343, 128), (336, 131), (324, 131), (321, 122), (326, 112), (329, 100), (330, 90), (326, 85)]),
     P([(371, 64), (375, 58), (382, 57), (386, 64), (390, 70), (396, 72), (402, 78), (410, 86), (414, 98),
        (416, 110), (417, 122), (412, 130), (398, 131), (388, 129), (385, 118), (384, 104), (386, 92), (382, 80),
        (376, 72)])],
    # 5  (221) the wedges reach towards each other, a piece of the band shows at the top
    [P([(254, 57), (268, 64), (282, 70), (298, 77), (290, 82), (286, 90), (287, 104), (288, 116), (286, 126),
        (276, 129), (262, 129), (256, 120), (254, 106), (255, 92), (253, 78), (253, 66)]),
     P([(311, 78), (325, 77), (340, 76), (355, 75), (345, 82), (338, 88), (337, 100), (338, 112), (342, 122),
        (341, 130), (328, 132), (318, 130), (316, 120), (322, 110), (325, 98), (327, 88), (318, 84)]),
     P([(290, 58), (298, 53), (312, 52), (312, 60), (302, 64), (292, 63)]),
     P([(351, 58), (358, 52), (368, 51), (376, 56), (388, 60), (400, 62), (410, 68), (416, 80), (418, 95),
        (420, 110), (421, 124), (414, 130), (400, 129), (390, 126), (386, 114), (385, 100), (386, 88), (380, 78),
        (372, 70), (360, 66)])],
    # 6  (222) they merge into a flaming band with three legs; the envato mark shows
    [P([(257, 60), (270, 54), (286, 50), (298, 43), (312, 42), (320, 47), (330, 52), (345, 52), (360, 48), (372, 50),
        (386, 55), (400, 56), (408, 62), (410, 75), (412, 90), (410, 105), (412, 118), (408, 126), (400, 124),
        (392, 124), (386, 114), (383, 100), (380, 88), (372, 82), (360, 82), (350, 84), (346, 94), (344, 106),
        (346, 118), (342, 128), (330, 128), (318, 127), (312, 118), (314, 106), (316, 94), (310, 86), (300, 84),
        (296, 92), (297, 106), (294, 118), (290, 124), (284, 126), (274, 127), (266, 126), (258, 120), (256, 106),
        (255, 90), (254, 74)]),
     HP([(290, 52), (328, 52), (328, 63), (290, 63)])],
    # 7  (223)
    [P([(257, 60), (270, 54), (282, 50), (300, 47), (317, 45), (335, 46), (352, 47), (363, 48), (370, 54), (378, 58),
        (394, 56), (405, 62), (410, 75), (411, 90), (410, 105), (411, 118), (405, 123), (392, 123), (386, 112),
        (382, 98), (376, 88), (366, 86), (360, 92), (359, 106), (356, 118), (350, 127), (336, 127), (322, 127),
        (313, 120), (315, 106), (314, 94), (306, 88), (296, 90), (291, 100), (289, 112), (286, 122), (276, 123),
        (262, 122), (256, 110), (255, 92), (254, 74)]),
     HP([(290, 50), (351, 50), (351, 62), (290, 62)])],
    # 8  (224) the front face fills in, short legs left under it
    [P([(257, 57), (270, 52), (282, 47), (300, 43), (317, 41), (336, 43), (355, 45), (363, 53), (372, 58), (382, 61),
        (392, 60), (401, 61), (409, 68), (411, 80), (411, 95), (411, 108), (410, 115), (400, 116), (392, 112),
        (386, 106), (372, 108), (360, 108), (348, 106), (344, 112), (344, 122), (336, 125), (320, 124), (308, 124),
        (306, 112), (300, 107), (290, 108), (286, 114), (285, 121), (278, 124), (266, 124), (258, 120), (256, 108),
        (255, 90), (254, 72)]),
     HP([(288, 51), (352, 51), (352, 64), (288, 64)])],
    # 9  (225) the band is set; a flame tail curls off its right end, a drip under the left
    BFRONT() + [S([(372, 58), (390, 60), (402, 64), (408, 74), (408, 86), (404, 96), (398, 100)],
                  [5, 5, 4.5, 4, 3, 2, 1]), S([(276, 100), (278, 106)], [2, 1])],
    # 10  (226)
    BFRONT(319.5, 74.5) + [S([(372, 58), (388, 60), (400, 64), (408, 72), (406, 82), (402, 88)],
                             [4.5, 4.5, 4, 3, 2, 1])],
    # 11  (227)
    BFRONT() + [S([(372, 56), (385, 58), (396, 62), (403, 70), (404, 80), (400, 88)], [4, 4, 3.5, 3, 2, 1])],
    # 12  (228) a last flick of the tail
    BFRONT() + [S([(377, 66), (386, 64), (393, 60), (398, 58)], [3, 2.5, 1.5, 0.6])],
    # 13  (230) the hold (to 291)
    BFRONT(),
    # 14-17  (245, 258, 271, 284) the same hold: new drawings only for the drifting white specks (DRAWINGS_edge)
    BFRONT(), BFRONT(), BFRONT(), BFRONT(),
    # 18  (292) it starts to swell
    BFRONT(320, 75, 1.07, 1.05),
    # 19  (294)
    BFRONT(320, 73.5, 1.145, 1.11),
    # 20  (296)
    BFRONT(319.5, 75.5, 1.22, 1.17),
    # 21  (298)
    BFRONT(318.5, 78, 1.24, 1.24),
    # 22  (300)
    BFRONT(319, 76, 1.23, 1.21),
    # 23  (302)
    BFRONT(318.5, 75.3, 1.17, 1.18),
    # 24  (303) it shrinks back
    BFRONT(321, 78, 1.0, 1.04),
    # 25  (304) small and tilting
    BFRONT(323, 79, 0.62, 0.6, 12),
    # 26  (305)
    BFRONT(324, 80, 0.22, 0.24, 15),
    # 27  (306) a speck
    [D(323, 80.5, 5, 3, 15)],
    # 28  (307)
    [D(322, 81, 1.5, 1)],
    # 29  (308)
    [],
] # end DRAWINGS

# --- The bright white edges (DRAWINGS_edge, white, in front, with the lilac halo as its glow) ---------------------
# On the band: the white rims down its two sides, the pale inner curve where the top face meets the front face and the
# thin white line along the bottom edge, read on the hold and moved with the band like its faces. In the entrance: the
# lit left side and tip of each lick, read drawing by drawing.
_EDGES = [([(263, 60), (263, 75), (264, 90)], [1.2, 1.8, 1.2]),
          ([(377, 60), (377, 75), (377, 90)], [1.2, 1.8, 1.2]),
          ([(264, 63), (280, 68), (300, 72), (320, 74), (340, 72), (360, 67), (375, 63)], [0.8, 1.5, 2, 2, 2, 1.5, 0.8]),
          ([(266, 93), (280, 102), (300, 108), (320, 111), (340, 109), (360, 103), (375, 94)], [0.5, 1, 1, 1, 1, 1, 0.5])]


def BEDGE(cx=319.5, cy=76.25, sx=1.0, sy=1.0, ang=0.0):
    return [S(_tf(p, cx, cy, sx, sy, ang), [h * min(sx, sy) ** 0.5 for h in w]) for p, w in _EDGES]


def _dots(pts, r=1.6):
    return [D(x, y, r, r) for x, y in pts]


DRAWINGS_edge = [
    # 0  (216) the white tips of the three clusters
    [S([(262, 118), (265, 124)], [1.2, 1.2]), S([(276, 119), (282, 122), (278, 126)], [1, 1.8, 1]),
     S([(328, 124), (332, 129)], [1.2, 1.2]), S([(398, 116), (402, 122), (397, 128)], [0.8, 1.8, 1]),
     S([(406, 117), (405, 125)], [0.8, 1.4])],
    # 1  (217) the lit left sides of the wavy licks
    [S([(259, 98), (258, 108), (260, 118)], [0.6, 1.6, 1.2]), S([(280, 95), (277, 106), (279, 118)], [0.6, 1.6, 1.2]),
     S([(333, 104), (330, 115), (332, 126)], [0.6, 1.6, 1.2]), S([(393, 96), (390, 108), (392, 120)], [0.6, 1.6, 1.2]),
     S([(407, 102), (405, 114), (407, 124)], [0.6, 1.4, 1])],
    # 2  (218)
    [S([(262, 82), (259, 95), (262, 108), (260, 120), (263, 128)], [0.6, 1.6, 2, 1.8, 1]),
     S([(282, 78), (277, 92), (280, 105), (276, 118), (280, 128)], [0.6, 1.6, 2, 1.8, 1]),
     S([(334, 88), (331, 100), (334, 112), (331, 124)], [0.6, 1.6, 1.8, 1]),
     S([(325, 126), (330, 128), (335, 128)], [1, 1.4, 1]),
     S([(380, 77), (388, 74), (393, 80)], [0.6, 1.4, 1.2]),
     S([(392, 85), (389, 100), (393, 115), (390, 128)], [1, 1.8, 1.8, 1])],
    # 3  (219) three flame columns
    [S([(258, 64), (262, 80), (259, 95), (262, 110), (260, 122)], [0.6, 1.8, 2.2, 2, 1.2]),
     S([(279, 72), (276, 88), (279, 104), (277, 120)], [0.6, 1.8, 2, 1.2]),
     S([(336, 82), (332, 95), (334, 110), (331, 125)], [0.6, 1.8, 2, 1.2]),
     S([(386, 73), (392, 78)], [0.6, 1.4]),
     S([(392, 85), (389, 100), (392, 115), (390, 128)], [1, 2, 2, 1.2]),
     S([(408, 85), (405, 100), (408, 115)], [0.6, 1.6, 1])],
    # 4  (220) the tops slant into wedges
    [S([(258, 62), (260, 80), (258, 98), (261, 115)], [0.6, 2, 2, 1.2]), S([(271, 75), (273, 88), (271, 100)], [0.6, 1.4, 1]),
     S([(281, 100), (280, 115)], [1, 1]),
     S([(346, 75), (338, 82), (334, 95), (337, 108), (333, 120)], [0.6, 1.4, 2, 2, 1.2]),
     S([(377, 58), (383, 64), (387, 72)], [0.6, 1.6, 1.2]), S([(390, 100), (388, 112), (392, 124)], [1, 1.8, 1.2])],
    # 5  (221) the wedges reach over: the white rim under them
    [S([(257, 62), (256, 80), (258, 98), (256, 115)], [0.8, 2, 2, 1.2]),
     S([(310, 78), (325, 77), (345, 72), (355, 68)], [0.6, 1.4, 1.4, 0.6]),
     S([(340, 90), (338, 105), (341, 120)], [0.8, 1.6, 1]),
     S([(410, 62), (412, 80), (408, 98), (410, 115)], [0.8, 2, 2, 1.2]), S([(395, 70), (398, 90)], [0.8, 1.4])],
    # 6  (222) the flaming band: the white inner curve, the left leg's edge, specks off the right end
    [S([(262, 62), (285, 70), (305, 74), (323, 75), (345, 70), (370, 63)], [0.6, 1.6, 1.8, 1.8, 1.6, 0.6]),
     S([(258, 65), (259, 85), (262, 105), (264, 117)], [0.8, 2, 2, 1])] + _dots([(398, 58), (408, 66), (395, 74), (404, 88)]),
    # 7  (223)
    [S([(263, 61), (285, 72), (305, 78), (325, 79), (345, 76), (362, 70)], [0.6, 1.6, 1.8, 1.8, 1.6, 0.6]),
     S([(258, 66), (257, 85), (258, 105), (260, 118)], [0.8, 2, 2, 1]),
     S([(404, 60), (409, 75), (410, 95), (409, 115)], [0.8, 1.8, 1.8, 1])],
    # 8  (224) the front face fills in: inner curve, left side and the bottom line
    [S([(262, 60), (285, 68), (305, 72), (323, 73), (345, 69), (367, 62)], [0.6, 1.6, 1.8, 1.8, 1.6, 0.6]),
     S([(258, 62), (258, 85), (260, 105)], [0.8, 2, 1.2]),
     S([(290, 98), (320, 103), (345, 101), (368, 95)], [0.6, 1.2, 1.2, 0.6])],
    # 9-12  (225-228) the band set, the tail's lit outer edge
    BEDGE() + [S([(398, 62), (408, 70), (412, 82), (410, 92)], [1, 1.8, 1.6, 0.8])],
    BEDGE(319.5, 74.5) + [S([(396, 62), (406, 68), (410, 78), (406, 86)], [1, 1.6, 1.4, 0.6])],
    BEDGE() + [S([(394, 61), (402, 66), (405, 76)], [1, 1.4, 0.6])],
    BEDGE(),
    # 13-17  (230, 245, 258, 271, 284) the hold, with the white specks drifting round it read in each
    BEDGE() + _dots([(273, 35), (306, 63), (340, 62), (365, 60), (253, 83), (346, 73), (382, 81), (365, 100),
                     (295, 113), (315, 117)]),
    BEDGE() + _dots([(282, 35), (308, 62), (343, 63), (363, 63), (305, 70), (258, 88), (380, 82), (363, 97),
                     (317, 115), (327, 115)]),
    BEDGE() + _dots([(273, 36), (335, 62), (363, 65), (340, 82), (350, 80), (317, 100), (362, 102), (260, 97),
                     (307, 118)]),
    BEDGE() + _dots([(283, 74), (307, 72), (340, 62), (383, 70), (258, 80), (360, 98)]),
    BEDGE() + _dots([(273, 35), (340, 62), (365, 62), (343, 73), (253, 83), (387, 80), (360, 93), (313, 116),
                     (293, 123)]),
    # 18-24  (292-303) the swell and shrink: the edges ride with the band
    BEDGE(320, 75, 1.07, 1.05), BEDGE(320, 73.5, 1.145, 1.11), BEDGE(319.5, 75.5, 1.22, 1.17),
    BEDGE(318.5, 78, 1.24, 1.24), BEDGE(319, 76, 1.23, 1.21), BEDGE(318.5, 75.3, 1.17, 1.18), BEDGE(321, 78, 1.0, 1.04),
    # 25  (304)
    BEDGE(323, 79, 0.62, 0.6, 12),
    # 26-29  (305-308)
    [], [], [], [],
]

ORDER = ["DRAWINGS_top", "DRAWINGS", "DRAWINGS_edge"]   # back to front
COLOURS = {"DRAWINGS_top": "#6a40e0", "DRAWINGS": "#7b52f0", "DRAWINGS_edge": "#ffffff"}
GLOW_edge = ("#b090ff", 9, 0.6)   # the soft lilac halo round the band and the licks
STYLE = "flat"
assert len(DRAWINGS_edge) == len(DRAWINGS) == len(DRAWINGS_top) == len(TIMES)
TITLES = [
    {"text": "ENLACE A", "cx": 320, "cy": 80, "size_px": 14.4, "colour": "#ffffff", "t_in": 9.35, "t_out": 12.71,
     "front": True},
    {"text": "yourwebsite.com", "cx": 321, "cy": 93, "size_px": 9, "colour": "#3a2470", "t_in": 9.42,
     "t_out": 12.71, "front": True},
]

# The «Tu logo» slot over the middle of the envato wordmark hole (x 289-353) on the band's top face during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 322, "cy": 55, "size": 24, "t_in": 9.375, "t_out": 12.1667}]
