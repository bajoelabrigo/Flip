"""21612734 E19 (Elemento: remolino blanco), drawing by drawing. STATUS: IN PROGRESS - 6 drawings done (1227, 1229,
1230, 1231, 1232 and the hold 1228), RESUME FROM FRAME 1234 (then 1235, 1236, 1237, 1239, 1240, 1241, 1242, 1244,
1245, 1246, 1247; gone at 1248 - check with ref_frames 40.6-42.0). From 1234 the blob is bigger than x 225-425 /
y 95-275: use --box 210,90,435,295 (or two halves at scale 3.5-4; reading at scale 2-3 came out 2-4 px too narrow
on E18, so read edges at scale >= 3.5 with step 5). Drawings 0-4 checked with the overlay (235,95,425,280 at 1.6).
Read by eye off the grid (--box 280,95,420,200 at scale 3.5, 330,80,430,200 at 4, 225,95,425,275 at 2.5; step 5) and
written by hand. Sim px.
What happens: a white sliver appears up and right of the middle (x ~308, y 115), stretches into an arc that swings
clockwise round into a crescent, closes into a C-shaped blob (x 244-415, y 101-274), which spins and breaks into a ring
of curved dots and dashes that thin out and vanish.
Colours: DRAWINGS = #ffffff (flat white on the dark vignette page).
No text."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def P(pts):
    return ("p", pts)


FRAMES = [1227, 1229, 1230, 1231, 1232]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [
    # 0 1227 (held 1228): a small sliver
    [S([(305.2, 117.2), (308, 115), (311.4, 112.8)], [0.5, 1.3, 0.6])],
    # 1 1229: it stretches to the right
    [S([(304.6, 116.4), (310, 113.5), (316, 111), (322, 110), (330, 109.5), (338, 109.8), (344, 110.6),
        (348.5, 110.5)], [0.5, 1.5, 2, 2.4, 2.5, 2.4, 2, 1])],
    # 2 1230: an arc swinging down on the right, a drip at its lower end
    [P([(318.8, 109), (323.2, 106.6), (333.2, 105.4), (345.8, 104.3), (354.5, 105), (364.5, 108.8), (374.5, 115),
        (382, 122.5), (389.5, 130), (395.8, 138.8), (400.8, 147.5), (402.5, 155), (402.5, 162.5), (400.8, 168.8),
        (398.3, 171.3), (396.5, 175), (394.5, 180), (392, 183), (389.5, 180), (389, 176), (387, 168.8), (385, 170),
        (382, 157.5), (377, 143.8), (372, 135), (364.5, 126.3), (357, 120.5), (349.5, 116.8), (339.5, 113.8),
        (333.2, 112), (323.2, 111.4)])],
    # 3 1231: a crescent from the top round the right to the lower left, a notch near its lower tip
    [P([(342.2, 103.8), (357, 107), (369, 117), (383, 131), (397, 145), (407, 157), (412.2, 165), (415, 179),
        (417, 191), (416, 207), (411, 223), (401, 239), (388, 249), (366, 256), (345, 257), (329, 253), (317, 247),
        (305, 235), (297, 223), (296.2, 213), (303, 213), (311, 219), (320.2, 225), (323, 215.8), (337, 215),
        (353, 215), (363, 211), (373, 199), (381, 185), (386.2, 171), (387, 159), (383, 143), (375, 131), (363, 119),
        (351, 110.2), (343.8, 106.2)])],
    # 4 1232: it closes into a C-shaped blob, a lip on the upper left
    [P([(358.6, 101), (371.4, 105), (383.4, 119), (395.4, 135), (403.4, 151), (408.2, 165), (409.4, 179),
        (407.4, 193), (413.4, 197), (414.6, 207), (413.4, 223), (407.4, 239), (397.4, 253), (383.4, 263),
        (367.4, 271), (351.4, 274), (327.4, 271), (303.4, 265), (283.4, 259), (269.4, 257), (259.4, 247),
        (251.4, 233), (245.4, 215), (244.2, 195), (247.4, 175), (254.6, 159), (263.4, 149), (271.4, 145),
        (276.2, 142.2), (279.4, 145), (291.4, 141.8), (303.4, 141), (311.4, 143), (317.4, 149), (319.4, 153),
        (309.4, 155.8), (299.4, 159), (302.6, 165), (305.4, 173), (309.4, 179), (305.4, 185), (303.4, 195),
        (305.4, 203), (319.4, 205), (339.4, 207), (355.4, 203), (367.4, 193), (371.4, 179), (371.4, 159),
        (367.4, 143), (361.4, 127), (358.6, 113), (357.4, 105)])],
]
COLOURS = {"DRAWINGS": "#ffffff"}
