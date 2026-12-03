"""Turns the built packages into what api.getflipstudio.com serves for Stock › Templates.

    python tools/scene_templates/publish.py [--packages DIR] [--out DIR]

<out>/index.json            the catalog flipstudio-api reads (TEMPLATES_DIR)
<out>/<id>.zip              the package (the folder, at the zip root as <id>/...)
<out>/<id>/thumbnail.png    the card, and preview.mp4 for the hover/preview

Upload <out> as a whole to TEMPLATES_DIR on the server (swap the directory, as deploy.sh does for
the sites: replacing index.json alone has been seen to come back, see CLAUDE.md).
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import json
import re
import os
import shutil
import zipfile
from pathlib import Path

ROOT = Path(os.environ["USERPROFILE"]) / "Downloads" / "FlipStudio" / "tienda" / "plantillas"

CATEGORY_NAMES = {
    "reels": {"es": "Reels de fotos", "en": "Photo reels"},
    "intro": {"es": "Intros y títulos", "en": "Intros and titles"},
    "text": {"es": "Texto", "en": "Text"},
    "collage": {"es": "Collages", "en": "Collages"},
    "beforeafter": {"es": "Antes y después", "en": "Before and after"},
    "product": {"es": "Productos", "en": "Products"},
    "celebration": {"es": "Celebraciones", "en": "Celebrations"},
    "seasonal": {"es": "Fechas especiales", "en": "Special dates"},
    "business": {"es": "Negocios", "en": "Business"},
    "countdown": {"es": "Cuentas regresivas", "en": "Countdowns"},
    "outro": {"es": "Cierres", "en": "Endings"},
    "slideshow": {"es": "Presentaciones de fotos", "en": "Photo slideshows"},
    "lowerthird": {"es": "Tercios inferiores", "en": "Lower thirds"},
    "transition": {"es": "Transiciones y separadores", "en": "Transitions and separators"},
    "story15": {"es": "Historias de 15 s", "en": "15-second stories"},
    "ad6": {"es": "Anuncios de 6 s", "en": "6-second ads"},
    "thumbnail": {"es": "Miniaturas de YouTube", "en": "Video thumbnails"},
    "counter": {"es": "Contadores", "en": "Counters"},
    "youtuber": {"es": "Estilo youtuber", "en": "YouTuber style"},
    "ytkit": {"es": "Kit de YouTube", "en": "YouTube Kit"},
    "tiktok": {"es": "Kit de TikTok", "en": "TikTok Kit"},
    "instagram": {"es": "Kit de Instagram", "en": "Instagram Kit"},
    "vfx": {"es": "Efectos VFX", "en": "VFX"},
}


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--packages", type=Path, default=ROOT / "paquetes")
    parser.add_argument("--out", type=Path, default=ROOT / "publicar")
    args = parser.parse_args()
    # «Nuevo» and the news in Stock go by when an item first went out: keep each template's date.
    added_at: dict[str, str] = {}
    try:
        for old in json.loads((args.out / "index.json").read_text(encoding="utf-8")).get("templates", []):
            if old.get("addedAt"):
                added_at[old["id"]] = old["addedAt"]
    except (OSError, ValueError):
        pass
    today = datetime.date.today().isoformat()
    # Other Stock catalogs (animaciones, superposiciones...) share the folder: a subfolder with its own
    # index.json is one of them, keep it.
    if args.out.exists():
        for child in args.out.iterdir():
            if child.name in ("animaciones", "superposiciones", "sonidos", "fondos", "musica", "i18n", "colecciones.json") or (child.is_dir() and (child / "index.json").exists()):
                continue
            shutil.rmtree(child) if child.is_dir() else child.unlink()
    args.out.mkdir(parents=True, exist_ok=True)
    entries = []
    for pkg in sorted(p for p in args.packages.iterdir() if (p / "template.json").exists()):
        manifest = json.loads((pkg / "template.json").read_text(encoding="utf-8"))
        tid = manifest["id"]
        zip_path = args.out / f"{tid}.zip"
        with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for file in sorted(pkg.rglob("*")):
                # The Spanish Stock cards (*-es) are for the catalog only, not the package.
                if file.is_file() and not file.stem.endswith("-es"):
                    # Stored, not deflated: pictures, music and video are already compressed.
                    kind = zipfile.ZIP_STORED if file.suffix.lower() in {".png", ".mp4", ".m4a", ".jpg"} else zipfile.ZIP_DEFLATED
                    z.write(file, f"{tid}/{file.relative_to(pkg).as_posix()}", compress_type=kind)
        data = zip_path.read_bytes()
        (args.out / tid).mkdir()
        shutil.copy2(pkg / "thumbnail.png", args.out / tid / "thumbnail.png")
        # The *-es cards (0.32.3): the same cards with the sample texts in Spanish, for Spanish users.
        for extra in ("preview.mp4", "thumbnail-wide.png", "preview-wide.mp4", "thumbnail-square.png",
                      "preview-square.mp4", "thumbnail-es.png", "preview-es.mp4", "thumbnail-wide-es.png",
                      "preview-wide-es.mp4", "thumbnail-square-es.png", "preview-square-es.mp4"):
            if (pkg / extra).exists():
                shutil.copy2(pkg / extra, args.out / tid / extra)
        width, height = manifest.get("width", 1080), manifest.get("height", 1920)
        entries.append({
            "id": tid,
            "addedAt": added_at.get(tid, today),
            "names": manifest.get("names") or {"es": manifest["displayName"], "en": manifest["displayName"]},
            "category": manifest.get("category", ""),
            "categoryNames": CATEGORY_NAMES.get(manifest.get("category", ""), {}),
            "order": manifest.get("order", 0),
            "durationSec": manifest.get("durationSec", 0),
            "slots": manifest.get("slots", 0),
            "texts": manifest.get("texts", 0),
            "music": bool(manifest.get("music")),
            "tags": manifest.get("tags", []),
            "premium": bool(manifest.get("premium", False)),
            "thumb": f"{tid}/thumbnail.png",
            "preview": f"{tid}/preview.mp4" if (pkg / "preview.mp4").exists() else None,
            # 16:9 templates: the card above is a storyboard; these are the plain wide frame and loop.
            "width": width,
            "height": height,
            "orientation": "landscape" if width > height else "square" if width == height else "portrait",
            "thumbWide": f"{tid}/thumbnail-wide.png" if (pkg / "thumbnail-wide.png").exists() else None,
            "previewWide": f"{tid}/preview-wide.mp4" if (pkg / "preview-wide.mp4").exists() else None,
            "thumbSquare": f"{tid}/thumbnail-square.png" if (pkg / "thumbnail-square.png").exists() else None,
            "previewSquare": f"{tid}/preview-square.mp4" if (pkg / "preview-square.mp4").exists() else None,
            # Spanish cards: the API serves these to a Spanish app (the plain ones are English, or the only ones).
            **{key: f"{tid}/{name}" for key, name in (("thumbEs", "thumbnail-es.png"), ("previewEs", "preview-es.mp4"),
                                                     ("thumbWideEs", "thumbnail-wide-es.png"),
                                                     ("previewWideEs", "preview-wide-es.mp4"),
                                                     ("thumbSquareEs", "thumbnail-square-es.png"),
                                                     ("previewSquareEs", "preview-square-es.mp4"))
               if (pkg / name).exists()},
            # The YouTube kit draws with the 0.26 shape tools (custom outlines, trim paths): older apps don't get it.
            # The lower thirds with a logo and the clean ones (llt*) lean on 0.29: the 3D turn about the anchor.
            # The rebuilt ones from llt4 on were made and checked with the 0.30 app.
            # The titles (tit*), llt16 and the YouTube pack (yp*) lean on the engine after 0.30.2: Twirl, the real
            # Gaussian blur, 3D depth order and parenting, the linear counter and the Short/Video layout roles.
            # The «Videos de base» elements (fx-*, build_vfx.py) draw with the 0.32 shape engine: clip groups,
            # per-piece tone, drawn holes.
            **({"minAppVersion": "0.32.0"} if tid.startswith("fx-") else
               {"minAppVersion": "0.31.0"} if re.match(r"(tit\d+|yp\d+|llt16|lg\d+|tk\d+|ig\d+)-", tid) else
               {"minAppVersion": "0.30.0"} if re.match(r"llt([4-9]|1\d)-", tid) else
               {"minAppVersion": "0.29.0"} if tid.startswith("llt") else
               {"minAppVersion": "0.26.0"} if manifest.get("category") == "ytkit" else {}),
            "zip": f"{tid}.zip",
            "sha256": hashlib.sha256(data).hexdigest(),
            "bytes": len(data),
        })
        print(f"{tid}: {len(data) / 1e6:.1f} MB", flush=True)
    entries.sort(key=lambda e: (e["order"], e["id"]))
    (args.out / "index.json").write_text(json.dumps({"templates": entries}, ensure_ascii=False, indent=1),
                                         encoding="utf-8")
    print(f"{len(entries)} templates -> {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
