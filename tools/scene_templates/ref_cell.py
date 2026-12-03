"""Elements read off one cell of a reference's pack grid (26206919 E01-E10: a 4-2-4 grid of small cells) are drawn at
the cell's size in its corner of the frame: a transition then covers only that corner and a splash is a speck in a
corner (window QA 2026-12-03). Here the cell is blown up to the frame: a transition's cell COVERS the frame (a cut
lands under a full sheet), a splash's drawing is FITTED to about 60 % of the frame height, centred.
apply(mod, key) is called from ref_reveal.prepare, i.e. wherever the drawings are read (pack build, cutSec, artBox)."""

W, H = 640.0, 360.0

# key -> ("cover", (x0, y0, x1, y1) of the cell) | ("fit", None: the drawings' own extent)
CELLS = {
    "c26_e09": ("cover", (320.0, 255.0, 477.5, 360.0)),
    "c26_e10": ("cover", (480.0, 253.0, 640.0, 360.0)),
    **{f"c26_e0{i}": ("fit", None) for i in range(1, 9)},
}


def _pts(items):
    for it in items:
        if it[0] in ("p", "hp"):
            yield from it[1]
        elif it[0] in ("s", "hs"):
            yield from it[1]
        else:
            cx, cy, rx, ry = it[1:5]
            yield (cx - rx, cy - ry)
            yield (cx + rx, cy + ry)


def _move(items, k, ox, oy):
    out = []
    for it in items:
        if it[0] in ("p", "hp"):
            out.append((it[0], [(x * k + ox, y * k + oy) for x, y in it[1]]))
        elif it[0] in ("s", "hs"):
            out.append((it[0], [(x * k + ox, y * k + oy) for x, y in it[1]], [w * k for w in it[2]]))
        else:
            cx, cy, rx, ry = it[1:5]
            out.append((it[0], cx * k + ox, cy * k + oy, rx * k, ry * k) + tuple(it[5:]))
    return out


def apply(mod, key: str) -> None:
    if getattr(mod, "_cell_done", False) or key not in CELLS:
        return
    mod._cell_done = True
    mode, box = CELLS[key]
    lists = [n for n in dir(mod) if n == "DRAWINGS" or n.startswith("DRAWINGS_")]
    if mode == "cover":
        x0, y0, x1, y1 = box
        k = max(W / (x1 - x0), H / (y1 - y0))
        ox = W / 2 - (x0 + x1) / 2 * k
        oy = H / 2 - (y0 + y1) / 2 * k
    else:
        pts = [p for n in lists for d in getattr(mod, n) if d for p in _pts(d)]
        xs, ys = [p[0] for p in pts], [p[1] for p in pts]
        x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
        k = min(H * 0.6 / max(1.0, y1 - y0), W * 0.6 / max(1.0, x1 - x0), 4.0)
        ox = W / 2 - (x0 + x1) / 2 * k
        oy = H / 2 - (y0 + y1) / 2 * k
    for n in lists:
        setattr(mod, n, [(_move(d, k, ox, oy) if d else d) for d in getattr(mod, n)])
