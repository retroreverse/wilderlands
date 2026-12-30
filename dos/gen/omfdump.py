"""List the SEGDEF/GRPDEF/LEDATA layout of a Borland OMF object:  omfdump.py FILE.OBJ [-f]
-f also lists the fix-ups (location, frame, target)."""
import struct, sys


def index(d, q):
    return (((d[q] & 0x7f) << 8) | d[q + 1], q + 2) if d[q] & 0x80 else (d[q], q + 1)


def fixups(d, where, names, segs, exts, threads):
    out = []; q = 0
    kinds = {0: 'SEG', 1: 'GRP', 2: 'EXT', 4: 'LOC', 5: 'TARGET'}
    while q < len(d):
        if not d[q] & 0x80:                                   # THREAD
            t = d[q]; q += 1; meth = (t >> 2) & 7; num = t & 3; isframe = bool(t & 0x40)
            idx = None
            if not isframe or meth < 3:
                idx, q = index(d, q)
            threads[(isframe, num)] = (meth if isframe else meth & 3, idx)
            continue
        loc = (d[q] >> 2) & 15; off = ((d[q] & 3) << 8) | d[q + 1]; q += 2
        fd = d[q]; q += 1
        if fd & 0x80:
            fm, fi = threads[(True, (fd >> 4) & 3)]
        else:
            fm = (fd >> 4) & 7; fi = None
            if fm < 3:
                fi, q = index(d, q)
        if fd & 8:
            tm, ti = threads[(False, fd & 3)]
        else:
            tm = fd & 3; ti, q = index(d, q)
        disp = 0
        if not fd & 4:
            disp = struct.unpack_from('<H', d, q)[0]; q += 2

        def nm(m, i):
            if m == 0: return 'SEG ' + segs[i - 1][0]
            if m == 1: return 'GRP %d' % i
            if m == 2: return 'EXT ' + exts[i - 1]
            return kinds.get(m, str(m))
        out.append('  FIXUP %s+%#x loc %d frame %s target %s disp %#x' % (where[0], where[1] + off, loc, nm(fm, fi), nm(tm, ti), disp))
    return out


def dump(path, fix=False):
    b = open(path, 'rb').read()
    p = 0; segs = []; names = [None]; out = []; exts = []; threads = {}; where = ('?', 0)
    while p < len(b):
        t = b[p]; l = struct.unpack_from('<H', b, p + 1)[0]; d = b[p + 3:p + 3 + l - 1]
        if t == 0x96:
            q = 0
            while q < len(d):
                n = d[q]; names.append(d[q + 1:q + 1 + n].decode('latin1')); q += 1 + n
        elif t == 0x98:
            segs.append((names[d[3]], names[d[4]], struct.unpack_from('<H', d, 1)[0], d[0]))
            out.append('SEGDEF %d %s class %s length %#x acbp %#x' % ((len(segs),) + segs[-1]))
        elif t == 0x9a:
            out.append('GRPDEF %s %s' % (names[d[0]], [d[i + 1] for i in range(1, len(d), 2)]))
        elif t in (0xa0, 0xa2):
            out.append('%s seg %d %s off %#x len %#x' % ('LEDATA' if t == 0xa0 else 'LIDATA', d[0], segs[d[0] - 1][0],
                                                       struct.unpack_from('<H', d, 1)[0], len(d) - 3))
            where = (segs[d[0] - 1][0], struct.unpack_from('<H', d, 1)[0])
        elif t in (0x90, 0xb6):
            g, q = index(d, 0); sg, q = index(d, q)
            if not sg: q += 2
            while q < len(d):
                n = d[q]; name = d[q + 1:q + 1 + n].decode('latin1'); q += 1 + n
                off = struct.unpack_from('<H', d, q)[0]; q += 2; _, q = index(d, q)
                out.append('%s %s = %s+%#x' % ('PUBDEF' if t == 0x90 else 'LPUBDEF', name, segs[sg - 1][0] if sg else '?', off))
        elif t == 0x8c:
            q = 0
            while q < len(d):
                n = d[q]; exts.append(d[q + 1:q + 1 + n].decode('latin1')); q += 1 + n
                _, q = index(d, q)
        elif t == 0x9c and fix:
            out += fixups(d, where, names, segs, exts, threads)
        p += 3 + l
    return out


if __name__ == '__main__':
    print('\n'.join(dump(sys.argv[1], '-f' in sys.argv)))
