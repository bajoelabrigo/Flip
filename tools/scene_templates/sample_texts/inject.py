"""Writes "sampleTexts" into each package's template.json from tr_<lang>.json (source text -> translation).
A language whose translation equals the source is still written (the app then keeps the text as it is)."""
import glob, json, os
from pathlib import Path
from one_line import unwrap_file
from side_by_side import drop_touching
import whole_phrases
P = r"C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes"
Q = os.path.dirname(os.path.abspath(__file__))
rows = json.load(open(os.path.join(Q, 'texts_by_template.json'), encoding='utf-8'))
# Word fragments (a word or phrase split over several boxes): left as they are, but only in the templates that are
# really split (two or more of their texts are fragments), so a standalone «TÍTULO» elsewhere is still translated.
fragments = set(json.load(open(os.path.join(Q, 'fragments.json'), encoding='utf-8')))
trs = {}
for f in sorted(glob.glob(os.path.join(Q, 'tr_*.json'))):
    lang = os.path.basename(f)[3:-5]
    trs[lang] = json.load(open(f, encoding='utf-8'))
print('languages:', sorted(trs))
changed = 0
unwrapped = 0
dropped = 0
phrases = whole_phrases.load()
whole = 0
for tid, r in rows.items():
    split = sum(1 for t in r['texts'] if t in fragments) >= 2
    texts = [t for t in r['texts'] if not (split and t in fragments)] + r['letters']
    if not texts and tid not in phrases and tid not in whole_phrases.WORDS:
        continue
    sample = {}
    for t in texts:
        by = {lang: tr[t] for lang, tr in trs.items() if isinstance(tr.get(t), str) and tr[t].strip()}
        if by:
            sample[t] = by
    # One-line boxes: a longer translation shrinks instead of losing its last letters (one_line.py).
    if os.path.exists(os.path.join(P, tid, 'project.json')):
        unwrapped += unwrap_file(Path(P, tid, 'project.json'))
    # Words side by side that a translation would run together keep the design's words (side_by_side.py).
    if os.path.exists(os.path.join(P, tid, 'project.json')):
        doc = json.load(open(os.path.join(P, tid, 'project.json'), encoding='utf-8'))
        dropped += drop_touching(doc, sample)
        whole += whole_phrases.apply(tid, doc, sample, phrases, trs)
    path = os.path.join(P, tid, 'template.json')
    raw = open(path, encoding='utf-8', newline='').read()
    m = json.loads(raw)
    if m.get('sampleTexts') == sample:
        continue
    m['sampleTexts'] = sample
    nl = '\r\n' if '\r\n' in raw else '\n'
    out = json.dumps(m, ensure_ascii=False, indent=2).replace('\n', nl)
    open(path, 'w', encoding='utf-8', newline='').write(out)
    changed += 1
print(changed, 'template.json updated;', unwrapped, 'one-line boxes unwrapped;', dropped, 'side-by-side translations left as designed;', whole, 'phrase pieces')
