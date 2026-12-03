"""21114145 w13 (white wipe to black with a curl), drawing by drawing: 50 drawings at 24 drawings/s (38.600 s on), read
by eye off the grid and written by hand. Sim px. It is the same hand-drawn wipe as w08 (checked drawing by drawing
over this stretch of the reference with ref_overlay): a white splat grows until it covers the screen, then a BLACK
liquid pours in from the top left as a curling wave (where w08 lets the blue come back) and leaves a curl of white that
spins into a hook. The hook then becomes the splash that reveals the end title (40.47 s on): that splash and the
text are not drawn here; only the hook, two slivers and the last white corner at the top right are kept until they go.

DRAWINGS        the white liquid (front)
DRAWINGS_black  the black liquid (behind the white; the white has holes where the black shows)
FOOTAGE AUDIT (2026-12-02): DRAWINGS_black is not ink: it is the end screen behind the wipe (footage: with the dark
levels raised its «FX BOX / ANIMATION STUDIO» watermark shows in the black). Over a real clip it painted black over
the user's video, so it is in IGNORE; nothing behind it needed cutting."""

import ref_21114145_w08 as w08
from ref_21114145_w08 import FULL, HP, P


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


COLOURS = {"DRAWINGS_black": "#000000"}
IGNORE = ("DRAWINGS_black",)   # stand-in for footage, not liquid: see the docstring

TIMES = [38.6000, 38.6667, 38.7000, 38.7333, 38.7667, 38.8333, 38.8667, 38.9000, 38.9333, 39.0000, 39.0333, 39.0667,
         39.1000, 39.1667, 39.2000, 39.2333, 39.2667, 39.3333, 39.3667, 39.4333, 39.4667, 39.5000, 39.5333, 39.6000,
         39.6333, 39.6667, 39.7000, 39.7667, 39.8000, 39.8333, 39.8667, 39.9333, 39.9667, 40.0000, 40.0333, 40.1000,
         40.1333, 40.1667, 40.2000, 40.2667, 40.3000, 40.3333, 40.3667, 40.4333, 40.4667, 40.5000, 40.5333, 40.5667,
         40.6000, 40.6333]

_NFULL = len(P(FULL))


def _black_of(items):
    """The black of a w08 drawing whose blue comes back as black here: w08's blue holes as shapes, minus its white
    pockets (the hand-typed outlines are the same ones)."""
    body = items[_NFULL:] if items[:_NFULL] == P(FULL) else []
    out = [(it[0][1:],) + tuple(it[1:]) for it in body if it[0] in ("hs", "hd", "hp")]
    out += [("h" + it[0],) + tuple(it[1:]) for it in body if it[0] in ("s", "d", "p")]
    return out


# 0-18: the white splat grows and covers the screen (w08 drawings 0-18); 19-44: the black wave (w08 drawings 20-45).
DRAWINGS = [list(w08.DRAWINGS[k]) for k in range(19)] + [list(w08.DRAWINGS[k]) for k in range(20, 46)]
DRAWINGS_black = [[] for _ in range(19)] + [_black_of(w08.DRAWINGS[k]) for k in range(20, 46)]

# 45-49: the hook sinks into the black, the slivers fade, the last white corner at the top right closes.
_CORNERS = [
    [(547, -5), (650, -5), (650, 93), (640, 93), (627, 73), (607, 47), (580, 20)],
    [(578, -5), (650, -5), (650, 84), (640, 84), (625, 55), (600, 22)],
    [(590, -5), (650, -5), (650, 60), (640, 60), (625, 33), (605, 10)],
    [(600, -5), (650, -5), (650, 27), (640, 27), (622, 12)],
    [(613, -5), (650, -5), (650, 20), (640, 20), (625, 6)],
]
_HOOKS = [
    [S([(91, 187), (90, 200), (89, 215), (90, 228)], [0.5, 1.8, 1.8, 0.5]), S([(172, 104), (185, 100), (199, 96)],
                                                                              [0.5, 1.8, 0.5]),
     *P([(160, 303), (180, 300), (213, 287), (237, 277), (252, 263), (257, 240), (255, 213), (240, 203), (213, 217),
         (220, 230), (230, 247), (227, 263), (213, 273), (187, 287)])],
    [D(92, 223, 1.5, 9), D(175, 105, 7, 1.5, -20),
     *P([(209, 293), (240, 276), (258, 258), (267, 222), (258, 213), (240, 222), (236, 240), (229, 262), (213, 284)])],
    [D(90, 223, 1.5, 8), D(175, 104, 7, 1.8, -25),
     *P([(210, 293), (230, 283), (250, 273), (263, 253), (267, 227), (257, 213), (240, 220), (237, 237), (230, 260),
         (217, 283)])],
    [D(95, 238, 1.5, 7, -20), D(165, 110, 2, 4, 40),
     *P([(240, 271), (253, 258), (259, 236), (253, 218), (240, 218), (236, 240), (238, 262)])],
    [D(100, 248, 1.2, 4, -30), D(160, 117, 0.8, 1.5),
     *P([(252, 243), (257, 230), (260, 213), (253, 213), (250, 230)])],
]
for _c, _h in zip(_CORNERS, _HOOKS):
    DRAWINGS.append(P(_c) + _h)
    DRAWINGS_black.append(P(FULL) + HP(_c) + [("h" + it[0],) + tuple(it[1:]) for it in _h])
