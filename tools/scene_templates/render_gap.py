"""Find hand-drawn elements whose package render shows much less than their drawings.

For every element registered through ref_pack.register_pack (module ref_<video>_<key>.py), the drawings of all its
non-IGNORE lists are rendered (ref_draw, sim px 640x360) at the template's frames, exactly as ref_4498638._drawn
picks them from TIMES, and compared with the package's preview-wide.mp4 (640x360, on black) frame by frame:

  present  = share of the drawn pixels that the render paints at all (not black)
  coloured = share of the drawn pixels that the render paints in one of the module's colours (COLOURS, GRADIENT
             stops; and the cel shade and white shine unless STYLE is flat): low while `present` is high means something else (a title, a logo)
             is painted over the drawing

Lists inked darker than #3c3c3c are left out (on the black preview they look missing). An element is listed when, for at least --span seconds in a row while the drawings cover more than --min-cover of the
frame, `present` (kind «missing») or `coloured` (kind «covered») stays under --ratio.

    py tools/scene_templates/render_gap.py [--only l50,t23_e13] [--packages <paquetes>] [--csv out.csv]
"""

from __future__ import annotations

import argparse
import importlib
import json
import subprocess
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import build_vfx  # noqa: E402  (records every register_pack section while the sections load)
import build  # noqa: E402

W, H = 640, 360


def _hex(c):
    c = c.lstrip("#")
    if len(c) == 8:
        c = c[2:]
    return tuple(int(c[i:i + 2], 16) for i in (0, 2, 4))


def _colours(mod):
    cols = set()
    for v in getattr(mod, "COLOURS", {"DRAWINGS": "#ffffff"}).values():
        rgb = _hex(v)
        cols.add(rgb)
        if getattr(mod, "STYLE", "flat") != "flat":                 # cel shade and white shine
            cols.add(tuple(int(x * 0.72) for x in rgb))
            cols.add((255, 255, 255))
    for n in dir(mod):
        if n == "GRADIENT" or n.startswith("GRADIENT_") or n == "PALETTE":
            v = getattr(mod, n)
            stops = v if n == "PALETTE" else (v[0] if v else [])
            for s in stops:
                c = s if isinstance(s, str) else (s[1] if len(s) > 1 and isinstance(s[1], str) else None)
                if c and c.startswith("#"):
                    cols.add(_hex(c))
    return np.array(sorted(cols), np.float32)


