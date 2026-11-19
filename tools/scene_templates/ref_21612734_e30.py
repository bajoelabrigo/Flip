"""21612734 E30 (Transicion: estrella blanca que estalla), drawing by drawing. STATUS: NOT STARTED (no drawings yet) -
resume at frame 1788 (drawing 0).
Notes read so far (ovn sheets, 0.5x-2.5x): every frame from 1788 on is a new drawing (30 a second, ref_frames lists
every frame 1787-1827). 1787 is clean text; 1788 (59.60 s) the first thin white spikes cross the text from about
(314,180); 1789-1791 the spikes lengthen into a white star (5-6 long spikes, tips e.g. (294,72), (237,104),
(387,82), (287,276) at 1792) with thin dark cracks inside; from about 1797 a black star-shaped hole opens in the
middle of the white star and grows; the white becomes a jagged ring that sweeps outwards and off screen
(about 1808-1820); a white jagged strip stays at the right edge to about 1825+ (check where it ends); the next
element (fire, «YOU ALWAYS...») starts underneath at about 60.57 s.
Plan: DRAWINGS = white star / ring (P, outline read round every spike), DRAWINGS_black = the black star (P, colour of
the page, about #0d0d0d) in front, since in the reference the black covers the text (it is not a hole showing the
text). The E29 TITLES end at 60.3 under this cover. The text grows slowly during this element (not capturable).
Sim px. --box 0,0,640,360 once the ring is big."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


FRAMES = []
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = []
DRAWINGS_black = []
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_black": "#0d0d0d"}
