"""23555189 E10 (Transicion: mancha blanca y violeta, pink wall to the papers), drawing by drawing. Sim px.
--box 0,0,640,360. 30 fps, on ones.
STATUS: done -- 48 drawings, frames 919-966 (30.633-32.20 s), the last one empty. Starts at 919 (30.633 s: 918
is clean pink wall, 919 has the white tongue at the bottom-left corner).
What happens: it is E03's blob (the same white tongue -> wavy strand -> full flood, checked side by side: the white
of 919-927 lies on E03's 180-188 within 2-4 px) used as FOUR stacked layers that start one after another:
white at 919, orchid violet at 927, deep purple at 935, and the papers (the next shot) at 940. Each colour shows its
own blob minus the next layer's blob: 919-926 the white tongue curls up and floods; 927-934 the violet tongue
(E03's dark tongue) rises into the S curl and the long arm, with white drops left in it; 935-939 the purple follows
inside the violet; 940-949 the papers cut in from the bottom left the same way (purple drops left on them); 950 the
white is gone; 951-957 violet and purple scraps at the top and the right; 958-965 a purple knob and drops at the
bottom (420-490, 300-360); 966 clear.
How it is drawn: NOT redrawn from scratch -- the pack repeats E03's artwork exactly (LIST: E10 = the BLOB with a
second colour layer), so each layer is our own hand-read E03 numbers (blob s frames after the layer starts = E03
frame 180+s; E03's footage holes -> this blob's holes, E03's next-shot tongue dropped), and each drawing is the
layer's blob minus the next one's (_layer). Every frame 919-962 was checked against its own E10 frame with the
coloured render and red outline (929-959 at 0.55x full frame, 919-927 at 0.75x, the start of the papers at 1.5x,
the end at 1.8x); the layer starts (927, 935, 940) were set by eye off those checks. 962-965 hand-read at 1.8x.
Lists: DRAWINGS (white #ffffff), DRAWINGS_violet (orchid #c85fcf), DRAWINGS_purple (deep purple #8a2c95), back to
front; the pink wall and the papers that show through are always holes (nothing drawn).
Not captured: per-layer differences from E03 under ~4 px (the layers are E03's numbers, not re-read); the papers'
start 940-941 is E03's first tongue (the reference's is ~10 px shorter); specks under ~1 px.
"""
import ref_23555189_e03 as _E03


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


PAGE = [(-14, -14), (654, -14), (654, 374), (-14, 374)]
_E = dict(zip(_E03.FRAMES, _E03.DRAWINGS))


def _neg(it):
    return ("h" + it[0],) + tuple(it[1:]) if not it[0].startswith("h") else (it[0][1:],) + tuple(it[1:])


def _blob(s):
    """The blob s frames after it starts, as E03 drew it (E03 frame 180 + s): ("none"), ("tongue", items) or
    ("page", holes, readds) -- the page minus the footage holes, with white pieces put back over them."""
    t = 180 + s
    if s < 0:
        return ("none",)
    if t <= 185:
        return ("tongue", _E[t])
    if t >= 203:
        return ("page", [], [])
    d = _E[t]
    if t >= 199:   # E03 draws the white as pieces on the dark here: only the beach knob is still a hole
        return ("page", [it for it in d if it[0] == "hp" and min(y for _, y in it[1]) > 300], [])
    holes, readds = [], []
    for it in d[1:]:
        if it[0] == "hp" and min(x for x, _ in it[1]) <= -14 and max(y for _, y in it[1]) >= 374:
            continue   # E03's next shot (the dark tongue): not a hole of this blob
        if it[0] in ("hp", "hd"):
            holes.append(it)
        elif it[0] in ("s", "p"):
            readds.append(it)
    return ("page", holes, readds)


def _layer(s_own, s_next):
    """What a layer shows: its blob minus the next layer's (later) blob."""
    a, b = _blob(s_own), _blob(s_next)
    if a[0] == "none":
        return []
    if a[0] == "tongue":
        out = list(a[1])
    else:
        out = None
    if b[0] == "none":
        return out if out is not None else [P(PAGE)] + a[1] + a[2]
    if b[0] == "tongue":
        base = out if out is not None else [P(PAGE)] + a[1] + a[2]
        return base + [_neg(it) for it in b[1]]
    # both on the page: the next blob's holes minus this blob's holes
    res = [_neg(it) for it in b[1]] + [_neg(it) for it in b[2]] + a[1] + a[2]
    return res if b[1] else []


OFF_W, OFF_V, OFF_P, OFF_X = 919, 927, 935, 940
FRAMES = list(range(919, 963))
DRAWINGS, DRAWINGS_violet, DRAWINGS_purple = [], [], []
for _f in FRAMES:
    DRAWINGS.append(_layer(_f - OFF_W, _f - OFF_V))
    DRAWINGS_violet.append(_layer(_f - OFF_V, _f - OFF_P))
    DRAWINGS_purple.append(_layer(_f - OFF_P, _f - OFF_X))
# 962 the purple knob at the bottom is almost gone (hand-read at 1.8x): two purple drops left over the papers
DRAWINGS_purple[-1] = [D(437, 337, 3, 2.5, 20), D(420, 307, 2, 2), P([(452, 374), (458, 356), (466, 354), (472, 362),
                                                                    (476, 374)])]
# 963-965 the last purple drops shrink; 966 the papers are clear
for _f, _d in ((963, [D(437, 338, 2.5, 2, 20), D(421, 307, 1.5, 1.5)]), (964, [D(437, 339, 2, 1.5, 20), D(422, 306, 1, 1)]),
               (965, [D(434, 341, 1, 1)]), (966, [])):
    FRAMES.append(_f)
    DRAWINGS.append([])
    DRAWINGS_violet.append([])
    DRAWINGS_purple.append(_d)

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_violet", "DRAWINGS_purple"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_violet": "#c85fcf", "DRAWINGS_purple": "#8a2c95"}
STYLE = "flat"
