"""Sample texts of the kit (ytkit/instagram/tiktok) and Videos de base (fx-*) templates, for translation.
Plain texts: every placeholder text clip with 2+ characters. Letter titles: 1-char placeholder clips chained into
words like the app does (same size, in placeholder order, split where far / turning / numbering jumps)."""
import json, os, re, math, sys
P = r"C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes"
OUT = os.path.dirname(os.path.abspath(__file__))
def mean(t, fb=0.0):
    if not t or not t.get('keyframes'): return fb
    v = [k['value'] for k in t['keyframes']]; return sum(v) / len(v)
def letter_words(clips):
    items = []
    for c in clips:
        t = (c.get('textContent') or '').strip()
        m = re.search(r'(\d+)$', c.get('placeholderId') or '')
        if len(t) != 1 or not m: continue
        px = c['textStyle'].get('pixelSize', 64)
        cx = mean(c.get('x')) + mean(c.get('width')) / 2; cy = mean(c.get('y')) + mean(c.get('height')) / 2
        items.append(dict(ch=t, px=px, order=int(m.group(1)), c=(cx, cy)))
    items.sort(key=lambda i: i['order'])
    same = lambda a, b: abs(a - b) <= 0.03 * max(a, b)
    cells = []
    for it in items:
        for cell in cells:
            if cell['ch'] == it['ch'] and same(cell['px'], it['px']) and math.dist(cell['c'], it['c']) < 0.3 * it['px']:
                break
        else:
            cells.append(dict(it))
    used = [False] * len(cells); words = []
    for i in range(len(cells)):
        if used[i]: continue
        line = []; px = cells[i]['px']
        for j in range(i, len(cells)):
            if used[j] or not same(cells[j]['px'], px): continue
            brk = False
            if line:
                st = (cells[j]['c'][0] - line[-1]['c'][0], cells[j]['c'][1] - line[-1]['c'][1])
                brk = math.hypot(*st) > 2.2 * px or cells[j]['order'] - line[-1]['order'] > 500
                if not brk and len(line) >= 2:
                    pv = (line[-1]['c'][0] - line[-2]['c'][0], line[-1]['c'][1] - line[-2]['c'][1])
                    l = math.hypot(*pv) * math.hypot(*st)
                    brk = l > 1e-9 and (pv[0] * st[0] + pv[1] * st[1]) / l < 0.5
            if brk:
                if len(line) >= 3: break
                line = []
            line.append(cells[j]); used[j] = True
        if len(line) < 3: continue
        if line[-1]['c'][0] < line[0]['c'][0]: line.reverse()
        steps = [math.dist(line[k - 1]['c'], line[k]['c']) for k in range(1, len(line))]
        med = sorted(steps)[len(steps) // 2]
        w = line[0]['ch'] + ''.join((' ' if steps[k - 1] > 1.45 * med else '') + line[k]['ch'] for k in range(1, len(line)))
        words.append(w)
    return list(dict.fromkeys(words))
sel = {d for d in os.listdir(P) if os.path.exists(os.path.join(P, d, 'template.json'))
       and json.load(open(os.path.join(P, d, 'template.json'), encoding='utf-8')).get('category') in ('ytkit', 'instagram', 'tiktok')}
rows = {}
for tid in sorted(os.listdir(P)):
    if not (tid in sel or tid.startswith('fx-')): continue
    try: d = json.load(open(os.path.join(P, tid, 'project.json'), encoding='utf-8'))
    except Exception: continue
    clips = [c for tr in d.get('tracks', []) for c in tr.get('clips', []) if c.get('type') in ('text', 'subtitle') and c.get('placeholderId')]
    plain = list(dict.fromkeys((c.get('textContent') or '') for c in clips if len((c.get('textContent') or '').strip()) >= 2))
    rows[tid] = {'texts': plain, 'letters': letter_words(clips)}
json.dump(rows, open(os.path.join(OUT, 'texts_by_template.json'), 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=0)
uniq = {}
for tid, r in rows.items():
    for t in r['texts'] + r['letters']:
        uniq.setdefault(t, []).append(tid)
json.dump(sorted(uniq), open(os.path.join(OUT, 'unique.json'), 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=0)
print(len(rows), 'templates;', sum(1 for r in rows.values() if r['texts'] or r['letters']), 'with text;', len(uniq), 'unique strings;', sum(len(t) for t in uniq), 'chars')
print('letters:', sum(len(r['letters']) for r in rows.values()))
