"""39634167 E08 (Título: arco que gira en anillo, silueta), drawing by drawing, read by eye off the grid and written
by hand. Sim px. --box 220,40,480,300. 30 fps, on twos: 17 entries (FRAMES 644-676 every 2; gone at 676).
STATUS: done -- read at 1.25-1.9x grid crops, each drawing checked with the red outline on its frame (g.py OUT=1);
accepted at about +-6 px.
Against the LIST: the liquid lasts to 675 (specks), not 22.33; 648 and 649 are the same drawing.
What happens: on the cut (644) a teardrop stroke (x ~232-250, y 128-226); 646 it sweeps up and right into a thick
curve; 648 a crescent arc over the top (x 229-430, top y ~52); 650 it wraps down the right side (three quarters of a
ring, right side up to ~29 px thick); 652 a near-full ring, thick at the bottom (y to ~290), its top-left breaking
into strands; 654 the ring turns, thick down the left and bottom, «LIQUID» showing; 656 a thick crescent at the
lower left round the words with broken strands at the right; 658-660 a C round the words (x ~232-395, y ~100-285);
662 a near-full ring behind the words, its lower right curling in under the N; 664-668 the ring thins to a strand;
670 broken strands; 672-674 specks; gone at 676.
Lists: DRAWINGS (#7ef8ec, the flat bright cyan body).
Text (TITLES, IN FRONT of the liquid: from 656 the pink letters lie over the ring): «LIQUID» set on an arc convex up
and «ELEMENT» on an arc convex down, salmon pink #f69aa4, Amatic SC 700. Text on an arc cannot be one TITLE, so each
letter is its own TITLE placed at its centre along the arc, UPRIGHT (in the reference the end letters lean outward
along the arc, up to ~40 degrees; TITLE has no rotation). «LIQUID» caps ~44 sim px (size 64), letter centres from
(274,138) to (392,136) with the middle at y ~126; «ELEMENT» caps ~50 (size 73), centres from (278,218) through
(332,230) to (400,212). Each letter with a faint dark #2a1e24 shadow 2 px down-right drawn first. t_in 21.80 /
21.8667 (654/656), held to the cut at 24.20.
Not captured: the lean of the letters along the arcs (upright here), the darker cyan patches, the finest specks and
the small footage notches inside the band, the arrival of the letters (they grow in over 654-660).

TITLE AUDIT (2026-12-02): the source promo's own marketing text («LIQUID / ELEMENT») is not copied: the titles say
«TÍTULO / EJEMPLO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to the
old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


FRAMES = [644, 646, 648, 650, 652, 654, 656, 658, 660, 662, 664, 666, 668, 670, 672, 674, 676]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

_D = {
    # (644, held to 645) on the cut: a teardrop stroke, thick at the top, a thin tail down
    644: [S([(242, 129), (242, 140), (241, 155), (239, 172), (237, 190), (236, 208), (235, 224)],
            [4, 7.5, 8, 6, 3.5, 2, 0.8])],
    # (646, held to 647) it sweeps up and right into a thick curve, the tail breaking into bits at the bottom
    646: [S([(231, 207), (228, 190), (227, 173), (231, 160), (236, 150), (243, 135), (250, 121), (260, 108), (270, 97),
             (280, 87), (289, 78), (299, 71), (308, 66)], [0.8, 2, 3, 4, 5, 6, 6.5, 7, 7, 7, 6.5, 6, 4.5])],
    # (648, held to 649) a crescent arc over the top, thickest at the top right, a thin inner strand under it
    648: [S([(229, 206), (231, 185), (234, 165), (237, 150), (243, 133), (251, 116), (260, 101), (270, 88), (282, 78),
             (294, 69), (308, 61), (323, 56), (342, 53), (361, 52), (378, 55), (394, 60), (405, 68), (413, 78),
             (420, 92), (426, 107), (429, 120)], [0.8, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 12.5, 12.5, 12.5, 12, 11, 10,
                                                   8, 6, 4]),
          S([(251, 127), (270, 105), (295, 87), (325, 80), (355, 82), (380, 92)], [1, 1.5, 2, 2, 1.5, 1])],
    # (650, held to 651) it wraps down the right side: three quarters of a ring, thickest on the right
    650: [S([(236, 118), (243, 110), (252, 100), (264, 90), (280, 79), (300, 70), (320, 65), (340, 63), (360, 65),
             (380, 72), (398, 85), (412, 102), (422, 122), (428, 145), (430, 170), (430, 195), (428, 220), (420, 240),
             (408, 255), (395, 264), (385, 270)],
            [1.5, 4, 7, 9, 10, 11, 11.5, 11.5, 12, 12, 12, 12, 13, 14, 14.5, 13, 11, 10, 9, 6, 2]),
          D(302, 85, 4, 1.5), D(397, 95, 1.5, 1.5), D(408, 172, 1.5, 3)],
    # (652, held to 653) a near-full ring, its top-left breaking into thin strands, thick at the bottom
    652: [S([(300, 66), (320, 61.5), (340, 61), (360, 64), (380, 73), (396, 86), (409, 100), (418, 120), (427, 140),
             (434, 160), (440, 182), (441, 200), (436, 220), (428, 240), (418, 255), (400, 271), (380, 276), (360, 277),
             (340, 277), (320, 276), (300, 272), (285, 272), (276, 270)],
            [6, 8.5, 9, 9, 10, 11, 13, 13, 15, 17, 19, 16, 16, 16, 14, 9, 9, 9, 10, 11, 12, 9, 4]),
          S([(300, 66), (290, 71), (272, 79), (260, 89), (251, 100)], [5, 4.5, 4, 3, 1]),
          S([(256, 108), (245, 120), (235, 131), (227, 140)], [2, 2.5, 2, 1]),
          D(288, 93, 1.5, 1.5), D(440, 104, 2, 3), D(448, 118, 1.5, 1.5), D(412, 180, 1.5, 2)],
    # (654, held to 655) the ring turns: thick down the left and bottom, thin round the right and top; «LIQUID» shows
    654: [S([(278, 147), (265, 155), (250, 168), (244, 185), (243, 200), (247, 220), (255, 240), (270, 258), (290, 272),
             (310, 280), (330, 280), (350, 282), (370, 282), (390, 280), (405, 275), (420, 262), (432, 248), (442, 230),
             (448, 210), (450, 190), (448, 170), (438, 150), (428, 132), (418, 113), (405, 95), (390, 80), (370, 68),
             (350, 63), (330, 63), (312, 66), (300, 70)],
            [3, 7, 10, 11, 11, 10.5, 10, 10, 11, 11, 11, 11, 10, 10, 9, 9, 10, 12, 15, 16, 15, 10, 8, 8, 7, 7, 6.5, 6.5,
             6, 4, 1.5]),
          D(290, 77, 2, 3), D(270, 88, 1.5, 1.5), D(265, 103, 2, 2), D(245, 125, 1.5, 1.5), D(453, 135, 2, 3),
          D(377, 200, 1.5, 1.5)],
    # (656, held to 657) a thick crescent down the left and bottom round the words; broken strands at the right and top
    656: [S([(356, 117), (345, 114), (330, 113), (310, 116), (292, 122), (275, 132), (260, 145), (252, 162), (249, 180),
             (250, 200), (253, 220), (258, 240), (268, 258), (285, 272), (305, 282), (325, 285), (345, 284), (365, 280),
             (385, 272), (405, 265), (425, 256), (440, 248)],
            [3, 6, 8, 9, 10, 11, 12, 13, 14, 14, 13, 12, 12, 11, 10, 9, 7, 5, 4, 4, 3, 2]),
          S([(440, 248), (452, 235), (458, 215), (460, 195), (455, 175), (445, 155), (438, 140)],
            [2, 2.5, 3, 3.5, 3, 2, 1.5]),
          S([(372, 62), (395, 70), (415, 82), (428, 98), (432, 110)], [2, 3, 3, 2.5, 1.5]),
          S([(330, 63), (342, 60), (356, 60)], [1.5, 2.5, 1.5]), D(310, 70, 2, 1.5), D(450, 160, 1.5, 2)],
    # (658, held to 659) a C round the words, open at the bottom right; broken strands and dots at the right
    658: [S([(386, 192), (390, 170), (388, 150), (380, 130), (370, 118), (355, 113), (335, 113), (315, 115), (295, 117),
             (275, 125), (258, 138), (248, 155), (244, 175), (244, 195), (248, 215), (255, 235), (265, 252), (280, 265),
             (295, 275), (310, 282)],
            [3, 6, 8, 9, 10, 11, 11, 11, 11, 12, 13, 14, 14, 14, 13, 12, 10, 9, 6, 3]),
          S([(400, 262), (420, 255), (440, 240), (452, 220), (456, 200)], [1.5, 2.5, 3, 2.5, 1.5]),
          S([(330, 288), (345, 287), (360, 286)], [2, 2.5, 1.5]),
          D(445, 172, 2, 2), D(440, 145, 1.5, 1.5), D(420, 112, 1.5, 1.5), D(407, 83, 2, 1), D(395, 282, 2, 1.5),
          D(335, 62, 2, 1.5), D(355, 70, 2, 1.5)],
    # (660, held to 661) a thinner C, an S-shaped strand off its right arm, specks round it
    660: [S([(382, 190), (385, 172), (384, 150), (377, 130), (368, 113), (350, 106), (330, 104), (310, 106), (292, 112),
             (274, 122), (260, 135), (250, 152), (245, 170), (245, 190), (248, 210), (253, 230), (262, 248), (272, 262),
             (280, 272)],
            [3, 6, 8, 9, 10, 10, 10, 10, 11, 11, 11, 11, 10, 9, 8, 7, 5, 3, 1.5]),
          S([(393, 125), (403, 128), (410, 138), (408, 150), (413, 156)], [2, 3, 3, 2.5, 1.5]),
          D(447, 205, 2, 2), D(450, 238, 1.5, 3), D(433, 121, 2, 3), D(427, 221, 1.5, 1.5), D(256, 285, 2, 2)],
    # (662, held to 663) a near-full ring behind the words, its lower right curling in under the N, specks round it
    662: [S([(255, 262), (248, 245), (243, 225), (240, 205), (240, 185), (243, 165), (250, 148), (262, 135), (278, 123),
             (298, 114), (320, 111), (342, 113), (360, 120), (375, 132), (384, 148), (388, 165), (387, 185), (382, 200),
             (373, 212), (360, 218), (345, 220), (338, 218)],
            [1.5, 3, 5, 7, 8, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10, 10, 10, 9, 8, 6, 4, 2]),
          S([(330, 293), (341, 293), (352, 293)], [1.5, 2, 1.5]), S([(266, 276), (273, 281)], [1.5, 1]),
          D(240, 127, 3, 2), D(410, 163, 2, 3), D(418, 233, 1.5, 3), D(420, 267, 1.5, 1.5), D(262, 286, 1.5, 1.5),
          D(243, 270, 2, 2)],
    # (664, held to 665) the ring thins, the left side breaking into bits
    664: [S([(315, 207), (330, 218), (350, 224), (368, 222), (380, 212), (388, 195), (390, 175), (387, 155), (380, 138),
             (368, 125), (352, 115), (332, 108), (312, 106), (292, 110), (275, 118), (262, 128), (252, 142), (245, 158),
             (242, 178), (243, 200), (246, 222), (252, 240), (258, 255)],
            [2, 4, 6, 7, 8, 8, 8, 8, 8, 8, 9, 9, 9, 8, 7, 6, 5, 4.5, 4, 3.5, 3, 2, 1]),
          D(270, 278, 2, 1.5), D(413, 165, 2, 3), D(418, 190, 1.5, 1.5), D(447, 251, 1.5, 1.5)],
    # (666, held to 667) a smaller ring, thick at the top left, its bottom curling up inside under «ELEMENT»
    666: [S([(232, 160), (238, 145), (248, 132), (262, 120), (280, 110), (300, 104), (320, 103), (340, 108), (360, 116),
             (378, 128), (388, 145), (390, 165), (388, 185), (380, 205), (368, 220), (350, 228), (332, 226), (318, 215),
             (313, 200), (313, 185)],
            [2, 5, 8, 10, 11, 10, 9, 7, 5, 4, 3.5, 3.5, 4, 5, 6, 6, 5, 4, 3, 1.5]),
          D(228, 136, 2, 2), D(414, 168, 1.5, 1.5), D(240, 248, 1.5, 1.5)],
    # (668, held to 669) the ring thins to a strand all round
    668: [S([(232, 170), (236, 155), (245, 140), (258, 128), (275, 118), (295, 110), (315, 106), (335, 105), (352, 108),
             (366, 115), (376, 128), (382, 145), (382, 165), (385, 185), (386, 205), (378, 222), (360, 232), (340, 234),
             (325, 226), (318, 210), (316, 190)],
            [1.5, 3, 4, 5, 6, 6, 6, 5, 4, 3, 3, 2.5, 2.5, 3, 3, 3.5, 4, 4, 3, 2.5, 1.5]),
          D(227, 148, 2, 2), D(396, 153, 1.5, 1.5)],
    # (670, held to 671) broken strands of the ring
    670: [S([(268, 108), (282, 102), (298, 100), (312, 103)], [2, 3, 3, 2]),
          S([(318, 96), (336, 98), (356, 106)], [1, 1.5, 1]),
          S([(378, 128), (385, 150), (388, 175), (388, 200), (386, 215)], [1.5, 2, 2, 2, 1.5]),
          S([(330, 226), (350, 230), (370, 226), (385, 215)], [1.5, 2.5, 2, 1.5]),
          S([(316, 178), (313, 195), (318, 215), (328, 226)], [1, 1.5, 2, 1.5]),
          D(252, 127, 2, 2), D(240, 159, 1.5, 1.5)],
    # (672, held to 673) a strand at the right and specks at the top
    672: [S([(382, 152), (386, 175), (388, 200)], [1, 1.5, 1]), D(388, 212, 1.5, 1.5), D(300, 104, 2, 1.5),
          D(318, 100, 1.5, 1)],
    # (674, held to 675) the last specks at the top
    674: [D(314, 104, 1.5, 1.5), D(330, 102, 1, 1)],
    # (676) gone
}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
COLOURS = {"DRAWINGS": "#7ef8ec"}
STYLE = "flat"


# Each letter its own TITLE along the arc, upright, in front of the liquid. Shadow first. Amatic SC 700,
# size_px = cap height x 1.46.
_L = [("T", 274, 138), ("Í", 298, 130), ("T", 320, 126), ("U", 346, 126), ("L", 367, 130), ("O", 392, 136)]
_E = [("E", 278, 218), ("J", 296, 224), ("E", 310, 228), ("M", 332, 230), ("P", 354, 228), ("L", 376, 220),
      ("O", 400, 212)]
TITLES = []
for _set, _sz, _tin in ((_L, 64, 21.80), (_E, 73, 21.8667)):
    for _txt, _cx, _cy in _set:
        TITLES.append({"text": _txt, "cx": _cx + 2, "cy": _cy + 2, "size_px": _sz, "colour": "#2a1e24", "t_in": _tin,
                       "t_out": 24.20, "font": "Amatic SC", "weight": 700, "front": True})
        TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#f69aa4", "t_in": _tin,
                       "t_out": 24.20, "font": "Amatic SC", "weight": 700, "front": True})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
