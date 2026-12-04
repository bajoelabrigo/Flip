"""Stock cards (thumbnail + preview) in a second language, 0.32.3 (Jorge: Spanish cards for Spanish users, English for
everyone else).

  kits (ytkit / instagram / tiktok): the cards are English; this renders the Spanish ones as *-es files
      (thumbnail-es.png, thumbnail-wide-es.png, preview-es.mp4, preview-wide-es.mp4, ...).
  Videos de base (fx-*): the cards are Spanish; they become the *-es files and the English render takes the plain names.

Two ways, one headless app session for the run (the registry is backed up and put back, the Google session kept):
  render  -- the template's render copy (trabajo*/<id>/render.json, with its sample photos and backdrops) with the
             sample texts swapped in Python (shrink to fit on, a box far wider than its text narrowed), loaded as is;
  insert  -- no render copy needed (no photos: the VFX, the letter-by-letter titles): the template goes in with the
             app in that language, which swaps the texts itself (letter titles laid out again).
The thumbnail frame is the one of the existing preview that matches the existing thumbnail best.

usage: py render_lang.py --exe <portable flipstudio.exe> [--only id,id] [--limit N]
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import build  # noqa: E402
from build import Bridge, payload, wide_card, square_card, wide_preview, square_preview  # noqa: E402
from PIL import Image, ImageChops, ImageStat  # noqa: E402
from fit_boxes import fit as fit_doc  # noqa: E402
from one_line import unwrap  # noqa: E402

ROOT = build.ROOT
PKGS = ROOT / "tienda" / "plantillas" / "paquetes"
PLANT = ROOT / "tienda" / "plantillas"
REG_KEY = build.REG_KEY
APPDATA = build.APPDATA
FRAGMENTS = set(json.load(open(HERE / "fragments.json", encoding="utf-8")))
CARD_FILES = ("thumbnail.png", "thumbnail-wide.png", "thumbnail-square.png", "preview.mp4", "preview-wide.mp4",
              "preview-square.mp4")


def es_name(name: str) -> str:
    stem, ext = name.rsplit(".", 1)
    return f"{stem}-es.{ext}"


def thumb_time(pkg: Path, duration: float, wide: bool, square: bool) -> float:
    """The moment of the existing preview that looks most like the existing thumbnail."""
    ref_name = "thumbnail-wide.png" if wide else "thumbnail-square.png" if square else "thumbnail.png"
    prev_name = "preview-wide.mp4" if wide else "preview-square.mp4" if square else "preview.mp4"
    ref, prev = pkg / ref_name, pkg / prev_name
    if not ref.exists() or not prev.exists():
        return duration * 0.5
    tmp = Path(tempfile.mkdtemp(prefix="thumbat-"))
    try:
        subprocess.run(["ffmpeg", "-loglevel", "error", "-i", str(prev), "-vf", "fps=10,scale=96:-2",
                        str(tmp / "f%04d.png")], check=True)
        frames = sorted(tmp.glob("f*.png"))
        if not frames:
            return duration * 0.5
        with Image.open(frames[0]) as f0:
            size = f0.size
        target = Image.open(ref).convert("RGB").resize(size)
        best, best_t = 1e9, duration * 0.5
        for i, f in enumerate(frames):
            with Image.open(f) as im:
                d = sum(ImageStat.Stat(ImageChops.difference(im.convert("RGB"), target)).mean)
            if d < best:
                best, best_t = d, i / 10.0
        return min(best_t, max(0.0, duration - 0.05))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def keep_masks(doc: dict, clip_id, old_x: float, old_w: float, new_x: float, new_w: float) -> int:
    """Masks linked to a text whose box moved/narrowed: same place on the design, measured on the new box."""
    if not clip_id or new_w <= 0 or old_w <= 0:
        return 0
    scale, offset = old_w / new_w, (old_x - new_x) / new_w
    n = 0
    for tr in doc.get("tracks", []):
        for m in tr.get("clips", []):
            if m.get("type") != "adjustment" or m.get("adjustmentKind") != "mask" or m.get("linkedClipId") != clip_id:
                continue
            mask = m.get("mask") or {}
            if "x" in mask:
                mask["x"] = mask["x"] * scale + offset
            if "w" in mask:
                mask["w"] = mask["w"] * scale
            for key, add in (("x", offset), ("w", 0.0)):
                for k in ((mask.get("keyframes") or {}).get(key) or {}).get("keyframes", []):
                    k["value"] = k["value"] * scale + add
                    for dy in ("inDy", "outDy"):
                        if dy in k:
                            k[dy] *= scale
            n += 1
    return n


def localized_render(render_json: Path, sample: dict, lang: str, out: Path) -> bool:
    """The render copy with its sample texts in `lang`; False when nothing changes."""
    doc = json.loads(render_json.read_text(encoding="utf-8"))
    # As the package has them now: a typo fixed, a copy of the title made editable after the render copy was made.
    package = PKGS / render_json.parent.name / "project.json"
    now = {c["id"]: c for t in json.loads(package.read_text(encoding="utf-8"))["tracks"] for c in t["clips"]
           if c.get("type") == "text"}
    for c in (c for tr in doc.get("tracks", []) for c in tr.get("clips", []) if c.get("type") == "text"):
        if c["id"] in now:
            c["textContent"] = now[c["id"]].get("textContent", "")
            c["placeholderId"] = now[c["id"]].get("placeholderId", "")
        c["textContent"] = (c.get("textContent") or "").replace("Youtube", "YouTube")
    texts = [c for tr in doc.get("tracks", []) for c in tr.get("clips", [])
             if c.get("type") in ("text", "subtitle") and c.get("placeholderId")]
    split = sum(1 for c in texts if (c.get("textContent") or "") in FRAGMENTS) >= 2
    unwrap(doc)  # as the package has it: a longer word shrinks on a one-line box instead of being cut
    fit_doc(doc)  # and the box as wide as its bar, as in the package
    changed = False
    for c in texts:
        src = c.get("textContent") or ""
        if len(src.strip()) < 2 or (split and src in FRAGMENTS and lang not in (sample.get(src) or {})):
            continue
        to = (sample.get(src) or sample.get(src.strip()) or {}).get(lang)
        if not to or to == src:
            continue
        c["textContent"] = to
        st = c.setdefault("textStyle", {})
        st["shrinkToFit"] = True
        c["textAutoFit"] = False
        # A box far wider than its words (as the app narrows it, fitEditedTemplateText): about the words' width.
        px = float(st.get("pixelSize", 64))
        w = c.get("width", {}).get("keyframes", [])
        x = c.get("x", {}).get("keyframes", [])
        est = max(len(line) for line in src.split("\n")) * px * 0.62
        if len(w) == 1 and len(x) <= 1 and est > 0 and w[0]["value"] > 2.0 * est:
            fit = est * 1.3 + px * 0.5
            align = st.get("align", "center")
            old_x = x[0]["value"] if x else 0.0
            old_w = w[0]["value"]
            if x:
                if align in ("left", "justify"):
                    pass
                elif align == "right":
                    x[0]["value"] += w[0]["value"] - fit
                else:
                    x[0]["value"] += (w[0]["value"] - fit) / 2.0
            w[0]["value"] = fit
            # The reveal masks linked to the text keep their place, as the app does from 0.32.4 (keepLinkedMasks):
            # in the box's own 0..1 space they shrank with it and cut a longer translation («new» -> «nuev»).
            keep_masks(doc, c.get("id"), old_x, old_w, x[0]["value"] if x else old_x, fit)
        changed = True
    if changed:
        out.write_text(json.dumps(doc, ensure_ascii=False, indent=1), encoding="utf-8")
    return changed


def design_render(render_json: Path, pkg: Path, out: Path) -> bool:
    """The render copy with the texts and drawings its package has now (a typo or a shape fixed in the package)."""
    doc = json.loads(render_json.read_text(encoding="utf-8"))
    now = {c["id"]: c for t in json.loads((pkg / "project.json").read_text(encoding="utf-8"))["tracks"]
           for c in t["clips"]}
    for c in (c for t in doc.get("tracks", []) for c in t.get("clips", [])):
        for key in ("textContent", "shapeStyle"):
            if key in c and c["id"] in now and key in now[c["id"]]:
                c[key] = now[c["id"]][key]
    out.write_text(json.dumps(doc, ensure_ascii=False, indent=1), encoding="utf-8")
    return True


def save_cards(shot_path: str, pkg: Path, wide: bool, square: bool, names) -> None:
    with Image.open(shot_path) as im:
        if square:
            sq = im.convert("RGB")
            sq.resize((768, 768), Image.LANCZOS).save(pkg / names("thumbnail-square.png"), optimize=True)
            square_card(sq).save(pkg / names("thumbnail.png"), optimize=True)
        elif wide:
            hero = im.convert("RGB")
            hero.resize((768, 432), Image.LANCZOS).save(pkg / names("thumbnail-wide.png"), optimize=True)
            wide_card([hero]).save(pkg / names("thumbnail.png"), optimize=True)
        else:
            im.convert("RGB").resize((432, 768), Image.LANCZOS).save(pkg / names("thumbnail.png"), optimize=True)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--only", default="")
    ap.add_argument("--only-file", default="", help="a file with the ids, comma separated")
    ap.add_argument("--design", action="store_true", help="the original cards of --only again, as the packages are now")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--work", default=str(PLANT / "trabajo-idiomas"))
    args = ap.parse_args()
    work = Path(args.work)
    work.mkdir(parents=True, exist_ok=True)
    renders = {}
    for p in glob.glob(str(PLANT / "trabajo*" / "*" / "render.json")) + glob.glob(str(PLANT / "ytkit-render" / "*" / "render.json")) \
            + glob.glob(str(PLANT / "render-*" / "*" / "render.json")):
        if "trabajo-idiomas" in p:
            continue
        tid = Path(p).parent.name
        if tid not in renders or os.path.getmtime(p) > os.path.getmtime(renders[tid]):
            renders[tid] = p
    only = set(filter(None, (args.only or (Path(args.only_file).read_text() if args.only_file else "")).strip().split(",")))
    jobs = []
    for f in sorted(PKGS.glob("*/template.json")):
        m = json.loads(f.read_text(encoding="utf-8"))
        tid = m["id"]
        if only and tid not in only:
            continue
        sample = m.get("sampleTexts") or {}
        lang = "en" if tid.startswith("fx-") else "es"
        if args.design:
            lang = "en"
        elif not any(v.get(lang) and v[lang] != k for k, v in sample.items()):
            continue
        pkg = f.parent
        done = work / f"{tid}.{lang}.done"
        if done.exists() and not only:
            continue
        mode = "insert" if tid not in renders else "render" if args.design else "insert" if (tid.startswith("fx-") or tid not in renders or tid == "ig6-swipe-letras") else "render"
        jobs.append((tid, m, pkg, lang, mode))
    if args.limit:
        jobs = jobs[:args.limit]
    print(f"{len(jobs)} templates", flush=True)
    if not jobs:
        return 0
    # One session per language (insert takes the UI language from the registry at start).
    backup = Path(tempfile.gettempdir()) / f"flip-reg-lang-{os.getpid()}.reg"
    subprocess.run(["reg", "export", REG_KEY, str(backup), "/y"], check=True, capture_output=True)
    os.environ["DRIFT_SCENE_TEMPLATES_DIR"] = str(PKGS)
    try:
        for lang in ("es", "en"):
            # The templates put in go first, on the empty timeline the session starts with (each is undone).
            todo = sorted((j for j in jobs if j[3] == lang), key=lambda j: j[4] != "insert")
            if not todo:
                continue
            subprocess.run(["reg", "add", REG_KEY + r"\Flip Studio\ui", "/v", "language", "/t", "REG_SZ", "/d",
                            "es_CO" if lang == "es" else "en", "/f"], check=True, capture_output=True)
            bridge = Bridge(args.exe, "", str(work / "_mcp"), str(ROOT / "codigo" / "flip-addons" / "build" / "stage"))
            try:
                time.sleep(3)
                for tid, m, pkg, lang_, mode in todo:
                    w, h, dur = int(m.get("width", 1080)), int(m.get("height", 1920)), float(m.get("durationSec", 3))
                    wide, square = w > h, w == h
                    at = thumb_time(pkg, dur, wide, square)
                    print(f"{tid} [{mode}] at {at:.2f}s", flush=True)
                    if mode == "render":
                        loc = work / f"{tid}-{lang}.json"
                        if args.design:
                            design_render(Path(renders[tid]), pkg, loc)
                        elif not localized_render(Path(renders[tid]), m.get("sampleTexts") or {}, lang, loc):
                            print("  nothing to swap", flush=True)
                            continue
                        r = payload(bridge.call("load_project", {"path": str(loc)}, wait=120))
                        if r.get("error") or r.get("ok") is False:
                            print(f"  load failed: {r}", flush=True)
                            continue
                    else:
                        payload(bridge.call("seek", {"at": 0}, wait=30))
                        r = payload(bridge.call("insert_template", {"id": tid}, wait=120))
                        if r.get("error") or r.get("ok") is False:
                            print(f"  insert failed: {r}", flush=True)
                            continue
                    # The Spanish cards of a Videos de base element keep their place as *-es first.
                    if lang == "en" and not args.design:
                        for name in CARD_FILES:
                            if (pkg / name).exists() and not (pkg / es_name(name)).exists():
                                shutil.copy2(pkg / name, pkg / es_name(name))
                    names = (lambda n: es_name(n)) if lang == "es" else (lambda n: n)
                    shot = payload(bridge.call("capture", {"at": at, "full": True}, wait=120))
                    if not shot.get("path") or not Path(shot["path"]).exists():
                        print(f"  capture failed: {shot}", flush=True)
                        continue
                    save_cards(shot["path"], pkg, wide, square, names)
                    os.remove(shot["path"])
                    preview = pkg / names("preview-wide.mp4" if wide else "preview-square.mp4" if square else "preview.mp4")
                    exported = payload(bridge.call("export_video", {
                        "path": str(preview), "in": 0, "out": dur, "video": "h264", "audio": "aac", "rate": "crf",
                        "crf": 30, "fps": 30, "height": 360 if wide else 640}, wait=900))
                    deadline = time.time() + 900
                    while time.time() < deadline:
                        st = payload(bridge.call("export_status", {}, wait=30))
                        if not st.get("active") and not st.get("busy"):
                            break
                        time.sleep(1.0)
                    if not preview.exists() or preview.stat().st_size < 1000:
                        print(f"  export failed: {exported}", flush=True)
                        continue
                    if wide:
                        wide_preview(preview, pkg / names("preview.mp4"), dur)
                    elif square:
                        square_preview(preview, pkg / names("preview.mp4"))
                    (work / f"{tid}.{lang}.done").write_text("ok", encoding="utf-8")
                    if mode == "insert":
                        payload(bridge.call("undo", {}, wait=30))
            finally:
                bridge.close()
    finally:
        account = backup.with_name(backup.stem + "-account.reg")
        kept = subprocess.run(["reg", "export", REG_KEY + r"\Flip Studio\account", str(account), "/y"],
                              capture_output=True).returncode == 0
        subprocess.run(["reg", "delete", REG_KEY, "/f"], capture_output=True)
        subprocess.run(["reg", "import", str(backup)], check=True, capture_output=True)
        if kept:
            subprocess.run(["reg", "import", str(account)], capture_output=True)
        account.unlink(missing_ok=True)
        backup.unlink(missing_ok=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
