"""38264631 E50 (Título: «THANKS FOR WATCHING!» / «CHECK OUT OUR PORTFOLIO FOR MORE...» -- on the black page the
first line rises into place from under a straight edge at y ~181 (1486-1492), the second line rises the same way
under y ~212 (1494-1501); both then hold still until the yellow and white liquid wipe (E51) covers them from 52.4
and the page is gone by 53.6). No drawn effect round the text: nothing but the two lines moves on the page (checked
frame by frame 1486-1501 and every 6th frame 1478-1580). The text stays a text clip: TITLE.
Line 1: white, bold sans caps, x 92-549, caps y 155-180 (cap height ~25 sim px). Line 2: orange-yellow #f5b21e,
the same font, x 135-509, caps y 199-211 (cap height ~12 sim px). Sim px.

Not captured: the rise from under the edge (a wipe-up reveal of each line, 0.2 s), the second line's own colour
and smaller size (TITLE has one colour and one size: line 2 is written in the same text), the thin dark cuts in
the white letters.
TITLE AUDIT (2026-12-02): the source promo's own marketing text («CHECK OUT OUR PORTFOLIO FOR MORE...») is not copied:
the titles say «MIRA NUESTRO TRABAJO PARA VER MÁS...» (neutral sample text the user edits) at the same place; sizes and
letter positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference. Size 25 (was 34): both lines now fit the frame (at 34 the second line was wider
than the frame and wrapped).
TITLE AUDIT (2026-12-03): the source promo's own English sample text («THANKS FOR WATCHING!») is not copied: the
titles say «¡GRACIAS POR VER!» (Spanish sample text the user edits) at the same place; sizes and letter positions
refitted to the old line widths (measured with PIL on the same font). Everything above about the text describes the
reference. Size 25 kept (line 2 is still the widest). DURATION FIX (2026-12-03): TIMES had a single entry, so the
element lasted 2 frames (~0.07 s) and the title was cut at once; a second, empty drawing at 1608 (53.6 s, the title's
t_out) makes the element last the whole hold (49.53-53.6 s)."""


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


TIMES = [round(1486 / 30.0, 4), round(1608 / 30.0, 4)]   # the hold: the element lasts as long as the title
DRAWINGS = [
    # 0  1486  nothing drawn: the title rises in
    [],
    # 1  1608  the page is gone (end of the title)
    [],
]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
TITLE = {"text": "¡GRACIAS POR VER!\nMIRA NUESTRO TRABAJO PARA VER MÁS...", "cx": 320, "cy": 186, "size_px": 25,
         "colour": "#ffffff", "t_in": 49.53, "t_out": 53.6}
