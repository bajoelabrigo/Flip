"""Words side by side in boxes of their own («NEW» «VIDEO», «New» «Trend»): a longer translation runs over its
neighbour («NUEVOVIDEO», «NueTendencia», 0.32.3 Spanish cards QA). In a language where a pair would touch, both
words stay as the design has them (the phrase stays whole rather than half translated)."""
from __future__ import annotations


def _kv(c: dict, key: str, default: float = 0.0) -> float:
    kf = (c.get(key) or {}).get("keyframes") or []
    return sum(q["value"] for q in kf) / len(kf) if kf else default


def _ink(c: dict, text: str) -> tuple[float, float]:
    """A generous guess of where the words' ink goes on the line (capitals and bold are wide)."""
    st = c.get("textStyle") or {}
    px = float(st.get("pixelSize", 64) or 64)
    if st.get("textCase") == "upper":
        text = text.upper()
    em = sum(0.72 if ch.isupper() else 0.3 if ch == " " else 0.56 for ch in text)
    if int(st.get("fontWeight", 400) or 400) >= 700:
        em *= 1.1
    w = em * px + len(text) * float(st.get("letterSpacing", 0) or 0)
    x, bw, align = _kv(c, "x"), _kv(c, "width"), st.get("align", "center")
    lo = x if align in ("left", "justify") else (x + bw - w if align == "right" else x + (bw - w) / 2)
    return lo, lo + w


def touching_pairs(doc: dict) -> list[tuple[dict, dict]]:
    """Text boxes on one line, `a` left of `b`, both one line."""
    texts = [c for t in doc.get("tracks", []) for c in t.get("clips", [])
             if c.get("type") == "text" and c.get("placeholderId") and (c.get("textContent") or "").strip()
             and "\n" not in (c.get("textContent") or "")]
    pairs = []
    for a in texts:
        for b in texts:
            if a is b:
                continue
            pa = float((a.get("textStyle") or {}).get("pixelSize", 64) or 64)
            ya = _kv(a, "y") + _kv(a, "height") / 2
            yb = _kv(b, "y") + _kv(b, "height") / 2
            if abs(ya - yb) > pa * 0.5 or abs(a.get("timelineStartUs", 0) - b.get("timelineStartUs", 0)) > 3_000_000:
                continue
            _, ra = _ink(a, a["textContent"])
            lb, _ = _ink(b, b["textContent"])
            if ra <= lb + pa * 0.2:
                pairs.append((a, b))
    return pairs


def drop_touching(doc: dict, sample: dict) -> int:
    """Removes, per language, the translations of a pair that would run into each other. Returns how many."""
    dropped = 0
    for a, b in touching_pairs(doc):
        ta, tb = a["textContent"], b["textContent"]
        pa = float((a.get("textStyle") or {}).get("pixelSize", 64) or 64)
        langs = set((sample.get(ta) or {}).keys()) | set((sample.get(tb) or {}).keys())
        for lang in langs:
            ta2 = (sample.get(ta) or {}).get(lang, ta)
            tb2 = (sample.get(tb) or {}).get(lang, tb)
            if ta2 == ta and tb2 == tb:
                continue
            _, ra2 = _ink(a, ta2)
            lb2, _ = _ink(b, tb2)
            if ra2 > lb2 + pa * 0.1:
                for t in (ta, tb):
                    if lang in (sample.get(t) or {}):
                        del sample[t][lang]
                        dropped += 1
    for t in [t for t, v in sample.items() if not v]:
        del sample[t]
    return dropped
