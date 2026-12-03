"""34240753 E01 (Título líquido: cúpula azul «HELLO MY DEAR FRIENDS», over the pool footage), drawing by drawing, read
by eye off the grid and written by hand. Sim px. --box 120,60,540,260. 30 fps (the reference is on ones; drawn on
ones/twos/threes as noted); video 5.77-10.33 s (frames 173-309, empty from 310).
STATUS: done -- 28 entries: the swelling dome 173-187 (every 2 frames, then 185/186/187), the pop 188-190, the hold
192-274 (one drawing: the drops sitting on the letters), the foam exit 275-285 every 2 frames, 288-306 every 3
frames, 308, empty at 310.
Read at 1.3-2.6x grid crops; checked with the red outline on the reference (c1-c7); accepted at about +-5 px (the foam
and the drop cloud at about +-6-8 px).
What happens: a small glossy blue dome on the water at (330,~205) with a flat pale-blue brim (173) swells into a big
dome (185: x 185-456, top 118, foot 243); from 183 the brim spreads into a flat ring of water round its foot
(185: ~x 135-520, y 202-256); 186-187 see-through holes open in it over the letters; 188 it pops: a thin ripple ring
(centre (329,226), 196 x 23) and see-through blobs and streaks flung up round the letters, fading by 191. Hold: the
letters with six tiny blue drops on them. Exit: 275 a foam of round blobs rises from y ~235 under FRIENDS, 281-288
it climbs over all three lines (x ~140-495, top ~130), 291-294 it breaks up (a last heap in the middle), 297-308 a
cloud of round drops that scatter up and out and shrink; gone at 310.
Corrections to the LIST: the dome's foot sits at y ~243 sim (729 px), lower than listed (690); the foam starts at
275 (not 276); the splash after the pop is mostly gone by 191 (not 196).
Lists (back to front): DRAWINGS (#3a9ee0, the glossy blue dome, the foam and its drops; STYLE core), DRAWINGS_light
(#6cbfec, the flat pale brim / water ring round the dome's foot), DRAWINGS_pale (#4aa6e2, OPACITY 0.6, the fading
see-through ripple ring and splash after the pop).
Text (TITLES, behind the liquid): «HELLO» / «MY DEAR» / «FRIENDS», golden yellow (#f5bd00) chunky comic caps (the
reference is italic with a dark orange contour; Luckiest Guy is the closest face, not italic). Read at 2.4x on frame
240: HELLO x 247-387, caps y 120-156 (cap ~34 -> size 47); MY DEAR x 226-416, y 158-193 (cap ~36 -> 50); FRIENDS
x 235-405, y 195-231 (cap ~35 -> 48). t_in 6.1 s (183, they show faintly inside the dome; clear from 188), t_out
9.7 s (291, when the foam has covered them and they start to break apart).
Not captured: the letters' bounce in size as they come out (188-196, slightly bigger then settling), the letters
seen faintly through the dome before the holes (183-187), the dark-blue base band and white highlights of the dome
(the engine's core style stands in), the letter fragments that stay visible among the drops (294-303), bubbles and
specks under ~3 px, and the faintest traces of the ripple ring at 191-192.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («HELLO / MY DEAR / FRIENDS») is not copied: the
titles say «HOLA / QUERIDOS / AMIGOS» (Spanish sample text the user edits) at the same place; sizes and letter
positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference."""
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


