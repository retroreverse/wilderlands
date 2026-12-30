"""Compare the built DLL with the original, segment by segment.

    python3 build/whole-dll/compare.py [--functions] [--json OUT]

For every NE segment: sizes, differing bytes as stored, and differing bytes with every
relocated field blanked in both images (the stored bytes of a relocated field are link-chain
values, so they differ whenever the relocation order differs even if the targets are equal),
plus a comparison of the relocation sets (site, type, target).  Exit 0 only when the two files
are byte-identical.
"""
import json, sys, collections
from hashlib import sha256
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
from wholedll import NE
import prepare

ORIG = prepare.DLL
BUILT = HERE / (prepare.OUT + '.DLL')


def relset(ne, n):
    return {(r['off'], r['type'], r['add'], r['target']) for r in ne.rels if r['seg'] == n}


def blank(seg, ne):
    d = bytearray(seg['data'])
    for r in ne.rels:
        if r['seg'] == seg['n']:
            for i in range(NE.WIDTH[r['type']]):
                if r['off'] + i < len(d): d[r['off'] + i] = 0
    return bytes(d)


def main():
    a, b = ORIG.read_bytes(), BUILT.read_bytes()
    A, B = NE(ORIG), NE(BUILT)
    print(f'target    {len(a):7} bytes  sha256 {sha256(a).hexdigest()}')
    print(f'candidate {len(b):7} bytes  sha256 {sha256(b).hexdigest()}')
    print(f'identical: {a == b}')
    hdr = min(A.segs[0]['start'], B.segs[0]['start'])
    print(f'header and NE tables (first {hdr} bytes): {sum(x != y for x, y in zip(a[:hdr], b[:hdr]))} differing; '
          f'names equal: {A.names == B.names}; modules equal: {A.mods == B.mods}; entries equal: {A.entries == B.entries}')
    print(f'segments: target {len(A.segs)}, candidate {len(B.segs)}')
    print('seg kind  target  cand   raw-diff  blanked-diff  relocs(t/c)  reloc-set  file-offset(t/c)')
    rows = []
    for i in range(max(len(A.segs), len(B.segs))):
        sa = A.segs[i] if i < len(A.segs) else None; sb = B.segs[i] if i < len(B.segs) else None
        if sa is None or sb is None:
            print(f'{i + 1:3} only in {"target" if sa else "candidate"}'); continue
        n = min(sa['size'], sb['size'])
        raw = sum(x != y for x, y in zip(sa['data'], sb['data'])) + abs(sa['size'] - sb['size'])
        ba, bb = blank(sa, A), blank(sb, B)
        bl = sum(x != y for x, y in zip(ba, bb)) + abs(sa['size'] - sb['size'])
        ra, rb = relset(A, i + 1), relset(B, i + 1)
        rs = 'equal' if ra == rb else f'-{len(ra - rb)} +{len(rb - ra)}'
        kind = 'code' if sa['code'] else 'data'
        print(f'{i + 1:3} {kind} {sa["size"]:7} {sb["size"]:6} {raw:9} {bl:13}   {sa["nrel"]:5}/{sb["nrel"]:<5}  {rs:10} {sa["start"]:#x}/{sb["start"]:#x}  flags {sa["flags"]:#x}/{sb["flags"]:#x}')
        rows.append(dict(segment=i + 1, kind=kind, target=sa['size'], candidate=sb['size'], raw=raw, blanked=bl,
                         relocs_target=sa['nrel'], relocs_candidate=sb['nrel'], reloc_sets_equal=ra == rb))
    if '--functions' in sys.argv:
        # FUNCTIONS.JSON (written by prepare.py): name -> [segment, offset]; a function ends at
        # the next one of its segment
        table = sorted((v[0], v[1], k) for k, v in json.loads((HERE / 'FUNCTIONS.JSON').read_text()).items())
        fns = [(seg, st, min([o for s, o, _ in table if s == seg and o > st] + [A.segs[seg - 1]['size']]), name)
               for seg, st, name in table]
        bad = 0
        for seg, st, en, sid in fns:
            sa, sb = A.segs[seg - 1], B.segs[seg - 1]
            ba, bb = blank(sa, A)[st:en], blank(sb, B)[st:en]
            d = sum(x != y for x, y in zip(ba, bb)) + abs(len(ba) - len(bb))
            ra = {r for r in relset(A, seg) if st <= r[0] < en}; rb = {r for r in relset(B, seg) if st <= r[0] < en}
            if d or ra != rb:
                bad += 1
                first = next((k for k, (x, y) in enumerate(zip(ba, bb)) if x != y), None)
                print(f'  {seg}:{st:04X}-{en:04X} {sid}: {d} bytes differ (first at +{first}), relocs -{len(ra - rb)} +{len(rb - ra)}')
        print(f'functions differing at their original address: {bad} of {len(fns)}')
    for arg in sys.argv:
        if arg.startswith('--json='): Path(arg[7:]).write_text(json.dumps(rows, indent=1))
    return 0 if a == b else 1


if __name__ == '__main__':
    sys.exit(main())
