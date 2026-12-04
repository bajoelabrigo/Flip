"""Phrases made of several text boxes translated piece by piece: lists them «english -> translation» in reading order,
to read them whole and fix the wrong ones in phrases_es.txt. usage: py check_phrases.py > list.txt"""
import io, json, sys
from pathlib import Path

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf8", newline="")
sys.path.insert(0, str(Path(__file__).parent))
import whole_phrases  # noqa: E402

PKG = Path("C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes")


def mean(c, k):
    kf = (c.get(k) or {}).get("keyframes") or []
    return sum(q["value"] for q in kf) / len(kf) if kf else 0.0


done = whole_phrases.load()
seen: dict = {}
for tj in sorted(PKG.glob("*/template.json")):
    m = json.load(open(tj, encoding="utf8"))
    if m["category"] not in ("ytkit", "instagram", "tiktok") or m["id"] in done or m["id"].startswith("ytk-"):
        continue
    s = m.get("sampleTexts") or {}
    d = json.load(open(tj.with_name("project.json"), encoding="utf8"))
    clips = [c for t in d["tracks"] for c in t["clips"] if c.get("type") == "text" and c.get("placeholderId")
             and 1 < len((c.get("textContent") or "").strip()) < 14]
    clips.sort(key=lambda c: (round(c.get("timelineStartUs", 0) / 5e5), round(mean(c, "y") / 40), mean(c, "x")))
    groups: list = []
    for c in clips:
        px = c["textStyle"].get("pixelSize", 0)
        for g in groups:
            last = g[-1]
            if abs(last["timelineStartUs"] - c["timelineStartUs"]) < 8e5 \
                    and 0.5 < px / max(1, last["textStyle"].get("pixelSize", 1)) < 2 \
                    and abs(mean(c, "y") - mean(last, "y")) < px * 1.6:
                g.append(c)
                break
        else:
            groups.append([c])
    for g in groups:
        w = list(dict.fromkeys(c["textContent"] for c in g))
        es = [(s.get(x) or {}).get("es", x) for x in w]
        if len(w) > 1 and es != w:
            seen.setdefault((json.dumps(w, ensure_ascii=False)[1:-1], json.dumps(es, ensure_ascii=False)[1:-1]), []).append(m["id"])
for (a, b), ids in seen.items():
    print(",".join(ids[:40]), "|", a, "->", b)
