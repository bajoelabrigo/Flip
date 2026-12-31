# Which rows of the inventories no coverage table mentions. python docs/bloodshot/falta.py
import re, pathlib
d = pathlib.Path(__file__).parent
rows = lambda f: re.findall(r'^\| *([A-Z]?\d+) *\|', (d / f).read_text(encoding='utf8'), re.M)
def said(f):
    out, block = {'inv-imagen.md': set(), 'inv-movimiento.md': set(), 'inv-flujo.md': set()}, None
    p = d / f
    if not p.exists(): return out
    block = {'cubre-imagen.md': 'inv-imagen.md', 'cubre-sim.md': 'inv-movimiento.md', 'cubre-flujo.md': 'inv-flujo.md'}.get(f)
    for line in p.read_text(encoding='utf8').splitlines():
        if line.startswith('#'):
            block = next((k for k in out if k in line), block)
        m = re.match(r'\| *([A-Z]?\d+(?:[-–, ]+[A-Z]?\d+)*) *\|', line)
        # H and the like are told in prose too.
        for part in (m.group(1).split(',') if m else []):
            q = re.findall(r'([A-Z]?)(\d+)', part)
            if len(q) == 2: out[block] |= {q[0][0] + str(i) for i in range(int(q[0][1]), int(q[1][1]) + 1)}
            elif q: out[block].add(q[0][0] + q[0][1])
    return out
all_ = [said(f) for f in ('cubre-imagen.md', 'cubre-sim.md', 'cubre-flujo.md', 'cubre-motor.md')]
for inv in ('inv-imagen.md', 'inv-movimiento.md', 'inv-flujo.md'):
    r = rows(inv); got = set().union(*(a[inv] for a in all_)); print(inv, len(r), 'rows; without a word:', [x for x in r if x not in got])
