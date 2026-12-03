"""Footage stand-ins (audit of 2026-12-02): a list that painted the reference's footage (an old page, a window onto the
next shot, a black screen) in a flat colour is left out of the render (IGNORE) and cut out of the lists behind it, so
the user's footage shows there instead.

    DRAWINGS = cut_out(DRAWINGS, DRAWINGS_black)

Every shape of the stand-in becomes a hole in the list behind it. A hole of the stand-in (where the list behind showed
through it) gives that list back only where the list was there: it is re-added when most of the hole's area was
covered by the list in the same drawing (our own numbers, rendered with ref_draw), so holes that showed footage stay
footage."""

from __future__ import annotations


def _flip(it):
    return (it[0][1:] if it[0].startswith("h") else "h" + it[0],) + tuple(it[1:])


def cut_out(behind, standin):
    import ref_draw
    out = []
    for d, s in zip(behind, standin):
        d = list(d)
        if s:
            base = ref_draw.render(d) if d else None
            for it in s:
                if not it[0].startswith("h"):
                    d.append(_flip(it))
                elif base is not None:
                    shape = ref_draw.render([_flip(it)])
                    if shape.sum() and (shape & base).sum() > 0.5 * shape.sum():
                        d.append(_flip(it))
        out.append(d)
    return out
