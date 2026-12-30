"""Instruction-level diff of one function between the original and the built DLL (branch and
call targets ignored):   idiff.py NAME [max-hunks]      (needs capstone)"""
import sys, json, re, difflib
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(HERE / 'gen'))
import compare
from wholedll import NE
from capstone import Cs, CS_ARCH_X86, CS_MODE_16


def main():
    name = sys.argv[1]; hunks = int(sys.argv[2]) if len(sys.argv) > 2 else 3
    A, B = NE(compare.ORIG), NE(compare.BUILT)
    F = json.loads((HERE / 'FUNCTIONS.JSON').read_text())
    seg, off = F[name]
    starts = sorted(o for s, o in F.values() if s == seg)
    end = next((o for o in starts if o > off), A.segs[seg - 1]['size'])
    text = (HERE / (compare.BUILT.stem + '.MAP')).read_text('cp437', 'replace')
    pub = {}
    for m in re.finditer(r'^\s*([0-9A-F]{4}):([0-9A-F]{4})\s+(?:idle\s+)?(\S+)', text, flags=re.M):
        pub[m.group(3)] = (int(m.group(1), 16), int(m.group(2), 16))
    bs, bo = pub['_' + name.upper()]
    bstarts = sorted(o for s, o in pub.values() if s == bs)
    bend = next((o for o in bstarts if o > bo), B.segs[bs - 1]['size'])
    md = Cs(CS_ARCH_X86, CS_MODE_16)

    def dis(N, s, a, b):
        out = []
        for i in md.disasm(N.segs[s - 1]['data'][a:b], 0):
            op = i.op_str
            if i.mnemonic.startswith('j') or i.mnemonic in ('call', 'loop'): op = 'T'
            out.append((f'{i.mnemonic} {op}', i.address))
        return out
    x, y = dis(A, seg, off, end), dis(B, bs, bo, bend)
    sm = difflib.SequenceMatcher(None, [t for t, _ in x], [t for t, _ in y], autojunk=False)
    n = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal': continue
        n += 1
        if n > hunks: break
        print(f'@@ orig +{x[i1][1] if i1 < len(x) else -1:04x}  built +{y[j1][1] if j1 < len(y) else -1:04x}')
        for t, a in x[max(0, i1 - 2):i1]: print('      ', t)
        for t, a in x[i1:i2]: print('  -   ', t)
        for t, a in y[j1:j2]: print('  +   ', t)
    print(f'{sum(1 for o in sm.get_opcodes() if o[0] != "equal")} differing hunks')


main()
