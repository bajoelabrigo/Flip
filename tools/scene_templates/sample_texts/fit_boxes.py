"""A one-line text that sits in a bar, a plate or a reveal window gets a box as wide as that room (0.32.4 window QA).

The kits' text boxes were 1200-1600 px whatever the bar: a longer job title (translated, or typed by the user) always
"fitted" its box, so shrink to fit never acted and the bar or the window cut it («ESPECIALISTA EN RELACIONES PÚBLIC»).
The sample text looks the same: the box keeps its anchored side, and the masks linked to it keep their place.

usage: py fit_boxes.py [--write] [--only id,id]      (project.json files changed are copied to --backup first)
"""
from __future__ import annotations

import argparse
import json
import shutil
from functools import lru_cache
from pathlib import Path

from PIL import ImageFont

PKG = Path("C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes")
ROOT = Path("C:/Users/bajoe/Downloads/FlipStudio/codigo")
FONT_DIRS = [ROOT / "flip-addons/build/stage/fonts.basic/fonts", ROOT / "flip-addons/build/stage/fonts.extra/fonts",
             ROOT / "Flip-0322/resources/fonts"]
WEIGHTS = {"thin": 100, "extralight": 200, "light": 300, "regular": 400, "medium": 500, "semibold": 600, "bold": 700,
           "extrabold": 800, "black": 900}
KITS = {"ytkit", "instagram", "tiktok"}


@lru_cache(None)
def faces() -> dict:
    out: dict = {}
    for d in FONT_DIRS:
        for f in list(d.rglob("*.ttf")) + list(d.rglob("*.otf")):
            stem = f.stem.lower().replace("_", "-")
            style = stem.split("-", 1)[1] if "-" in stem else "regular"
            if "italic" in style:
                continue
            fam = ImageFont.truetype(str(f), 20).getname()[0]
            key = f.parent.name if f.parent.name != "fonts" else stem.split("-")[0]
            w = WEIGHTS.get(style.split("[")[0], 400)
            for k in {key.replace(" ", ""), fam.lower().replace(" ", "")}:
                out.setdefault(k, {})[w] = str(f)
    return out


@lru_cache(None)
def font(family: str, weight: int):
    fam = faces().get(family.lower().replace(" ", ""))
    if not fam:
        return None
    return ImageFont.truetype(fam[min(fam, key=lambda w: abs(w - weight))], 200)


def width(text: str, st: dict) -> float | None:
    f = font(st.get("fontFamily", "Inter"), int(st.get("fontWeight", 400) or 400))
    if f is None:
        return None
    if st.get("textCase") == "upper":
        text = text.upper()
    px = float(st.get("pixelSize", 64) or 64)
    return f.getlength(text) * px / 200.0 + len(text) * float(st.get("letterSpacing", 0) or 0)


def at(c: dict, key: str, t: int, default: float = 0.0) -> float:
    kf = (c.get(key) or {}).get("keyframes") or []
    if not kf:
        return default
    prev = kf[0]
    for k in kf:
        if k["timeUs"] > t:
            break
        prev = k
    return prev["value"]


def still(c: dict, key: str) -> bool:
    v = [k["value"] for k in (c.get(key) or {}).get("keyframes") or []]
    return not v or max(v) - min(v) <= max(1.0, abs(v[0]) * 0.004)


