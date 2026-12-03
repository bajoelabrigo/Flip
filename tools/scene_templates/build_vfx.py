"""Builds the Stock › Templates packages of the «Videos de base» elements (the ref_<video> sections drawn by hand,
docs/videos-base-estado.md) and renders their thumbnails and previews with a 0.32 app.

    py tools/scene_templates/build_vfx.py --exe "E:/FlipStudio/pruebas/FlipStudio-0.32-pasar/Flip Studio/flipstudio.exe"
    py tools/scene_templates/build_vfx.py --only t21,l39_e01 --no-render     (a section prefix or single elements)
    py tools/scene_templates/build_vfx.py --list

Each element becomes one native template (16:9, its liquid as shape clips over whatever the user has under it; the
project background is not inserted): id fx-<prefix>-<key> (fx-t21-e01). Category by family (transitions
«transition», lower thirds «lowerthird», the rest «vfx») and a tag vfx:<section> for the sections of Stock › VFX (the
server's category filter also matches tags).
publish.py gives every fx-* id minAppVersion 0.32.0 (clip groups, per-piece tone, the drawn-shape engine).
Packages go next to the others in tienda/plantillas/paquetes (build.py's layout), so publish.py and
publish_delta.py take them as they take any template.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import build  # noqa: E402
import ref_pack  # noqa: E402
import renderlock  # noqa: E402

# (video, prefix, Spanish names) of every ref section, recorded while the sections register.
SECTIONS: list[tuple[str, str, list[tuple[str, str]]]] = []
_register_pack = ref_pack.register_pack


def _recording_register_pack(video, prefix, elements, *args, **kwargs):
    SECTIONS.append((str(video), prefix, list(elements)))
    return _register_pack(video, prefix, elements, *args, **kwargs)


ref_pack.register_pack = _recording_register_pack

import vfx_liquid_gen as g  # noqa: E402
import vfx_water  # noqa: E402

FAMILY = {  # prefix letter -> (template category, Stock › VFX section tag, English family name, order base)
    # Jorge (2026-11-27): each element sits in its family's place in Plantillas (transitions in «Transiciones», lower
    # thirds in «Tercios inferiores», the rest in «Efectos VFX») AND in a section of Stock › VFX (tag vfx:<section>).
    "t": ("transition", "vfx:transiciones", "Liquid transition", 9100),
    "l": ("lowerthird", "vfx:tercios", "Liquid lower third", 9500),
    "y": ("intro", "vfx:titulos", "Liquid title", 9400),
    "a": ("vfx", "vfx:agua", "Water", 9700), "b": ("vfx", "vfx:agua", "Flat liquid", 9700),
    "c": ("vfx", "vfx:agua", "Liquid", 9700),
    "h": ("vfx", "vfx:humo", "Smoke", 9800), "f": ("vfx", "vfx:fuego", "Fire", 9850),
    "z": ("vfx", "vfx:electricidad", "Electricity", 9900), "x": ("vfx", "vfx:explosiones", "Explosion", 9950),
    "m": ("vfx", "vfx:accion", "Action FX", 9970),
}
SEED = 1


def _older_packs():
    """36189143 and 4498638 register their recipes one by one (vfx_water.register), not through register_pack."""
    out = []
    for video, prefix in (("36189143", "a36"), ("4498638", "b44")):
        names = sorted(n for n in g.RECIPES if n.startswith(prefix + "_"))
        out.append((video, prefix, [(n.split("_", 1)[1], g.RECIPES[n][1]) for n in names]))
    return out


def elements(only: set[str]):
    for video, prefix, elems in _older_packs() + SECTIONS:
        for n, (key, es) in enumerate(elems, 1):
            name = f"{prefix}_{key}"
            if name not in g.RECIPES:
                continue        # an element of the list that was never drawn (no module)
            if only and prefix not in only and name not in only:
                continue
            yield video, prefix, key, es, name, n


# Elements kept out of Stock: t21_e17 is all a stand-in for the next shot (footage audit 2026-12-02).
NOT_IN_STOCK = {"t21_e17"}


def best_moment(preview: Path, duration: float) -> float | None:
    """When the effect covers the most of the frame, read off an earlier preview (preview-wide.mp4): the card's moment
    for effects that are empty at 55 % of their length (a puff that has gone, specks between two bursts)."""
    import cv2
    cap = cv2.VideoCapture(str(preview))
    fps = cap.get(cv2.CAP_PROP_FPS) or 30.0
    best, at, i = -1.0, None, 0
    while True:
        ok, frame = cap.read()
        if not ok:
            break
        cover = float((cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY) > 40).mean())
        if cover > best:
            best, at = cover, i / fps
        i += 1
    cap.release()
    return None if at is None else min(max(at, 0.0), duration - 1 / 30)


def cut_moment(video: str, key: str, name: str | None = None) -> float | None:
    """For a transition: the moment its drawings cover the most of the frame (seconds from the first drawing), which
    the app lands on the cut between the two clips (template.json cutSec). Read off the drawings themselves, not a
    preview, so a black ink counts as much as a white one."""
    import importlib
    import numpy as np
    import ref_draw
    try:
        mod = importlib.import_module(f"ref_{video}_{key}")
    except ModuleNotFoundError:
        return None     # a36/b44: procedural recipes, the app cuts at the middle
    if name:
        import ref_reveal
        ref_reveal.prepare(mod, name)
    times = list(mod.TIMES)
    skip = set(getattr(mod, "IGNORE", ()))
    lists = [n for n in dir(mod) if (n == "DRAWINGS" or n.startswith("DRAWINGS_")) and n not in skip
             and (getattr(mod, "OPACITY_" + n.split("_", 1)[-1], 1.0) if n != "DRAWINGS" else 1.0) >= 0.5]
    covers = []
    for i, t in enumerate(times):
        m = None
        for n in lists:
            drawings = getattr(mod, n)
            if i < len(drawings) and drawings[i]:
                r = ref_draw.render(drawings[i])
                m = r if m is None else (m | r)
        covers.append(float(m.mean()) if m is not None else 0.0)
    if not covers or max(covers) <= 0:
        return None
    top = max(covers)
    # the first drawing within 2 % of the fullest: a sheet that fills and holds is cut as soon as it is full
    i = next(j for j, c in enumerate(covers) if c >= top - 0.02)
    return times[i] - times[0]


def art_box(video: str, key: str, W: int = 1920, H: int = 1080, name: str | None = None) -> list | None:
    """Where the element really draws over its whole length (template.json artBox, [x, y, w, h] in template px):
    the union of every drawing of every list plus its titles and logo slots, with a small margin. The app uses it
    to place the element in a video of another shape (a lower third near the bottom of a Short, a puff the same
    size against the short side) instead of fitting the whole 16:9 canvas."""
    import importlib
    import numpy as np
    import ref_draw
    try:
        mod = importlib.import_module(f"ref_{video}_{key}")
    except ModuleNotFoundError:
        return None     # a36/b44: procedural recipes (vfx_water), no drawn module -- they fill the frame anyway
    if name:
        import ref_reveal
        ref_reveal.prepare(mod, name)
    skip = set(getattr(mod, "IGNORE", ()))
    lists = [n for n in dir(mod) if (n == "DRAWINGS" or n.startswith("DRAWINGS_")) and n not in skip]
    x0 = y0 = 1e9
    x1 = y1 = -1e9
    for n in lists:
        for d in getattr(mod, n):
            if not d:
                continue
            m = ref_draw.render(d)
            ys, xs = np.nonzero(m)
            if len(xs):
                x0, x1 = min(x0, xs.min()), max(x1, xs.max())
                y0, y1 = min(y0, ys.min()), max(y1, ys.max())
    for tt in [getattr(mod, "TITLE", None)] + list(getattr(mod, "TITLES", [])):
        if tt and "text" in tt:
            sz = tt.get("size_px", tt.get("size", 40))
            lines = str(tt["text"]).split(chr(10))
            w = max(len(l) for l in lines) * sz * 0.62 / 2
            h = len(lines) * sz * 0.6
            x0, x1 = min(x0, tt["cx"] - w), max(x1, tt["cx"] + w)
            y0, y1 = min(y0, tt["cy"] - h), max(y1, tt["cy"] + h)
    for lg in getattr(mod, "LOGOS", []):
        r = lg["size"] / 2
        x0, x1 = min(x0, lg["cx"] - r), max(x1, lg["cx"] + r)
        y0, y1 = min(y0, lg["cy"] - r), max(y1, lg["cy"] + r)
    if x1 < x0:
        return None
    k = W / 640.0
    pad = 6
    x0, y0 = max(0.0, x0 - pad), max(0.0, y0 - pad)
    x1, y1 = min(640.0, x1 + pad), min(360.0, y1 + pad)
    return [round(x0 * k), round(y0 * k), round((x1 - x0) * k), round((y1 - y0) * k)]


def make_template(video, prefix, key, es, name, n):
    t = g.build(name, SEED)[0]
    category, section, family, base = FAMILY[prefix[0]]
    if prefix[0] != "t" and es.startswith("Transici"):
        # a pack's own transitions (23555189: swirls between the titles; the b44/c26 wipes) go with the transitions,
        # so the app lands them on the cut and covers a Short with them (window QA 2026-12-03: as «vfx» they stayed a
        # 16:9 band in a Short)
        category, section, family, _ = FAMILY["t"]
    num = re.sub(r"\D", "", key) or str(n)
    t.id = f"fx-{prefix}-{key}".replace("_", "-").lower()
    es_name = es.split(":", 1)[-1].strip() if ":" in es else es
    es_name = es_name[:1].upper() + es_name[1:]
    t.names = {"es": es_name, "en": f"{family} {prefix[1:]}-{num}"}
    t.category = category
    t.order = base + n
    tags = ["vfx", section, "videos-base", f"pack:{prefix}"]
    if prefix[0] == "l":
        tags.append("tercio")
    t.tags = tags
    box = art_box(video, key, t.w, t.h, name=name)
    if box is not None:
        t.art_box = box
    if category == "transition":
        at = cut_moment(video, key, name=name)
        if at is not None:
            t.cut_at = min(max(at, 0.0), t.duration)
    return t


# The app that renders the cards and previews: it has to be a 0.32 (clip groups, shape parts, the drawn-shape engine).
# build.py's default is a 0.14 build: with it every element made of a parts group renders BLACK (no liquid at all,
# smaller titles) -- that is how 107 packages built without --exe on 2026-12-01/03 got black previews and cards.
EXE = build.ROOT / "pruebas" / "FlipStudio-0.32-pasar" / "Flip Studio" / "flipstudio.exe"


def black_previews(jobs) -> list[str]:
    """The packages whose preview-wide.mp4 came out all black (an app too old for the parts, a failed render)."""
    import cv2
    bad = []
    for t, _render_path, pkg in jobs:
        cap = cv2.VideoCapture(str(pkg / "preview-wide.mp4"))
        peak = -1
        while True:
            ok, frame = cap.read()
            if not ok:
                break
            peak = max(peak, int(frame.max()))
            if peak > 20:
                break
        cap.release()
        if peak <= 20:
            bad.append(t.id)
    return bad


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", type=Path, default=EXE)
    ap.add_argument("--out", type=Path, default=build.DEFAULTS["out"])
    ap.add_argument("--work", type=Path, default=build.DEFAULTS["work"])
    ap.add_argument("--only", default="")
    ap.add_argument("--no-render", action="store_true")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--best-thumb", action="store_true",
                    help="take the card at the fullest moment of the package's earlier preview-wide.mp4")
    args = ap.parse_args()
    vfx_water.load_sections()
    only = {s for s in args.only.split(",") if s}
    if args.list:
        for video, prefix, key, es, name, n in elements(only):
            print(f"{name}\t{video}\t{es}")
        return 0
    jobs = []
    for video, prefix, key, es, name, n in elements(only):
        if name in NOT_IN_STOCK:
            continue
        try:
            t = make_template(video, prefix, key, es, name, n)
        except Exception as e:      # one broken element must not stop the other 680
            print(f"FAILED {name}: {type(e).__name__}: {e}", flush=True)
            continue
        old_preview = args.out / t.id / "preview-wide.mp4"
        if args.best_thumb and old_preview.exists():
            moment = best_moment(old_preview, t.duration)
            if moment is not None:
                t.thumb_at = moment
        render_path = build.build_package(t, args.out, args.work, build.DEFAULTS["samples"], build.DEFAULTS["music"])
        print(f"built {t.id}: {t.category}, {t.duration:.2f} s, {t.w}x{t.h}", flush=True)
        jobs.append((t, render_path, args.out / t.id))
    if not args.no_render and jobs:
        with renderlock.exclusive("rendering"):
            build.render_all(jobs, args.exe, args.work)
        bad = black_previews(jobs)
        if bad:
            print(f"BLACK PREVIEW ({len(bad)}), render again with a 0.32 --exe: {','.join(bad)}", flush=True)
    print(f"{len(jobs)} packages")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
