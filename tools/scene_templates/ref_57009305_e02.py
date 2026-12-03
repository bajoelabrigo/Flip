"""57009305 E02 (Redes: Spotify, bola azul y píldora; three-pane split screen, CENTRE pane), drawing by drawing, read by
eye off the grid and written by hand. Sim px. --box 250,30,400,150. 30 fps, a new drawing every frame; video
4.83-8.80 s (frames 145-264, empty from 265).
STATUS: done -- 41 entries: the drop and ball 145-168 (on ones to 148, then every 2-4 frames: the slow wobble held),
the tear 170-178 (177 held), the first hold 180-189 with the small drip (183 a second drip drawing), the drip swelling
190-208 every 2-5 frames, the burst into the pill 209-213 (212 held), the hold 215-248 (one drawing), the exit
249-263 (250, 253, 255, 257, 259, 261-262 held), empty from 265.
Read at 1.4-3x grid crops; checked with the red outline on the reference (k1, k2); accepted at about +-5 px.
What happens: a cornflower drop at (320,96) (145) swells to a ball r ~38 (150-169, drifting 3-5 px); at 170 a white
tear opens at its lower left, 171-173 a white swirl tears it open and the white circle with the Spotify disc shows,
174-175 the blue splits into arms round the circle (white circle (322,98.5) r 32.5), 176-178 the arms burst into spray
specks. A small drip hangs under the circle (180-183) and swells into a blob (190-208) that climbs over the lower half
of the disc; 209 it swirls round the disc; 210 the circle jumps up to (320,81) r 31 and the blob bursts sideways
while the cornflower PILL comes out under it (213 overshoot x 246-387, y 105-137, with two clear bubbles); hold: pill
x 255-379, y 111-132 (radius 8), in front of the circle's bottom. Exit: 249 the pill melts into its two ends and a
strip, 251 a blob splats out of the circle, 252 a big lumpy splat covers both (x 271-378, y 40-140), 254 it bursts
into a ring of 13 drops round the shrinking circle, 256 a few specks, 258-260 the white circle is two shrinking
crescent pieces, 263 a last white speck.
Corrections to the LIST: the circle first settles LOWER, at (322,98.5) (1080p (966,296)), and only rises to (320,81)
(1080p (960,243)) at 210 (7.00) when the pill comes; the pill is y 111-132 sim (333-396 px); the exit starts at 249
(8.30) with the pill melting before the splat; the words show to ~8.43.
Lists (back to front): DRAWINGS_white (#ffffff, the icon's white circle; the Spotify disc with its arcs is one round
HOLE for the Flip logo, also in 172-173 when it shows through the torn ball; the crescent pieces of the exit; two clear
bubble rings at 211/213), DRAWINGS (#5b8ef5, cornflower: the ball, arms, drip, blob, pill, splat, specks; in front).
Text (TITLES, front): «Share My Song» white bold rounded sans on the pill, x 260-374, cap top 116, baseline 128
(cap ~12.3 at 3x on 225), centre (317,122), from 210 (7.0 s, behind the burst) to 253 (8.43 s).
Inner streaks (second pass): DRAWINGS_vein (#4a79dd, the darker blot and ring inside the splat, 251-252) and
DRAWINGS_glint (#ffffff, its white glints).
Not captured: the lighter blotches on the ball (152-169: faint, the footage shows through), the white streaks inside the tear (171) and the exact arm
shapes of 173-174 (simplified to a ring and three strokes), the white circle partly hidden by the blue arms, the
spray specks after 178 and round the pill 214-218 (drifting specks: skipped),
the small blue piece of the disc left at 258-260 (part of the logo: a hole), specks under ~2 px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («Share My Song») is not copied: the titles say
«Comparte mi tema» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the
old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""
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


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: corners read off the grid, arcs of radius r."""
    pts = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        pts += [(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30))) for k in range(4)]
    out = []
    for i in range(len(pts)):
        (ax, ay), (bx, by) = pts[i], pts[(i + 1) % len(pts)]
        n = int(math.hypot(bx - ax, by - ay) / max(1.0, r * 0.5))
        out += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in out])


