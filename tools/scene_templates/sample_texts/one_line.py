"""One-line text boxes keep a longer translation on one line (0.32.3, Spanish cards QA).

A box only one line tall with word wrap on cut a word longer than the sample («new» -> «nuevo» drew «nuev»): the
wrap moves the rest of a word that does not fit nowhere visible, and shrink to fit only measures the width when the
wrap is off. Word wrap off on those boxes draws the same as before when the text fits (the line is aligned in the
box either way) and shrinks the letters when it does not."""
from __future__ import annotations

import json
from pathlib import Path


def one_line_box(c: dict) -> bool:
    if c.get("type") != "text" or not c.get("placeholderId"):
        return False
    text = c.get("textContent") or ""
    st = c.get("textStyle") or {}
    if "\n" in text or len(text.strip()) < 2 or not st.get("wordWrap", True) or st.get("pathSvg"):
        return False
    hk = (c.get("height") or {}).get("keyframes") or []
    wk = (c.get("width") or {}).get("keyframes") or []
    if len(hk) != 1 or len(wk) != 1:
        return False
    px = float(st.get("pixelSize", 64) or 64)
    lh = float(st.get("lineHeight", 1.0) or 1.0)
    spacing = float(st.get("letterSpacing", 0.0) or 0.0)
    if hk[0]["value"] >= 1.9 * px * lh:
        return False
    # Only where the sample surely fits on one line already (a generous width guess), so it looks the same.
    guess = len(text) * (px * 0.75 + max(0.0, spacing))
    return guess <= wk[0]["value"]


def unwrap(doc: dict) -> int:
    n = 0
    for tr in doc.get("tracks", []):
        for c in tr.get("clips", []):
            if one_line_box(c):
                c["textStyle"]["wordWrap"] = False
                n += 1
    return n


def unwrap_file(path: Path) -> int:
    raw = path.read_text(encoding="utf-8")
    doc = json.loads(raw)
    n = unwrap(doc)
    if n:
        nl = "\r\n" if "\r\n" in raw else "\n"
        second = raw.split("\n", 2)[1] if "\n" in raw else ""
        indent = len(second) - len(second.lstrip(" ")) or None
        out = json.dumps(doc, ensure_ascii=False, indent=indent).replace("\n", nl)
        path.write_bytes(out.encode("utf-8"))
    return n
