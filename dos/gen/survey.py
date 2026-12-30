import json, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from csplit import split
ROOT = Path(__file__).resolve().parents[3]
sh = json.loads((ROOT / 'shards.json').read_text())
cands = {}
for s in sh['shards']:
    for f in s['functions']:
        cands[(f['segment'], f['start'])] = (f['end'], s['id'])
seen = {}
for n in range(1, 15):
    pid = f'part{n:02}'
    m = json.loads((ROOT / 'src' / f'{pid}_map.json').read_text())
    sym = m['symbols']
    items = split((ROOT / 'src' / f'{pid}.c').read_text(encoding='latin1'))
    rng = [(r['segment'], r['start'], r['end']) for r in sh['shards'][n - 1]['ranges']]
    prev = None; line = []
    for it in items:
        if it[0] != 'func': continue
        name = it[2]; loc = sym.get('_' + name)
        if not loc or 'segment' not in loc:
            line.append(f'{name}=?'); continue
        key = (loc['segment'], loc['offset'])
        inr = any(s == key[0] and a <= key[1] < b for s, a, b in rng)
        tag = '' if inr else '(ctx)'
        if inr:
            if key in seen: tag += f'(DUP {seen[key]})'
            seen[key] = pid
            if key not in cands: tag += '(noncand)'
            if prev and key < prev: tag += '(ORDER)'
            prev = key
        line.append(f'{name}@{key[0]}:{key[1]:04x}{tag}')
    print(pid, rng, len(line)); print('   ', ' '.join(line))
missing = sorted(set(cands) - set(seen))
print('candidates without a definition:', [(s, hex(o), cands[(s, o)][1]) for s, o in missing])