def ICON(cx=322, cy=98.5, r=32.5, dx=321, dy=98.5, dr=17.5):
    """The white circle with the Spotify disc (and its arcs) as one round HOLE for the Flip logo."""
    return [D(cx, cy, r, r), HD(dx, dy, dr, dr)]


def SPECKS(*c):
    return [D(x, y, r, r) for x, y, r in c]



HOLD = (320, 81, 31, 317, 82, 15)   # the icon after the pill comes (read at 3x on 225)


def RING(cx, cy, r, hw=0.7):
    n = max(8, int(r * 2))
    return S([(cx + r * math.cos(2 * math.pi * k / n), cy + r * math.sin(2 * math.pi * k / n)) for k in range(n + 1)],
             [hw] * (n + 1))


def RINGS(*c):
    return [RING(x, y, r, 0.7) for x, y, r in c]

# (frame, blue, white) -- blue = cornflower liquid (DRAWINGS, in front), white = the icon's white circle (behind)
_E = [
    # 145 a cornflower drop appears in the middle of the pane
    (145, [D(320, 95.5, 2.5, 2.5)], []),
    (146, [D(319.4, 96.7, 9.7, 9.7)], []),
    (147, [D(319.4, 95.5, 15, 15)], []),
    (148, [D(320.5, 96, 24, 24)], []),
    # 150 a ball r ~37, wobbling a little (147-169)
    (150, [D(320, 96, 35, 35.5)], []),
    (152, [D(320, 97, 37, 37.5)], []),
    (155, [D(319.5, 96.8, 38.5, 38.7)], []),
    (158, [D(323.5, 96.8, 38.5, 38.7)], []),
    (162, [D(325, 92, 38, 39)], []),
    (166, [D(321.5, 90, 38.5, 39)], []),
    (168, [D(320, 91.5, 39, 39.5)], []),
    # 170 a white tear opens at its lower left
    (170, [D(320, 92, 39, 40)], [D(310, 116, 10, 6, -15)]),
    # 171 the white swirl tears the ball open
    (171, [P([(276, 90), (282, 65), (300, 50), (322, 47), (345, 52), (362, 68), (368, 90), (362, 112), (350, 128),
              (330, 135), (305, 133), (285, 122)]), HD(311, 110, 19, 17),
           S([(300, 100), (310, 96), (322, 100), (326, 110), (318, 118)], [3, 4, 4, 3, 2])],
     [D(311, 110, 19, 17)]),
    # 172 the white circle with the disc shows through the torn ball
    (172, [P([(277, 92), (281, 68), (296, 52), (320, 45), (344, 50), (360, 66), (367, 90), (362, 115), (350, 132),
              (325, 137.5), (300, 134), (283, 118)]), HD(313, 101, 26, 24)],
     [D(313, 101, 26, 24), HD(317, 99, 12.5, 12.5), D(311, 72.5, 5, 3)]),
    (173, [P([(272.5, 92), (277, 68), (294, 51), (320, 46), (346, 51), (362, 68), (367.5, 92), (363, 118), (350, 134),
              (325, 138), (298, 135), (280, 120)]), HD(316, 103, 26, 29)],
     [D(316, 103, 26, 29), HD(321, 100, 16, 16), D(317.5, 69.5, 6, 4)]),
    # 174 the blue splits into arms round the white circle
    (174, [S([(290, 128), (281, 105), (285, 75), (300, 57), (318, 50), (335, 52)], [4, 6, 6, 5, 4, 3]),
           S([(330, 50), (350, 58), (362, 78), (366, 100), (362, 120), (352, 135)], [3, 5, 7, 7, 5, 3]),
           D(316, 49, 14, 6)],
     ICON(322, 97, 31, 322.7, 100, 18)),
    (175, [S([(287, 51), (279.5, 60), (277, 88), (287, 103)], [3, 4, 3, 1.5]),
           S([(287, 50), (300, 45), (318, 44), (335, 47), (347, 54)], [2.5, 3.5, 3.5, 3, 3]),
           S([(347, 54), (359.5, 78.5), (362, 104), (354.5, 128.5)], [3, 4, 3.5, 2])],
     ICON(322, 98.5, 32.5, 321, 100, 18)),
    # 176 the arms burst into spray specks round the circle
    (176, [D(283, 55, 8, 4)] + SPECKS((307.5, 52.5, 3), (337.5, 47.5, 3), (355, 52.5, 4), (365, 60, 3), (285, 80, 2),
                                      (347.5, 80, 2), (290, 115, 2), (345, 120, 2.5), (357.5, 115, 2), (300, 125, 2.5),
                                      (330, 132.5, 2.5), (365, 90, 2)),
     ICON()),
    (178, SPECKS((277, 55, 3), (287, 62.5, 2.5), (307, 75, 2), (347, 122.5, 2), (362, 102.5, 2), (317, 47.5, 2)),
     ICON()),
    # 180 hold of the white circle (322, 98.5) r 32.5; a small blue drip under it
    (180, [D(315, 129, 10, 3)], ICON()),
    (183, [D(310, 127, 8.5, 4)], ICON()),
    # 190 the drip swells into a blob under the circle
    (190, [P([(296, 124), (302, 118), (312, 116), (322, 117), (327, 123), (326, 131), (318, 136), (305, 136),
              (297, 132)])], ICON()),    (195, [P([(292, 122), (298, 113), (310, 110), (322, 111), (330, 118), (328, 128), (318, 132), (300, 132)])], ICON()),
    (200, [P([(290, 124), (294, 112), (305, 106), (320, 105), (332, 110), (336, 120), (332, 131), (318, 136),
              (300, 135)])], ICON()),
    # 204 the blob climbs over the lower half of the disc
    (204, [P([(288, 120), (290, 103), (297, 90), (306, 85), (316, 90), (322, 93), (330, 86), (340, 85), (346, 95),
              (345, 110), (338, 124), (325, 135), (305, 138), (292, 132)])], ICON()),
    (206, [P([(290, 125), (292, 105), (298, 92), (308, 84), (322, 81), (336, 85), (346, 95), (350, 110), (345, 125),
              (332, 135), (312, 137), (296, 134)])], ICON()),
    (208, [P([(289, 125), (292, 108), (300, 95), (312, 86), (326, 80), (338, 82), (346, 92), (349, 108), (344, 124),
              (330, 134), (310, 136), (295, 133)])], ICON()),
    # 209 it swirls round the disc
    (209, [P([(300, 72), (320, 68), (338, 72), (348, 85), (350, 105), (346, 125), (335, 138), (315, 140), (295, 138),
              (280, 130), (276, 120), (285, 112), (298, 112), (305, 105), (303, 92), (298, 80)]), HD(321, 100, 9, 13)],
     ICON()),
    # 210 the circle jumps up to (320, 81); the blob bursts sideways and the pill comes out under it
    (210, [RR(262, 113, 360, 134, 8),
           S([(300, 62), (290, 78), (300, 95), (318, 108), (330, 112), (318, 122), (295, 128), (275, 126)],
             [3, 4, 5, 6, 5, 5, 4, 3]),
           D(337, 90, 8, 10), D(269, 84, 2, 2), D(275, 113.5, 3, 3)], ICON(*HOLD)),
    (211, [RR(255, 111, 381, 136, 9), P([(346, 74), (354, 72), (360, 82), (358, 96), (352, 105), (346, 96)]),
           S([(316, 99), (312, 110), (318, 120), (322, 128)], [2.5, 4, 4, 3])], ICON(*HOLD) + RINGS((284, 55, 5), (349, 57.6, 5))),
    (213, [RR(246, 105, 387, 137, 10), D(374, 90, 7, 10)], ICON(*HOLD) + RINGS((284, 55, 5), (346, 57.6, 6))),
    # 215-247 hold: the pill x 255-379, y 111-132 (radius 8) in front of the circle (320, 81) r 31, disc (317, 82) r 15
    (215, [RR(255, 111, 379, 132, 8)], ICON(*HOLD)),
    # 249 the pill melts into its two ends and a thin strip
    (249, [RR(254, 112, 279, 131, 7), RR(356, 112, 381, 131, 7), S([(275, 131), (300, 134), (330, 134), (358, 131)],
                                                                   [3, 3, 3, 3])], ICON(*HOLD)),
    # 251 a blue blob splats out of the circle
    (251, [P([(303, 85), (312, 74), (325, 72), (338, 76), (346, 88), (344, 100), (335, 108), (320, 110), (306, 104)]),
           RR(251, 116, 269, 130, 6), RR(369, 112, 383, 130, 6)], ICON(*HOLD)),
    # 252 a big lumpy splat covers circle and pill
    (252, [P([(300, 45), (318, 40), (335, 44), (350, 52), (362, 62), (368, 78), (375, 95), (372, 112), (378, 125),
              (365, 135), (345, 138), (320, 140), (295, 138), (278, 130), (272, 115), (276, 98), (271, 82), (278, 65),
              (288, 52)])], ICON(*HOLD)),
    # 254 it bursts into a ring of drops round the shrinking circle
    (254, SPECKS((275.7, 43.6, 4), (304, 40, 3), (325.7, 43.6, 5), (354, 57.9, 5), (365, 79, 4), (375.7, 97, 5),
                 (372, 118.6, 6), (358, 136, 5), (329, 136, 4), (300.7, 136, 5), (272, 122, 6), (261, 93.6, 5),
                 (268, 68.6, 4)), ICON(317, 85, 27, 317, 85, 14)),
    (256, SPECKS((376, 57.9, 2), (376, 122, 4), (255, 86, 3)), ICON(321, 83, 30, 319, 84, 15)),
    # 258 the white circle breaks into crescent pieces that shrink
    (258, [], [S([(296, 97), (291, 84), (293, 70), (301, 59), (313, 53.6), (326, 54)], [2, 4, 5, 5, 4, 1.5])]),
    (260, [], [S([(290, 60), (300, 50), (312, 46), (322, 48)], [1.5, 3, 3, 1]), D(290, 85.7, 4, 4)]),
    (263, [], [D(337, 85.7, 3, 2)]),
    (265, [], []),
]