def DOME(x0, x1, yt, yb, xp, hole=False):
    """A dome sitting on a flat-ish base: left and right foot x0/x1, top yt at x xp, base yb (all read off the grid)."""
    pts = []
    h = yb - yt
    for k in range(37):
        a = math.pi * (1 - k / 36)
        c, s = math.cos(a), math.sin(a)
        ex = c
        ey = s
        cx = xp + ex * ((x1 - xp) if c >= 0 else (xp - x0))
        pts.append((cx, yb - h * 0.1 - ey * h * 0.9))
    pts += [(x1 - h * 0.1, yb), ((x0 + x1) / 2, yb + 0.5), (x0 + h * 0.1, yb)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def ELL(cx, cy, rx, ry, hw):
    """A thin elliptical ripple ring (its centre-line ellipse and half-width)."""
    n = 48
    return S([(round(cx + rx * math.cos(2 * math.pi * k / n), 1), round(cy + ry * math.sin(2 * math.pi * k / n), 1))
              for k in range(n + 1)], [hw] * (n + 1))


def RING(o, i):
    """The flat water ring round the dome's foot: outer ellipse o, inner ellipse i (cut), each (cx, cy, rx, ry)."""
    return [D(*o), HD(*i)]


def FOAM(bumps, yb=234.6):
    """The rising bubble foam: round blobs side by side, each (x0, x1, top) read left to right, on a flat bottom yb."""
    out = [P([(bumps[0][0] + 6, yb - 16), (bumps[-1][1] - 6, yb - 16), (bumps[-1][1] - 3, yb - 3), (bumps[-1][1] - 8, yb),
              (bumps[0][0] + 8, yb), (bumps[0][0] + 3, yb - 3)])]
    for x0, x1, top in bumps:
        rx = (x1 - x0) / 2
        ry = min((yb - top) / 2, rx * 1.3)
        out.append(D((x0 + x1) / 2, top + ry, rx, ry))
    return out


# the small blue drops left sitting on the letters through the hold (still)
_SPECKS = [D(259, 141, 1.6, 1.6), D(280, 152, 1.4, 1.4), D(257.5, 175, 1.6, 1.6), D(364, 188, 1.6, 1.4),
           D(411.5, 186, 1.6, 1.6), D(272, 223, 1.4, 1.4)]

# (frame, dome, light, pale) -- dome = the glossy blue dome and later the foam; light = the flat pale-blue brim / ring
# of water round its foot (in front of the dome's base); pale = the fading splash after the pop (see-through).
_E = [
    # 173 a small dome on the pool with its pale brim
    (173, [DOME(299, 359, 194.6, 216, 330)], [D(327.5, 216.5, 34, 5)], []),
    (175, [DOME(287, 371, 183, 219, 330)], [D(330, 220.5, 49, 8)], []),
    (177, [DOME(250, 410, 160, 222, 330)], [D(329, 222, 89, 13)], []),
    (179, [DOME(228, 432, 145, 216, 330)], [D(325.6, 221.5, 125, 20.5)], []),
    (181, [DOME(214, 442, 131, 220, 326)], [D(327, 224.5, 167, 20.5)], []),
    # 183 the brim spreads into a flat ring; the dome's foot sinks into it
    (183, [DOME(196, 448, 125.5, 243, 325)], RING((327, 226, 195, 22), (328, 232, 160, 11)), []),
    (185, [DOME(185, 456, 117.7, 243, 324)], RING((327, 229, 193, 27), (329, 232, 175, 17)), []),
    # 186 see-through holes open in the dome (the letters show through)
    (186, [DOME(189, 458, 118, 242, 324), HD(258, 203, 4, 3), HD(390, 232, 6, 4)],
     RING((327.5, 228, 196, 30), (329, 231, 178, 20)), []),
    (187, [DOME(193, 451, 116, 242, 323), HD(355, 179, 48, 18), HD(254, 176, 19, 18), HD(390, 233, 8, 5)],
     RING((329, 229, 198, 27), (329, 231, 184, 19)), []),
    # 188 it pops: a thin ripple ring at the base and see-through blobs flung up round the letters
    (188, [], [], [ELL(329, 226, 196, 23, 2.5), D(246, 136, 17, 14), D(311, 98, 8, 11), D(312, 124, 20, 15), D(394, 178, 13, 13),
                   D(222, 205, 10, 9), D(243, 190, 12, 11)]),
    (189, [], [], [ELL(331, 230, 196, 24, 2.0), S([(298, 131), (286, 110), (278, 89)], [4, 4, 2]),
                   S([(325, 116), (326, 100), (323, 85)], [3, 3, 1.5]), S([(345, 120), (360, 105), (374, 93)], [3, 3, 1.5]),
                   D(228, 128, 4, 4), D(250, 80, 5, 8), D(220, 193, 4, 4), D(274, 208, 4, 4)]),
    (190, [], [], [ELL(331, 229, 196, 23, 1.2), S([(290, 112), (278, 90), (265, 72)], [3, 3, 1.5]),
                   S([(387, 101), (395, 85), (405, 70)], [3, 3, 1.5]), D(350, 140, 5, 4), D(216, 193, 3, 3)]),
    # 192-275 hold: the letters with a few blue drops sitting on them
    (192, list(_SPECKS), [], []),
    # 275 exit: a foam of round blobs rises from below the letters
    (275, FOAM([(181.5, 214, 220), (316, 334, 227.7), (408.5, 426, 218), (422, 445, 211), (443, 458.5, 220)]) + _SPECKS,
     [], []),
    (277, FOAM([(160, 176, 211), (174, 193, 199), (193, 216, 203), (216, 229, 211), (247, 274, 218), (305, 331, 220),
                (362, 389, 209), (397, 462, 184), (462, 478, 211)]) + _SPECKS, [], []),
    (279, FOAM([(151, 174, 214.6), (166, 216, 181.5), (216, 243, 203), (243, 278, 211), (278, 312, 191.5),
                (312, 355, 199), (355, 405, 195), (405, 458, 180), (458, 480, 214.6)]), [], []),
    (281, FOAM([(149, 166, 200), (162, 220, 160), (220, 251, 192), (247, 270, 188.5), (270, 293, 196), (289, 351, 173),
                (351, 385, 184.6), (385, 416, 181), (408, 458, 152), (458, 483, 198.5)]), [], []),
    (283, FOAM([(143, 193, 192), (174, 216, 142), (193, 243, 192), (247, 274, 165), (289, 351, 150), (351, 381, 154),
                (385, 443, 183), (443, 489, 188.5)]) + [D(435, 154.5, 23, 22)], [], []),
    (285, FOAM([(139, 178, 177), (178, 243, 181), (243, 285, 146), (285, 351, 131), (351, 385, 138), (385, 451, 173),
                (451, 478, 200)]) + [D(196, 146, 22, 15), D(429, 136, 21, 17), D(478, 181, 23, 16)], [], []),
    # 288 the foam is over all three lines, blobs pile up and start to fly off
    (288, FOAM([(151, 185, 198), (185, 243, 148), (243, 308, 163), (308, 343, 136), (343, 385, 155), (385, 443, 140),
                (443, 478, 182)], 232) + [D(197, 116, 19, 17), D(147, 157, 12, 17), D(489, 151, 15, 19),
                                          D(424, 109, 8, 8), D(169, 183, 10, 8)], [], []),
    (291, FOAM([(147, 178, 194), (178, 235, 151.5), (235, 297, 155), (297, 335, 175), (335, 385, 178.5), (385, 412, 190),
                (412, 462, 136), (462, 481, 182)], 232) +
     [D(249, 132, 19, 19), D(239, 130, 11, 13), D(274, 101, 17, 12), D(331, 132, 19, 19), D(370, 109, 13, 12),
      D(377, 148, 13, 27), D(490, 127, 10, 13), D(134, 128, 12, 15), D(190, 99, 10, 10)], [], []),
    # 294 it bursts into a cloud of round drops round a last heap in the middle
    (294, [P([(242, 236), (245, 226), (252, 200), (262, 160), (275, 138), (292, 128), (310, 135), (322, 150),
              (342, 165), (352, 185), (360, 210), (372, 226), (385, 236)]),
           D(147, 190, 15, 13), D(181, 170, 23, 21), D(198, 138, 15, 13), D(148, 115, 10, 10), D(222, 193, 21, 19),
           D(253, 156, 19, 12), D(265, 119, 21, 13), D(327, 173, 23, 25), D(394, 152, 17, 15), D(412, 197, 19, 17),
           D(426, 130, 12, 17), D(458, 149, 15, 17), D(467, 190, 15, 15), D(431, 215, 10, 11), D(183, 221, 17, 12),
           D(458, 222, 15, 9)], [], []),
    # 297 only round drops left, scattering up and out
    (297, [D(189, 145, 13, 17), D(166, 153, 10, 12), D(135, 165, 8, 10), D(224, 130, 12, 8), D(201, 115, 8, 8),
           D(239, 157, 10, 15), D(274, 134, 15, 13), D(312, 115, 12, 13), D(331, 153, 23, 21), D(305, 157, 12, 10),
           D(297, 188, 12, 10), D(366, 172, 15, 13), D(389, 153, 8, 8), D(435, 138, 10, 15), D(416, 118, 8, 10),
           D(466, 153, 10, 10), D(493, 161, 8, 10), D(439, 199, 12, 10), D(466, 218, 8, 8), D(185, 203, 13, 10),
           D(162, 222, 8, 7), D(324, 215, 19, 13), D(274, 207, 12, 12), D(416, 180, 5, 6), D(458, 115, 5, 5),
           D(139, 103, 6, 6), D(178, 118, 6, 6), D(305, 92, 6, 8)], [], []),
    (300, [D(193, 123, 10, 12), D(158, 138, 8, 8), D(212, 111, 8, 8), D(239, 138, 10, 10), D(266, 138, 10, 15),
           D(293, 107, 10, 12), D(320, 130, 13, 21), D(351, 142, 10, 12), D(370, 149, 15, 13), D(385, 130, 8, 10),
           D(431, 115, 8, 10), D(416, 107, 6, 6), D(474, 138, 7, 7), D(493, 142, 6, 8), D(197, 188, 8, 8),
           D(158, 207, 8, 8), D(324, 195, 13, 12), D(358, 215, 13, 10), D(431, 188, 6, 7), D(474, 203, 8, 7),
           D(328, 227, 10, 6), D(224, 153, 6, 6), D(297, 168, 6, 6), D(178, 99, 5, 5), D(139, 111, 5, 5)], [], []),
    # 303 the drops shrink as they fly
    (303, [D(262, 117, 12, 12), D(243, 120, 8, 8), D(318, 99, 8, 10), D(318, 126, 7, 5), D(297, 88, 6, 6),
           D(360, 125, 8, 7), D(385, 115, 8, 8), D(382, 138, 8, 8), D(152, 130, 5, 5), D(139, 138, 5, 5),
           D(192, 105, 5, 5), D(212, 95, 5, 4), D(284, 140, 5, 6), D(151, 192, 7, 7), D(315, 176, 8, 8),
           D(328, 178, 6, 6), D(362, 199, 10, 10), D(329, 218, 9, 9), D(272, 207, 7, 6), D(478, 188, 6, 7),
           D(193, 175, 4, 5), D(435, 171, 4, 5), D(442, 102, 5, 5), D(474, 126, 4, 4), D(487, 132, 4, 4),
           D(299, 157, 4, 4)], [], []),
    (306, [D(262, 97, 10, 10), D(239, 104, 6, 5), D(362, 111, 5, 5), D(378, 118, 5, 5), D(389, 99, 5, 5),
           D(155, 178, 5, 6), D(368, 182, 7, 8), D(334, 205, 5, 5), D(318, 161, 4, 4), D(474, 174, 4, 4),
           D(189, 95, 4, 4), D(437, 92, 3, 3)], [], []),
    (308, [D(266, 87, 7, 6), D(239, 94, 4, 4), D(365, 171, 5, 6), D(155, 169, 4, 4), D(378, 112, 3, 3),
           D(362, 105, 3, 3), D(475, 167, 3, 3)], [], []),
    # 310 gone
    (310, [], [], []),
]

FRAMES = [e[0] for e in _E]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [e[1] for e in _E]
DRAWINGS_light = [e[2] for e in _E]
DRAWINGS_pale = [e[3] for e in _E]
ORDER = ["DRAWINGS", "DRAWINGS_light", "DRAWINGS_pale"]   # back to front
COLOURS = {"DRAWINGS": "#3a9ee0", "DRAWINGS_light": "#6cbfec", "DRAWINGS_pale": "#4aa6e2"}
OPACITY_pale = 0.6
STYLE = "core"

# golden yellow chunky comic caps (reference: italic with a dark orange contour; Luckiest Guy is the closest face)
TITLES = [
    {"text": "HOLA", "cx": 317, "cy": 138, "size_px": 47, "colour": "#f5bd00", "t_in": 6.1, "t_out": 9.7,
     "font": "Luckiest Guy", "weight": 400},
    {"text": "QUERIDOS", "cx": 321, "cy": 175.5, "size_px": 43.8, "colour": "#f5bd00", "t_in": 6.1, "t_out": 9.7,
     "font": "Luckiest Guy", "weight": 400},
    {"text": "AMIGOS", "cx": 320, "cy": 213, "size_px": 48, "colour": "#f5bd00", "t_in": 6.1, "t_out": 9.7,
     "font": "Luckiest Guy", "weight": 400},
]
