"""A one-line text that sits in a bar, a plate or a reveal window gets a box as wide as that room (0.32.4 window QA).

The kits' text boxes were 1200-1600 px whatever the bar: a longer job title (translated, or typed by the user) always
"fitted" its box, so shrink to fit never acted and the bar or the window cut it («ESPECIALISTA EN RELACIONES PÚBLIC»).
The sample text looks the same: the box keeps its anchored side, and the masks linked to it keep their place.

usage: py fit_boxes.py [--write] [--only id,id]      (project.json files changed are copied to --backup first)
"""
from __future__ import annotations

import argparse
import json
import math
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


# The text is painted inside its box: letters that spread, grow or fly sideways while they animate need their room.
INSIDE = {"fade", "typewriter", "wipe", "rise", "slide-up", "slide-down", "fade-up-char", "drop", "rise-by-word", "pulse"}


def needed(text: str, st: dict, w: float) -> float:
    """The width the animated text really takes."""
    kf = st.get("keyframes") or {}
    px = float(st.get("pixelSize", 64) or 64)
    sizes = [k["value"] for k in (kf.get("pixelSize") or {}).get("keyframes", [])]
    spaces = [k["value"] for k in (kf.get("letterSpacing") or {}).get("keyframes", [])]
    grown = {**st, "pixelSize": max(sizes + [px]), "letterSpacing": max(spaces + [float(st.get("letterSpacing", 0) or 0)])}
    need = (width(text, grown) or w) * 1.05 + 4  # the app keeps 3 % air inside the box
    an = st.get("animation") or {}
    if any((an.get(k) or {}) and (an[k].get("preset") or "custom") not in INSIDE for k in ("in", "out", "loop")):
        need += px * 1.2
    return need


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


def scaled(c: dict) -> bool:
    """Width and height move together (a zoom of the whole title): the kits' boxes are 1.6 sizes tall at scale 1."""
    w, h = (c.get("width") or {}).get("keyframes") or [], (c.get("height") or {}).get("keyframes") or []
    if len(w) != len(h) or not w:
        return False
    r = [a["value"] / b["value"] for a, b in zip(w, h) if b["value"] > 1]
    return bool(r) and max(r) - min(r) <= 0.03 * max(r)