FRAMES = [e[0] for e in _E]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [e[1] for e in _E]
DRAWINGS_white = [e[2] for e in _E]
# ---- the inner streaks (vetas) of the splat, drawing by drawing: darker blue lines and white glints inside it ----
_VEIN = {
    # 251  a darker blot and a darker band at the blob's right
    251: [D(323, 90, 11, 3.5), S([(337, 92), (339, 99), (338, 106)], [1, 2, 1])],
    # 252  a darker ring round the white middle of the splat
    252: [S([(292, 108), (286, 96), (288, 84), (296, 78), (310, 75), (325, 75), (338, 78), (348, 86), (352, 96),
             (348, 106), (338, 113), (322, 116), (306, 114), (296, 110)],
            [2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2])],
}
_GLINT = {
    251: [S([(307, 88), (305, 95), (306, 102)], [0.8, 1.2, 0.8]), S([(323, 98), (327, 96)], [0.8, 1]),
          S([(318, 77), (326, 76)], [0.8, 1])],
    252: [S([(290, 57), (300, 53), (312, 52), (320, 54)], [0.8, 1.5, 1.5, 0.8]),
          S([(337, 82), (342, 85), (346, 90)], [0.8, 1.5, 0.8])],
}
DRAWINGS_vein = [_VEIN.get(e[0], []) for e in _E]
DRAWINGS_glint = [_GLINT.get(e[0], []) for e in _E]
ORDER = ["DRAWINGS_white", "DRAWINGS", "DRAWINGS_vein", "DRAWINGS_glint"]   # back to front
COLOURS = {"DRAWINGS": "#5b8ef5", "DRAWINGS_white": "#ffffff", "DRAWINGS_vein": "#4a79dd", "DRAWINGS_glint": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "Comparte mi tema", "cx": 317, "cy": 122, "size_px": 10.7, "colour": "#ffffff", "t_in": 7.0, "t_out": 8.433,
     "front": True},
]

# The «Tu logo» slot over the Spotify disc hole: in the low circle, then in the raised circle over the pill (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 322, "cy": 99, "size": 30, "t_in": 5.8667, "t_out": 7}, {"cx": 317.5, "cy": 82.5, "size": 26, "t_in": 7, "t_out": 8.4}]
