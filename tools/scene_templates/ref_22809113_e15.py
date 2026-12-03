"""22809113 E15 (Energía: línea de chispas -- two white arrow tips with a yellow edge shoot in from the left and right
edges (35.83), stretch into long thin spikes (35.90), meet as one line across the frame with a burst of white spikes
round the centre as the text EASY TO CUSTOMIZE appears (35.93), the spikes fly off as loose slivers and the line
thins (35.97-36.00), the line crackles into a wavy bolt across the frame with a few specks (36.07-36.10) and is gone
(36.13); then the same thing again in magenta 78 px lower, under EASY TO CHANGE COLOR (36.30-36.60)), drawing by
drawing: 16 drawings (35.8333 s on, every new drawing of the original; 35.8667 and 36.0333 are holds in the original,
and the gap 36.13-36.30 is one empty entry). Read by eye off the grid and written by hand. White core list in front of
the yellow rim list (the core widened by 1.2 px), yellow halo = GLOW; for the magenta pass the same white core goes in
front of the magenta rim list DRAWINGS_mag with its own halo GLOW_mag. --box 0,90,640,190 (two halves at 1.6),
burst at 220,60,420,230 x2.5; magenta at 0,170,640,270. Sim px.

STATUS: drawn, overlay-checked (red outline) on every drawing.
Frames: 35.8333-36.1000 yellow (7 drawings), 36.1333 empty, 36.3000-36.5667 magenta (7 drawings), 36.60 empty.
What happens: see above.
How drawn: the arrow tips and the line are tapered strokes (half-width read at each point: 25 px at the screen edge
down to a point); the spikes of the burst are strokes thick at the line and sharp at the tip (SP), the loose slivers
are strokes thick in the middle (SL); the wavy bolt is one stroke along its course.
The magenta pass: its frames were read off the grid and its tips, line and spikes sit exactly on the yellow ones
moved down 77.5 px (same x, same timing +0.4667 s): the overlay of the moved yellow drawings on the magenta frames
(every one of the 7) follows them, so the magenta drawings are the yellow numbers moved down (_down), not retyped.
What is checked: each drawing's outline against its own frame (ref_overlay, both halves of the line at 1.6, the burst
at 2.5), yellow and magenta.
Not captured: the soft yellow / purple bloom (GLOW); the hair-thin jags on the wavy bolt; the line's faint ends at
36.00 drawn at full length.
Note: the LIST says E08's star and ball «repeat E14/E15» -- E15 has no star and no ball (an arrow line and a spike
burst), so nothing of e08 is reused here.
Text (not drawn): TITLES below. Also seen after this element and not in the LIST: a cyan bolt that wipes over both
lines of text at 37.57-37.90 (it is where the text leaves).
TITLE AUDIT (2026-12-02): the source promo's own marketing text («EASY TO CUSTOMIZE / EASY TO CHANGE COLOR») is not
copied: the titles say «FÁCIL DE EDITAR / CAMBIA EL COLOR» (neutral sample text the user edits) at the same place;
sizes and letter positions refitted to the old line widths (measured with PIL on the same font). Everything above about
the text describes the reference."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def B(pts, w=0.8, a=0.3, b=0.3):
    """a thin bolt: centre line, half-width w, tapered ends"""
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


def SP(p0, p1, w=1.4):
    """a spike of the burst: thick at the line (p0), sharp at the tip (p1)"""
    m = ((p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2)
    return S([p0, m, p1], [w, w * 0.6, 0.2])


def SL(p0, p1, w=1.2):
    """a loose sliver: sharp at both ends, thickest in the middle"""
    m = ((p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2)
    return S([p0, m, p1], [0.3, w, 0.3])


TIMES = [35.8333, 35.9, 35.9333, 35.9667, 36.0, 36.0667, 36.1, 36.1333,
         36.3, 36.3667, 36.4, 36.4333, 36.4667, 36.5333, 36.5667, 36.6]

_Y = [
    # 0 35.83 two arrow tips shoot in from the edges
    [S([(-5, 146), (50, 145), (105, 141)], [25, 13, 0.3]), S([(645, 136), (590, 139), (537, 141)], [24, 15, 0.3])],
    # 1 35.90 they stretch into long thin spikes
    [S([(-5, 143), (125, 143), (249, 141)], [13, 6, 0.3]), S([(645, 138), (520, 141), (395, 141)], [13, 6, 0.3])],
    # 2 35.93 one line across the frame, a burst of spikes round the centre
    [S([(-5, 143), (160, 142), (320, 142), (480, 141), (645, 141)], [3.5, 4.5, 5.0, 4.5, 3.5]),
     SP((245, 140), (236, 118), 1.6), SP((247, 136), (260, 122), 1.2), SP((252, 146), (238, 190), 1.6),
     SP((306, 135), (286, 124), 1.4), SP((318, 135), (302, 95), 1.8), SP((322, 135), (322, 118), 1.0),
     SP((345, 135), (358, 106), 1.6), SP((355, 135), (370, 104), 1.4), SP((396, 135), (406, 95), 1.6),
     SP((286, 150), (282, 170), 1.2), SP((318, 152), (342, 188), 1.8), SP((338, 150), (360, 154), 1.2),
     SP((380, 156), (388, 160), 1.0), SP((400, 150), (407, 165), 1.2)],
    # 3 35.97 the spikes fly off as slivers, the line thins
    [S([(-5, 142.5), (320, 142), (645, 141)], [2.2, 2.8, 2.2]),
     SL((290, 78), (310, 112), 1.6), SL((268, 95), (286, 120), 1.5), SL((328, 116), (332, 102), 1.0),
     SL((322, 126), (330, 120), 0.8), SL((362, 125), (380, 76), 2.0), SL((392, 126), (406, 94), 1.5),
     SL((238, 126), (244, 124), 0.7), SL((298, 126), (308, 132), 1.0), SL((244, 162), (236, 190), 1.6),
     SL((286, 162), (266, 206), 1.8), SL((272, 150), (276, 160), 0.8), SL((318, 168), (313, 182), 1.0),
     SL((332, 172), (352, 206), 1.8), SL((356, 162), (376, 188), 1.8), SL((336, 152), (342, 158), 0.8),
     SL((402, 152), (408, 156), 0.8)],
    # 4 36.00 a thin line, small slivers further out
    [S([(-5, 142), (320, 142), (645, 141)], [0.6, 1.0, 0.6]),
     SL((288, 75), (300, 90), 1.0), SL((262, 92), (276, 106), 1.0), SL((336, 92), (333, 100), 0.8),
     SL((384, 64), (374, 92), 1.3), SL((380, 88), (370, 104), 0.9), SL((378, 102), (370, 128), 1.3),
     SL((408, 90), (402, 104), 1.0), SL((294, 122), (302, 128), 0.9), SL((332, 118), (328, 120), 0.7),
     SL((235, 125), (240, 124), 0.7), SL((234, 156), (240, 156), 0.7), SL((276, 154), (266, 180), 1.2),
     SL((262, 190), (272, 180), 1.0), SL((268, 192), (260, 220), 1.2), SL((240, 180), (234, 194), 1.0),
     SL((246, 178), (245, 182), 0.6), SL((316, 164), (312, 166), 0.6), SL((310, 182), (307, 190), 0.9),
     SL((344, 156), (350, 162), 0.9), SL((344, 192), (356, 208), 1.2), SL((368, 178), (380, 192), 1.2),
     SL((404, 158), (408, 158), 0.6), SL((404, 126), (408, 127), 0.6)],
    # 5 36.07 the line crackles into a wavy bolt, a few specks
    [B([(-5, 150), (3, 152), (16, 157), (25, 149), (37, 146), (50, 140), (59, 139), (75, 143), (94, 146), (109, 149),
        (122, 145), (134, 141), (147, 135), (162, 132), (175, 132), (187, 135), (200, 140), (220, 150), (236, 148),
        (260, 142), (280, 132), (300, 136), (324, 140), (352, 144), (372, 140), (392, 132), (408, 130), (418, 130),
        (432, 143), (457, 149), (482, 151), (507, 140), (532, 134), (557, 140), (589, 143), (595, 139), (614, 132),
        (626, 124), (636, 131), (645, 134)], 1.6),
     B([(47, 137), (52, 134)], 0.8), SL((284, 72), (288, 74), 0.6), SL((262, 90), (266, 92), 0.6),
     SL((380, 88), (382, 87), 0.6), SL((260, 196), (264, 194), 0.6), SL((378, 190), (382, 193), 0.6),
     SL((356, 210), (360, 212), 0.6), SL((260, 220), (261, 224), 0.6)],
    # 6 36.10
    [B([(-5, 143), (19, 145), (37, 147), (56, 144), (81, 140), (84, 132), (90, 136), (100, 135), (125, 137), (150, 139),
        (166, 147), (172, 152), (187, 147), (206, 143), (225, 140), (262, 134), (294, 139), (320, 140), (357, 143),
        (395, 140), (432, 140), (457, 135), (470, 131), (489, 140), (507, 146), (532, 149), (551, 151), (557, 143),
        (582, 139), (607, 140), (626, 137), (645, 140)], 1.6)],
    # 7 36.13 gone
    [],
]


def _down(items, dy=77.5):
    """the same drawing moved down (the magenta pass under the second line of text)"""
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", [(x, y + dy) for x, y in it[1]], it[2]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2] + dy, it[3], it[4], it[5]))
        else:
            out.append(it)
    return out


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


_M = [_down(d) for d in _Y]

DRAWINGS_core = _Y + _M
DRAWINGS = [_rim(d) for d in _Y] + [[] for _ in _M]          # yellow rim, first pass
DRAWINGS_mag = [[] for _ in _Y] + [_rim(d) for d in _M]      # magenta rim, second pass

COLOURS = {"DRAWINGS_mag": "#d23cf0", "DRAWINGS": "#ffd84a", "DRAWINGS_core": "#fffbe8"}
STYLE = "flat"
GLOW = ("#ffc21e", 10, 0.55)
GLOW_mag = ("#a020e0", 10, 0.6)

TITLES = [
    {"text": "FÁCIL DE", "cx": 272.5, "cy": 144, "size_px": 24, "colour": "#ffffff", "t_in": 35.9333, "t_out": 37.6667,
     "front": True},
    {"text": "EDITAR", "cx": 377.6, "cy": 144, "size_px": 24, "colour": "#ffd21e", "t_in": 35.9333,
     "t_out": 37.6667, "front": True},
    {"text": "CAMBIA", "cx": 264.3, "cy": 220, "size_px": 25, "colour": "#ffffff", "t_in": 36.4, "t_out": 37.6667,
     "front": True},
    {"text": "EL COLOR", "cx": 369.2, "cy": 220, "size_px": 25, "colour": "#ffc62a", "t_in": 36.4,
     "t_out": 37.6667, "front": True},
]