def fit(doc: dict) -> list[tuple]:
    clips = [c for t in doc.get("tracks", []) for c in t.get("clips", [])]
    shapes = [c for c in clips if c.get("type") == "shape"]
    W, H = float(doc.get("width", 1920)), float(doc.get("height", 1080))
    masks: dict = {}
    for c in clips:
        if c.get("type") == "adjustment" and c.get("adjustmentKind") == "mask" and c.get("linkedClipId"):
            masks.setdefault(c["linkedClipId"], []).append(c)
    done = []
    plan: dict = {}  # clip id -> new width / old width
    for c in clips:
        text, st = c.get("textContent") or "", c.get("textStyle") or {}
        if c.get("type") != "text" or not c.get("placeholderId") or "\n" in text or len(text.strip()) < 2:
            continue
        px, align = float(st.get("pixelSize", 64)), st.get("align", "center")
        if st.get("pathSvg") or st.get("boxEnabled") or not (c.get("width") or {}).get("keyframes") \
                or not (still(c, "width") or scaled(c)):
            continue
        turned = not still(c, "rotation") or abs(at(c, "rotation", 0)) > 0.5
        if turned and align != "center":
            continue  # a narrower box would turn about another point
        zoom = not still(c, "width")
        old = c["width"]["keyframes"][0]["value"]
        if zoom:
            old *= px * 1.6 / max(1.0, c["height"]["keyframes"][0]["value"])
        w = width(text, st)
        if not w or w > old * (0.97 if st.get("wordWrap") else 1.0):
            continue  # it wraps
        dur = c.get("timelineDurationUs", 0)
        lo = 0.0 if align in ("left", "justify") else old - w if align == "right" else (old - w) / 2
        hi = lo + w
        best = None  # the room [left, right] measured from the box's left edge, at scale 1
        for f in (0.3, 0.4, 0.5, 0.6, 0.7):
            t = int(dur * f)
            x, y, h, bw, rot = (at(c, k, t) for k in ("x", "y", "height", "width", "rotation"))
            S = bw / old
            if S <= 0.05:
                continue
            rooms = []
            for m in masks.get(c["id"], []):
                k = m.get("mask") or {}
                if k.get("shape") != "rectangle" or k.get("invert") or not k.get("enabled", True):
                    continue
                kf = k.get("keyframes") or {}
                mx = at(kf, "x", t, k.get("x", 0.5)); mw = at(kf, "w", t, k.get("w", 1.0))
                rooms.append(((mx - mw / 2) * old, (mx + mw / 2) * old))
            cx, cy, now = x + bw / 2, y + h / 2, c.get("timelineStartUs", 0) + t
            if abs(rot) <= 0.5:
                for s in shapes:
                    t2 = now - s.get("timelineStartUs", 0)
                    if t2 < 0 or t2 > s.get("timelineDurationUs", 0) or abs(at(s, "rotation", t2)) > 0.5 \
                            or at(s, "opacity", t2, 1.0) < 0.3:
                        continue
                    sx, sy, sw, sh = at(s, "x", t2), at(s, "y", t2), at(s, "width", t2), at(s, "height", t2)
                    if sh < px * S * 0.8 or sh > px * S * 30 or sw > w * S * 3.5 or not (sy <= cy <= sy + sh):
                        continue
                    rooms.append(((sx - x) / S, (sx + sw - x) / S))
                rooms.append(((W * 0.015 - x) / S, (W * 0.985 - x) / S))  # the screen
            else:
                a = math.radians(rot)
                half = min([min(p, q - p) / abs(d) for p, q, d in ((cx, W, math.cos(a)), (cy, H, math.sin(a)))
                            if abs(d) > 0.02]) * 0.97 / S
                rooms.append((old / 2 - half, old / 2 + half))
            # Only rooms the sample text is really in (the rest hide it at this moment, or are somebody else's).
            rooms = [r for r in rooms if r[0] <= lo + w * 0.04 and r[1] >= hi - w * 0.04]
            if rooms:
                left, right = max(r[0] for r in rooms), min(r[1] for r in rooms)
                if best is None or right - left > best[1] - best[0]:
                    best = (left, right, lo, hi)
        if best is None:
            continue
        left, right, lo, hi = best
        pad = min(max(0.0, min(lo - left, right - hi)), px * 0.6)
        left, right = left + pad, right - pad
        need = needed(text, st, w)  # the sample text itself is not shrunk: only a longer one is
        if align in ("left", "justify"):
            new = max(need, right)
        elif align == "right":
            new = max(need, old - left)
        else:
            new = max(need, 2 * min(old / 2 - left, right - old / 2))
        plan[c["id"]] = min(new, old) / old
    # The layers of one title (outline, fill, shadow; a copy without its mask) shrink together or they come apart.
    group: dict = {}
    for c in clips:
        if c.get("type") == "text" and (c.get("width") or {}).get("keyframes"):
            st = c.get("textStyle") or {}
            group.setdefault((c.get("textContent"), round(float(st.get("pixelSize", 0))), st.get("align", "center"),
                              round(c["width"]["keyframes"][0]["value"])), []).append(c)
    for members in group.values():
        got = [plan[c["id"]] for c in members if c["id"] in plan]
        if not got or min(got) >= 0.985:
            continue
        if any(not (still(c, "width") or scaled(c)) or ((c.get("textStyle") or {}).get("align", "center") != "center"
               and (not still(c, "rotation") or abs(at(c, "rotation", 0)) > 0.5)) for c in members):
            continue  # a layer that cannot take the same box: all stay
        r = min(got)
        for c in members:
            st = c["textStyle"]; align = st.get("align", "center"); old = c["width"]["keyframes"][0]["value"]
            part = 0.0 if align in ("left", "justify") else 1 - r if align == "right" else (1 - r) / 2
            if part:
                for k in (c.get("x") or {}).get("keyframes") or []:
                    k["value"] += part * (old if still(c, "width") else between(c, "width", k["timeUs"]))
            for k in c["width"]["keyframes"]:
                k["value"] *= r
            st["wordWrap"] = False
            for m in masks.get(c["id"], []):
                k = m["mask"]; scale, off = 1 / r, -part / r
                k["x"] = k.get("x", 0.5) * scale + off
                k["w"] = k.get("w", 1.0) * scale
                for key, add in (("x", off), ("w", 0.0)):
                    for q in ((k.get("keyframes") or {}).get(key) or {}).get("keyframes", []):
                        q["value"] = q["value"] * scale + add
                        for dy in ("inDy", "outDy"):
                            if dy in q:
                                q[dy] *= scale
            done.append((c["id"], c.get("textContent"), round(old), round(old * r)))
    for c in clips:  # one line in a box one line tall: without word wrap a longer text shrinks instead of being cut
        st, text = c.get("textStyle") or {}, c.get("textContent") or ""
        if c.get("type") != "text" or not c.get("placeholderId") or not st.get("wordWrap", True) or st.get("pathSvg") \
                or "\n" in text or len(text.strip()) < 2 or not (c.get("width") or {}).get("keyframes"):
            continue
        w, box, h = width(text, st), c["width"]["keyframes"][0]["value"], c["height"]["keyframes"][0]["value"]
        if w and w <= box * 0.99 and h < 1.9 * float(st.get("pixelSize", 64)) * float(st.get("lineHeight", 1) or 1):
            st["wordWrap"] = False
            done.append((c["id"], text, "one line", round(box)))
    done += open_windows(clips, masks)
    return done


