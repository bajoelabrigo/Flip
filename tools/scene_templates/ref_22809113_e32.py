"""22809113 E32 (Electricidad: chispas blancas -- E31 shown again in plain white with no cyan and no glow: the zigzag
bolt (54.60, held 54.63), the frame of bands (54.67), the ring of crackle bands (54.70), the scattered pieces (54.73),
two blank frames (54.77-54.80), the narrower zigzag bolt (54.83), the jagged S (54.87), the split bolts (54.90), the
crackle pieces (54.93, held 54.97), the specks (55.00) and gone (55.03)), drawing by drawing: 14 drawings (54.60 s on,
every frame of the original). Not redrawn: every drawing is one of E31's (ref_22809113_e31), taken by reference after
an overlay of each E31 drawing on its E32 frame showed the same bands in the same places; the holds differ (E32 holds
the first bolt and the crackle pieces, and has two blank frames instead of one). --box 250,80,450,290 at 1.5 for the
mapping check, 2.5 for the look. The dark background and its watermark are not drawn. Sim px.

STATUS: reused from E31 by reference, overlay-checked (red outline) on every drawing against the E32 frames.
Frames: 54.6000 (E31 #0, held 54.6333), 54.6667 (#1), 54.7000 (#3), 54.7333 (#4), 54.7667-54.8000 blank, 54.8333
(#6), 54.8667 (#8), 54.9000 (#9), 54.9333 (#10, held 54.9667), 55.0000 (#11), 55.0333 gone.
What happens: see above. Here the band is white where E31 has cyan, and where E31's white core runs along the edges
the white band here is hollow (black inside), so each wide band is E31's cyan band in white with a hole down its middle.
How drawn: E31's cyan band strokes (DRAWINGS) in white; a stroke-shaped hole (HS) on the same centre line, half-width
0.45 of the band's, cut right after each band wider than 2.5; a pale grey edge list behind (0.5 px wider, its hole
0.5 px narrower).
What is checked: each reused drawing's outline against its own E32 frame (ref_overlay).
Not captured: the exact run of the black slits inside the bands (they break and wander in the frames; here one
straight slit per wide band); a hole can also nick a band it crosses.
"""
import ref_22809113_e31 as _e31

# E32 drawing -> E31 drawing
_MAP = [0, 0, 1, 3, 4, 5, 5, 6, 8, 9, 10, 10, 11, 13]

TIMES = [round(54.6 + f / 30.0, 4) for f in range(len(_MAP))]


def _hollow(items, grow=0.0):
    """E31's bands in white, each wide band with a slit down its middle (grow: widen the band, narrow the slit)"""
    out = []
    for it in items:
        pts, ws = it[1], it[2]
        out.append(("s", pts, [w + grow for w in ws]))
        if max(ws) > 2.5:
            out.append(("hs", pts, [max(0.0, 0.45 * w - grow) for w in ws]))
    return out


DRAWINGS_core = [_hollow(_e31.DRAWINGS[k]) for k in _MAP]
DRAWINGS = [_hollow(_e31.DRAWINGS[k], 0.5) for k in _MAP]

COLOURS = {"DRAWINGS": "#d6dcdc", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = None
