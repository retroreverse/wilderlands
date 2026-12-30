"""Read an OMF import library: {(MODULE, ordinal): public name}.   implib.py FILE.LIB"""
import struct, sys


def read(path):
    b = open(path, 'rb').read()
    assert b[0] == 0xF0, 'not an OMF library'
    page = struct.unpack_from('<H', b, 1)[0] + 3
    dict_off = struct.unpack_from('<I', b, 3)[0]
    out = {}; p = page
    while p < dict_off:
        t = b[p]
        if t == 0xF1: break
        l = struct.unpack_from('<H', b, p + 1)[0]; d = b[p + 3:p + 3 + l - 1]
        if t == 0x88 and len(d) > 3 and d[1] == 0xA0 and d[2] == 1:          # COMENT, IMPDEF
            byord = d[3]; q = 4
            n = d[q]; name = d[q + 1:q + 1 + n].decode('latin1'); q += 1 + n
            n = d[q]; mod = d[q + 1:q + 1 + n].decode('latin1'); q += 1 + n
            if byord: out[(mod.upper().replace('.DLL', ''), struct.unpack_from('<H', d, q)[0])] = name
        p += 3 + l
        if t == 0x8A or t == 0x8B:                                           # MODEND: next page
            p = (p + page - 1) // page * page
    return out


if __name__ == '__main__':
    r = read(sys.argv[1])
    for k in sorted(r): print(k, r[k])
