"""Lists the templates whose phrase is split over several text boxes, in reading order, to translate it whole
(phrases_<lang>.json). Word by word it came out half English (0.32.4 QA). usage: py phrases.py > phrases.txt"""
import json, re, sys, io
from pathlib import Path
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf8", newline="")
PKG = Path("C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes")
HERE = Path(__file__).parent
rows = json.load(open(HERE / "texts_by_template.json", encoding="utf8"))
frag = set(json.load(open(HERE / "fragments.json", encoding="utf8")))
es = json.load(open(HERE / "tr_es.json", encoding="utf8"))


def mean(c, k):
    kf = (c.get(k) or {}).get("keyframes") or []
    return sum(q["value"] for q in kf) / len(kf) if kf else 0.0


for tid, r in rows.items():
    if tid.startswith("fx-"):
        continue
    s = json.load(open(PKG / tid / "template.json", encoding="utf8")).get("sampleTexts", {})
    left = [t for t in r["texts"] if not s.get(t, {}).get("es") and re.search("[A-Za-z]{2}", t)
            and (t in frag or (es.get(t) and es[t] != t))]
    if not left or tid.startswith("ytk-"):
        continue  # the ytk ones are Spanish already
    doc = json.load(open(PKG / tid / "project.json", encoding="utf8"))
    seen, out = set(), []
    clips = [c for t in doc["tracks"] for c in t["clips"] if c.get("type") == "text" and c.get("placeholderId")
             and len((c.get("textContent") or "").strip()) > 1]
    clips.sort(key=lambda c: (round(c.get("timelineStartUs", 0) / 5e5), round(mean(c, "y") / 40), mean(c, "x")))
    for c in clips:
        t = c["textContent"]
        if t in seen:
            continue
        seen.add(t)
        cur = s.get(t, {}).get("es")
        out.append(f"   {c.get('timelineStartUs', 0) / 1e6:4.1f}s y{mean(c, 'y'):5.0f} x{mean(c, 'x'):5.0f} "
                   f"px{c['textStyle'].get('pixelSize', 0):4.0f} {json.dumps(t, ensure_ascii=False)}"
                   + (f" -> {json.dumps(cur, ensure_ascii=False)}" if cur else ""))
    print(f"## {tid}\n" + "\n".join(out))
