"""Phrases split over several text boxes, translated whole (phrases_<lang>.txt: id|piece=translation|...).

Word by word they came out half English («SIGUE YOUR DREAM», 0.32.4 QA). In a language without the phrase, the whole
display phrase stays as designed; the small lines (handles, taglines) keep their translation.
words_<lang>.txt (same format): only a better or shorter word for that language, the others are left alone."""
from __future__ import annotations

from pathlib import Path

HERE = Path(__file__).parent


def load(kind: str = "phrases") -> dict[str, dict[str, dict[str, str]]]:
    """{template id: {lang: {piece: translation}}}"""
    out: dict[str, dict[str, dict[str, str]]] = {}
    for f in sorted(HERE.glob(f"{kind}_*.txt")):
        lang = f.stem.split("_", 1)[1]
        for line in f.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            tid, *pairs = line.split("|")
            out.setdefault(tid, {})[lang] = dict(p.replace("\\n", "\n").split("=", 1) for p in pairs)
    return out


WORDS = load("words")


def apply(tid: str, doc: dict, sample: dict, phrases: dict, langs) -> int:
    n = whole(tid, doc, sample, phrases, langs)
    for lang, own in WORDS.get(tid, {}).items():
        for piece, to in own.items():
            sample.setdefault(piece, {})[lang] = to
            n += 1
    return n


def whole(tid: str, doc: dict, sample: dict, phrases: dict, langs) -> int:
    by_lang = phrases.get(tid)
    if not by_lang:
        return 0
    pieces = {p for d in by_lang.values() for p in d}
    size = {}
    for t in doc.get("tracks", []):
        for c in t.get("clips", []):
            if c.get("type") == "text":
                px = float((c.get("textStyle") or {}).get("pixelSize", 0) or 0)
                text = c.get("textContent") or ""
                size[text] = max(size.get(text, 0.0), px)
    floor = 0.6 * min((size[p] for p in pieces if p in size), default=0.0)
    n = 0
    for lang in langs:
        if lang == "en":
            continue
        own = by_lang.get(lang)
        if own is None:
            for text in list(sample):
                if text in pieces or size.get(text, 0.0) >= floor > 0:
                    n += sample[text].pop(lang, None) is not None
        else:
            for piece, to in own.items():
                sample.setdefault(piece, {})[lang] = to
                n += 1
    for text in [t for t, v in sample.items() if not v]:
        del sample[text]
    return n