def open_windows(clips: list, masks: dict) -> list[tuple]:
    """A reveal window a little narrower than its tight text box cut the last letter of a longer text: it opens as
    wide as the box (a few per cent, from the side the text starts)."""
    done = []
    for c in clips:
        st = c.get("textStyle") or {}
        if c.get("type") != "text" or not c.get("placeholderId") or st.get("wordWrap", True) or not still(c, "width"):
            continue
        for m in masks.get(c["id"], []):
            k = m.get("mask") or {}
            if k.get("shape") != "rectangle" or k.get("invert"):
                continue
            kf = k.get("keyframes") or {}
            best = None
            for f in (0.3, 0.4, 0.5, 0.6, 0.7):
                t = int(c.get("timelineDurationUs", 0) * f)
                x, w = at(kf, "x", t, k.get("x", 0.5)), at(kf, "w", t, k.get("w", 1.0))
                if best is None or w > best[1]:
                    best = (x, w)
            left, right = best[0] - best[1] / 2, best[0] + best[1] / 2
            align = st.get("align", "center")
            pivot = 0.0 if align in ("left", "justify") else 1.0 if align == "right" else 0.5
            reach = right if pivot == 0.0 else 1 - left if pivot == 1.0 else 2 * min(0.5 - left, right - 0.5)
            if not 0.85 <= reach < 0.995:
                continue
            f = 1.0 / reach
            k["x"] = pivot + (k.get("x", 0.5) - pivot) * f
            k["w"] = k.get("w", 1.0) * f
            for key, about in (("x", pivot), ("w", 0.0)):
                for q in (kf.get(key) or {}).get("keyframes", []):
                    q["value"] = about + (q["value"] - about) * f
                    for dy in ("inDy", "outDy"):
                        if dy in q:
                            q[dy] *= f
            done.append((c["id"], c.get("textContent"), "window", round(reach, 3)))
    return done


def between(c: dict, key: str, t: int) -> float:
    kf = c[key]["keyframes"]
    for a, b in zip(kf, kf[1:]):
        if a["timeUs"] <= t <= b["timeUs"] and b["timeUs"] > a["timeUs"]:
            return a["value"] + (b["value"] - a["value"]) * (t - a["timeUs"]) / (b["timeUs"] - a["timeUs"])
    return kf[0]["value"] if t < kf[0]["timeUs"] else kf[-1]["value"]


def save(pj: Path, raw: str, doc: dict) -> None:
    nl = "\r\n" if "\r\n" in raw else "\n"
    second = raw.split("\n", 2)[1] if "\n" in raw else ""
    indent = len(second) - len(second.lstrip(" ")) or None
    pj.write_bytes(json.dumps(doc, ensure_ascii=False, indent=indent).replace("\n", nl).encode("utf-8"))


def restore(backup: str) -> int:
    """The boxes (and linked masks) of before the first fit, to fit again with another rule."""
    n = 0
    for old in Path(backup).glob("*/project.json"):
        pj = PKG / old.parent.name / "project.json"
        was = {c["id"]: c for t in json.loads(old.read_text(encoding="utf-8"))["tracks"] for c in t["clips"]}
        raw = pj.read_bytes().decode("utf-8")
        doc = json.loads(raw)
        changed = False
        for c in (c for t in doc["tracks"] for c in t["clips"] if c["id"] in was):
            keys = ("x", "width") if c.get("type") == "text" else \
                ("mask",) if c.get("adjustmentKind") == "mask" and c.get("linkedClipId") else ()
            for k in keys:
                if k in was[c["id"]] and c.get(k) != was[c["id"]][k]:
                    c[k] = was[c["id"]][k]
                    changed = True
        if changed:
            save(pj, raw, doc)
            n += 1
    return n


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--only", default="")
    ap.add_argument("--backup", default="E:/FlipStudio/pruebas/paquetes-antes-fit-boxes")
    ap.add_argument("--restore", action="store_true", help="put the boxes of the backup back first")
    a = ap.parse_args()
    if a.restore:
        print("restored", restore(a.backup))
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
            save(pj, raw, doc)
    print(k, "text boxes in", n, "templates", "written" if a.write else "(dry run)")


if __name__ == "__main__":
    main()
