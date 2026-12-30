"""Function-level diff of the built DLL against the original, using the linker map.

    python3 build/whole-dll/fdiff.py [-v] [name ...]

Every public code symbol of the map is compared with the original function of the same
canonical name: built size against original size, and the bytes with relocated fields
blanked.  -v disassembles the first difference of each listed function.
"""
import re, sys, json
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
from wholedll import NE
import prepare, compare

def load():
    A, B = NE(compare.ORIG), NE(compare.BUILT)
    pubs = {}
    text = (HERE / (compare.BUILT.stem + '.MAP')).read_text('cp437', 'replace')
    sec = text[text.index('Publics by Value'):]
    for m in re.finditer(r'^\s*([0-9A-F]{4}):([0-9A-F]{4})\s+(?:idle\s+)?(\S+)', sec, flags=re.M):
        pubs.setdefault((int(m.group(1), 16), int(m.group(2), 16)), m.group(3))
    return A, B, pubs

def main():
    A, B, pubs = load()
    want = [a for a in sys.argv[1:] if not a.startswith('-')]
    verbose = '-v' in sys.argv
    p = prepare.Project()
    import wholedll
    g = wholedll.Generator(p)
    # original function table: canonical name -> (seg, off); ends from the next function or object end
    names = json.loads((HERE / 'FUNCTIONS.JSON').read_text())
    orig = sorted((v[0], v[1], k) for k, v in names.items())
    built = {}
    for (seg, off), name in pubs.items():
        if name.startswith('_'): built[name[1:].upper()] = (seg, off)
    bstarts = sorted(v for v in built.values())
    bad = 0; rows = []
    for i, (seg, off, name) in enumerate(orig):
        obj = next(o for o in p.objects if p.in_object(o, seg, off))
        end = min([o2 for s2, o2, _ in orig if s2 == seg and o2 > off] + [obj['code'][2]])
        bpos = built.get(name.upper())
        if bpos is None:
            rows.append((seg, off, name, 'MISSING in map')); bad += 1; continue
        bend = min([o2 for s2, o2 in bstarts if s2 == bpos[0] and o2 > bpos[1]] + [B.segs[bpos[0] - 1]['size']])
        oa = compare.blank(A.segs[seg - 1], A)[off:end]; ob = compare.blank(B.segs[bpos[0] - 1], B)[bpos[1]:bend]
        d = sum(x != y for x, y in zip(oa, ob))
        first = next((k for k, (x, y) in enumerate(zip(oa, ob)) if x != y), None)
        if len(oa) != len(ob) or d or bpos[0] != seg:
            bad += 1
            rows.append((seg, off, name, f'size {len(oa)} -> {len(ob)} ({len(ob) - len(oa):+}), {d} bytes differ, first at +{first}, built at {bpos[0]}:{bpos[1]:04X}'))
            if verbose and (not want or name in want):
                import capstone
                md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_16)
                k0 = max(0, (first if first is not None else min(len(oa), len(ob))) - 24)
                for label, blob, base in (('orig', A.segs[seg - 1]['data'][off:end], off), ('built', B.segs[bpos[0] - 1]['data'][bpos[1]:bend], bpos[1])):
                    rows.append(('', '', '', f'--- {label}'))
                    # decode from the function start so instruction boundaries are right
                    for ins in md.disasm(blob, base):
                        if ins.address - base >= k0 and ins.address - base < k0 + 70:
                            rows.append(('', '', '', f'    +{ins.address - base:04x} {ins.bytes.hex():<14} {ins.mnemonic} {ins.op_str}'))
    for r in rows:
        if r[0] == '': print(r[3])
        elif not want or r[2] in want: print(f'{r[0]}:{r[1]:04X} {r[2]}: {r[3]}')
    print(f'{bad} of {len(orig)} functions differ in size or bytes')
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