def _frames(video: Path):
    out = subprocess.run(["ffmpeg", "-loglevel", "error", "-i", str(video), "-vf", f"scale={W}:{H}",
                          "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], capture_output=True, check=True).stdout
    return np.frombuffer(out, np.uint8).reshape(-1, H, W, 3)


def _shape_start(pkg: Path) -> float:
    try:
        doc = json.loads((pkg / "project.json").read_text(encoding="utf-8"))
        for tr in doc["tracks"]:
            for c in tr["clips"]:
                if c.get("type") == "shape" and c.get("shapeStyle", {}).get("parts"):
                    return c.get("timelineStartUs", 0) / 1e6
    except (OSError, ValueError, KeyError):
        pass
    return 0.0


def check(video, key, name, pkg: Path, args):
    import cv2
    import ref_draw
    mod = importlib.import_module(f"ref_{video}_{key}")
    import ref_reveal
    ref_reveal.prepare(mod, name)
    skip = set(getattr(mod, "IGNORE", ()))
    lists = [n for n in dir(mod) if (n == "DRAWINGS" or n.startswith("DRAWINGS_")) and n not in skip]
    # a near-black ink cannot be told from the preview's black background: such lists are left out
    cmap = getattr(mod, "COLOURS", {"DRAWINGS": "#ffffff"})
    lists = [n for n in lists if max(_hex(cmap.get(n, "#ffffff"))) >= 60]
    if not lists:
        return None, "only dark inks"
    T = list(mod.TIMES)
    t0 = T[0]
    n = int(round((T[-1] - t0) * 30)) + 2
    prev = pkg / "preview-wide.mp4"
    if not prev.exists():
        return None, "no preview-wide.mp4"
    R = _frames(prev)
    off = int(round(_shape_start(pkg) * 30))
    cols = _colours(mod)
    cache = {}
    el = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (5, 5))

    def drawn(i):
        if i not in cache:
            m = np.zeros((H, W), bool)
            for ln in lists:
                L = getattr(mod, ln)
                if i < len(L) and L[i]:
                    m |= ref_draw.render(L[i])
            cache[i] = m
        return cache[i]

    rows = []
    for f in range(n - 1):
        t = t0 + f / 30.0 + 1e-3
        i = max(0, min(len(T) - 1, sum(1 for tt in T if tt <= t) - 1))
        D = drawn(i)
        cover = float(D.mean())
        k = f + off
        if k >= len(R) or cover <= 0:
            rows.append((f, cover, 1.0, 1.0))
            continue
        core = cv2.erode(D.astype(np.uint8), el).astype(bool)     # away from the antialiased edge
        if core.sum() < 20:
            core = D
        px = R[k][core].astype(np.float32)
        present = float((px.max(1) > 30).mean())
        dist = np.sqrt(((px[:, None, :] - cols[None, :, :]) ** 2).sum(2)).min(1)
        coloured = float(((dist < 70) & (px.max(1) > 30)).mean())
        rows.append((f, cover, present, coloured))

    def worst(col):
        best, run, start, best_at = 0, 0, 0, None
        for f, cover, *vals in rows:
            bad = cover > args.min_cover and vals[col] < args.ratio
            run = run + 1 if bad else 0
            if run == 1:
                start = f
            if run > best:
                best, best_at = run, start
        return best / 30.0, best_at
    miss, miss_at = worst(0)
    cov, cov_at = worst(1)
    return {"name": name, "frames": len(rows), "render_frames": len(R),
            "missing_s": round(miss, 2), "missing_from": None if miss_at is None else round(miss_at / 30, 2),
            "covered_s": round(cov, 2), "covered_from": None if cov_at is None else round(cov_at / 30, 2),
            "rows": rows}, None


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--packages", type=Path, default=build.DEFAULTS["out"])
    ap.add_argument("--only", default="")
    ap.add_argument("--ratio", type=float, default=0.3)
    ap.add_argument("--span", type=float, default=0.3)
    ap.add_argument("--min-cover", type=float, default=0.005)
    ap.add_argument("--csv", type=Path)
    args = ap.parse_args()
    only = {s for s in args.only.split(",") if s}
    import vfx_water
    vfx_water.load_sections()
    found = []
    lines = []
    for video, prefix, elems in build_vfx.SECTIONS:
        for key, _es in elems:
            name = f"{prefix}_{key}"
            if only and prefix not in only and name not in only:
                continue
            if importlib.util.find_spec(f"ref_{video}_{key}") is None:
                continue
            pkg = args.packages / ("fx-" + name.replace("_", "-"))
            if not pkg.exists():
                continue
            try:
                r, why = check(video, key, name, pkg, args)
            except Exception as e:  # noqa: BLE001 - one broken module must not stop the sweep
                print(f"{name}: error {e}", flush=True)
                continue
            if r is None:
                print(f"{name}: {why}", flush=True)
                continue
            kinds = [k for k, s in (("missing", r["missing_s"]), ("covered", r["covered_s"])) if s >= args.span]
            lines.append(f"{name},{r['missing_s']},{r['missing_from']},{r['covered_s']},{r['covered_from']},"
                         f"{'+'.join(kinds)}")
            if kinds:
                found.append((name, kinds, r))
                print(f"{name}: {'+'.join(kinds)} missing {r['missing_s']}s@{r['missing_from']} "
                      f"covered {r['covered_s']}s@{r['covered_from']}", flush=True)
    if args.csv:
        args.csv.write_text("name,missing_s,missing_from,covered_s,covered_from,kinds\n" + "\n".join(lines) + "\n",
                            encoding="utf-8", newline="")
    print(f"{len(found)} elements: " + " ".join(n for n, _, _ in found))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