def fit(doc: dict) -> list[tuple]:
    clips = [c for t in doc.get("tracks", []) for c in t.get("clips", [])]
    shapes = [c for c in clips if c.get("type") == "shape"]
    masks: dict = {}
    for c in clips:
        if c.get("type") == "adjustment" and c.get("adjustmentKind") == "mask" and c.get("linkedClipId"):
            masks.setdefault(c["linkedClipId"], []).append(c)
    done = []
    plan: dict = {}
    for c in clips:
        text, st = c.get("textContent") or "", c.get("textStyle") or {}
        if c.get("type") != "text" or not c.get("placeholderId") or "\n" in text or len(text.strip()) < 2:
            continue
        if st.get("pathSvg") or st.get("boxEnabled") or not still(c, "width") or not still(c, "rotation") \
                or abs(at(c, "rotation", 0)) > 0.5 or not (c.get("width") or {}).get("keyframes"):
            continue
        old = c["width"]["keyframes"][0]["value"]
        w = width(text, st)
        if not w or w > old * 0.97:
            continue  # it wraps, or the box is already about the text
        align = st.get("align", "center")
        dur = c.get("timelineDurationUs", 0)
        best = None  # the room [left, right] measured from the box's left edge
        for f in (0.3, 0.4, 0.5, 0.6, 0.7):
            t = int(dur * f)
            x, y, h = at(c, "x", t), at(c, "y", t), at(c, "height", t)
            lo = 0.0 if align in ("left", "justify") else old - w if align == "right" else (old - w) / 2
            hi = lo + w
            rooms = []
            for m in masks.get(c["id"], []):
                k = m.get("mask") or {}
                if k.get("shape") != "rectangle" or k.get("invert") or not k.get("enabled", True):
                    continue
                kf = k.get("keyframes") or {}
                mx = at(kf, "x", t, k.get("x", 0.5)); mw = at(kf, "w", t, k.get("w", 1.0))
                rooms.append(((mx - mw / 2) * old, (mx + mw / 2) * old))
            px, cy, now = float(st.get("pixelSize", 64)), y + h / 2, c.get("timelineStartUs", 0) + t
            for s in shapes:
                t2 = now - s.get("timelineStartUs", 0)
                if t2 < 0 or t2 > s.get("timelineDurationUs", 0) or not still(s, "rotation") \
                        or abs(at(s, "rotation", 0)) > 0.5 or at(s, "opacity", t2, 1.0) < 0.3:
                    continue
                sx, sy, sw, sh = at(s, "x", t2), at(s, "y", t2), at(s, "width", t2), at(s, "height", t2)
                if sh < px * 0.8 or sh > px * 5 or sw > w * 3.5 or not (sy <= cy <= sy + sh):
                    continue
                rooms.append((sx - x, sx + sw - x))
            # Only rooms the sample text is really in (the rest hide it at this moment, or are somebody else's).
            rooms = [r for r in rooms if r[0] <= lo + w * 0.04 and r[1] >= hi - w * 0.04]
            if rooms:
                left, right = max(r[0] for r in rooms), min(r[1] for r in rooms)
                if best is None or right - left > best[1] - best[0]:
                    best = (left, right, lo, hi)
        if best is None:
            continue
        left, right, lo, hi = best
        pad = max(0.0, min(lo - left, right - hi))
        left, right = left + pad, right - pad
        need = w * 1.08  # room for the 3 % air shrink to fit keeps, and for the measure
        if align in ("left", "justify"):
            new = max(need, right)
        elif align == "right":
            new = max(need, old - left)
        else:
            new = max(need, 2 * min(old / 2 - left, right - old / 2))
        plan[c["id"]] = min(new, old)
    # The layers of one title (outline, fill, shadow; a copy without its mask) shrink together or they come apart.
    group: dict = {}
    for c in clips:
        if c.get("type") == "text" and (c.get("width") or {}).get("keyframes"):
            st = c.get("textStyle") or {}
            group.setdefault((c.get("textContent"), round(float(st.get("pixelSize", 0))), st.get("align", "center"),
                              round(c["width"]["keyframes"][0]["value"])), []).append(c)
    for members in group.values():
        got = [plan[c["id"]] for c in members if c["id"] in plan]
        if not got or min(got) >= members[0]["width"]["keyframes"][0]["value"] * 0.97:
            continue
        if any(not still(c, "width") or not still(c, "rotation") or abs(at(c, "rotation", 0)) > 0.5 for c in members):
            continue  # a layer that cannot take the same box: all stay
        new = min(got)
        for c in members:
            st = c["textStyle"]; align = st.get("align", "center"); old = c["width"]["keyframes"][0]["value"]
            shift = 0.0 if align in ("left", "justify") else old - new if align == "right" else (old - new) / 2
            for k in c["width"]["keyframes"]:
                k["value"] = new
            if shift:
                for k in (c.get("x") or {}).get("keyframes") or []:
                    k["value"] += shift
            st["wordWrap"] = False
            for m in masks.get(c["id"], []):
                k = m["mask"]; scale, off = old / new, -shift / new
                k["x"] = k.get("x", 0.5) * scale + off
                k["w"] = k.get("w", 1.0) * scale
                for key, add in (("x", off), ("w", 0.0)):
                    for q in ((k.get("keyframes") or {}).get(key) or {}).get("keyframes", []):
                        q["value"] = q["value"] * scale + add
                        for dy in ("inDy", "outDy"):
                            if dy in q:
                                q[dy] *= scale
            done.append((c["id"], c.get("textContent"), round(old), round(new)))
    return done


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--only", default="")
    ap.add_argument("--backup", default="E:/FlipStudio/pruebas/paquetes-antes-fit-boxes")
    a = ap.parse_args()
    only = set(filter(None, a.only.split(",")))
    n = k = 0
    for tj in sorted(PKG.glob("*/template.json")):
        tid = tj.parent.name
        if only and tid not in only or json.loads(tj.read_text(encoding="utf-8")).get("category") not in KITS:
            continue
        pj = tj.with_name("project.json")
        raw = pj.read_bytes().decode("utf-8")
        doc = json.loads(raw)
        done = fit(doc)
        if not done:
            continue
        n += 1; k += len(done)
        if only:
            for d in done:
                print(tid, d)
        if a.write:
            b = Path(a.backup) / tid
            b.mkdir(parents=True, exist_ok=True)
            if not (b / "project.json").exists():
                shutil.copy2(pj, b / "project.json")
            nl = "\r\n" if "\r\n" in raw else "\n"
            second = raw.split("\n", 2)[1] if "\n" in raw else ""
            indent = len(second) - len(second.lstrip(" ")) or None
            pj.write_bytes(json.dumps(doc, ensure_ascii=False, indent=indent).replace("\n", nl).encode("utf-8"))
    print(k, "text boxes in", n, "templates", "written" if a.write else "(dry run)")


if __name__ == "__main__":
    main()
