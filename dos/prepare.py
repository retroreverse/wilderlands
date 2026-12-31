"""Generate the whole-DLL build inputs for WLD.DLL (WilderLands I) in build/whole-dll/.

    python3 build/whole-dll/prepare.py

Writes W02.C (the module's one code object: its 271 functions in address order, from the
verified shards), D03.C and D04.C (the two module data segments as typed C initialisers),
WLD.DEF, the kernel import DEFs, the compiler option files, BUILD.LNK and RUN.BAT.
src/ and build/partNN are only read; stage/ holds the copies the generator parses.
"""
import os
import json, re, struct, subprocess, sys
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
sys.path.insert(0, str(HERE / 'gen'))
import wholedll, implib

DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
TOOL = DEDOS / 'research/mbbs-62-td/toolchain'
SDK = DEDOS / 'research/wg200-patches/work/base200/src'
BCINC = TOOL / 'BC31/INCLUDE'
WGLIB = DEDOS / 'research/rsy-100p1/toolchain/WG20DLIB'
DLL = DEDOS / 'rmbbs/oracle/byo-modules/wilderlands/dos/WLDRLNDS/wld.dll'      # read only
SHA = '08649262144cfc9a5dde555e56cea5e6a04ebfd7eadc73eb9461f4611c56dbbb'
OUT = 'WLD'
FLAGS = '-c -ml -2 -O -W- -DTSC_C'
STAGE = HERE / 'stage'
CODE_END = 0xEB21

# staged shard, source shard, preprocessor settings its verifier compiles it with
UNITS = [('part01', 'part01', [])] + [('part02a', 'part02', ['-DPART02_SHOP']), ('part02b', 'part02', [])] \
    + [(f'part{n:02}', f'part{n:02}', []) for n in range(3, 13)]
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"]+)[>"][^\n]*$', re.M)
ADDRESS_NAME = re.compile(r'\bwld_(0[234])_([0-9a-f]{4})\b')


def stage():
    """Copies of the shards for the generator: the same functions, token for token after the
    shard's own macros are expanded (each shard has its own, differently defined `player`,
    `S()`, `CURRENT`...; one translation unit cannot hold them side by side).  The compiler's
    and the SDK's headers are not read here, so their macros stay as written.  The maps are
    brought to one shape."""
    STAGE.mkdir(exist_ok=True)
    for old in STAGE.glob('*'): old.unlink()
    src = ROOT / 'src'
    common = (src / 'common.h').read_text(encoding='latin1').replace('\r\n', '\n')
    for sid, origin, defs in UNITS:
        text = (src / f'{origin}.c').read_text(encoding='latin1').replace('\r\n', '\n')
        text = text.replace('#include "common.h"', common)
        includes = []

        def hoist(m):
            line = f'#include {m.group(1)}{m.group(2)}{">" if m.group(1) == "<" else chr(34)}'
            if line not in includes: includes.append(line)
            return ''
        text = INCLUDE.sub(hoist, text)
        done = subprocess.run(['cpp', '-P', '-C', '-undef', '-nostdinc', '-x', 'c', '-w'] + defs + ['-'], input=text.encode('latin1'),
                              capture_output=True, check=True)
        text = done.stdout.decode('latin1')
        assert not re.search(r'^[ \t]*#[ \t]*(define|undef|if|ifdef|ifndef|else|endif)\b', text, re.M), sid
        text = STAGE_EDITS.get(sid, lambda t: t)(text)
        text, absolute = symbolise(text)
        (STAGE / f'{sid}.c').write_text('\n'.join(includes) + '\n' + text, encoding='latin1')
        m = json.loads((src / f'{origin}_map.json').read_text())
        symbols = {}
        for k, v in m['symbols'].items():
            if 'segment' in v: symbols[k] = dict(segment=v['segment'], offset=v['offset'])
            elif 'module' in v and v['ordinal'] is not None: symbols[k] = dict(module=v['module'], ordinal=v['ordinal'])
        # address-named objects the shared header declares for every shard
        for seg, off in ADDRESS_NAME.findall(text):
            symbols.setdefault(f'_wld_{seg}_{off}', dict(segment=int(seg), offset=int(off, 16)))
        for k, v in EXTRA_SYMBOLS.get(origin, {}).items(): symbols[k] = dict(segment=v[0], offset=v[1])
        for name, off in absolute.items(): symbols['_' + name] = dict(segment=3, offset=off)
        # an address of a data segment that a shard declares as a function (to pass it as a far
        # pointer) is declared as the far object it is
        for k, v in symbols.items():
            if v.get('segment') not in (3, 4): continue
            name = k.lstrip('_')
            decl = re.search(r'\bextern\s+void\s+far\s+%s\s*(\([^)]*\))\s*;' % re.escape(name), text)
            if not decl: continue
            rest = text[:decl.start()] + text[decl.end():]
            rest = re.sub(r'\b%s\b' % re.escape(name), f'((void (far *){decl.group(1)}){name})', rest)
            text = rest[:decl.start()] + f'extern char far {name}[];' + rest[decl.start():]
        (STAGE / f'{sid}.c').write_text('\n'.join(includes) + '\n' + text, encoding='latin1')
        functions = []
        for f in m['functions']:
            a = m['symbols'][f['symbol']]
            if (sid == 'part02a') != (a['offset'] == 0x32D0) and origin == 'part02': continue
            functions.append(dict(symbol=f['symbol'], segment=a['segment'], offset=a['offset'], size=f.get('size') or f.get('target_size')))
        (STAGE / f'{sid}_map.json').write_text(json.dumps(dict(symbols=symbols, functions=functions), indent=1))


HEX = r'0[xX][0-9a-fA-F]+'


def symbolise(text):
    """The shards write an address of data segment 3 that their verifier has no symbol for as a
    number: `(*(RECORD far * near *)0x1add)`, `MK_FP(_DS, 0x1e46)`.  The original names a
    variable or a string literal there, which the linker fills in; the compiler ends an object
    record early rather than start such a field in its last six bytes, and TLINK lists a
    segment's relocations record by record.  So each such number becomes a declared object
    `abs_03_xxxx` of the type the shard's cast gives it; the instruction bytes are the same.
    Returns the text and {name: offset}."""
    from csplit import split
    names = {}

    def name_for(off, ctype):
        key = (off, re.sub(r'\s+', ' ', ctype.strip()))
        if key not in names:
            n = sum(1 for k in names if k[0] == off)
            names[key] = f'abs_03_{off:04x}' + ('' if not n else '_' + 'bcdefghij'[n - 1])
        return names[key]
    # offsets into data segment 4 (reached from a segment-4 symbol) are not touched
    text = re.sub(r'(&\w+\s*\+\s*\(void near \*\))\((%s)\)' % HEX, lambda m: m.group(1) + '(@@' + m.group(2)[2:] + ')', text)
    text = re.sub(r'\bMK_FP\(\s*_DS\s*,\s*(\(\s*)?(%s)(?(1)\s*\))\s*\)' % HEX,
                  lambda m: f'MK_FP(_DS,{name_for(int(m.group(2), 16), "void")})', text)

    def cast(m):
        ctype = m.group(1).strip(); off = int(m.group(3), 16)
        if ctype == 'void': return f'(void near *)({name_for(off, ctype)})'
        return f'({ctype} near *)&{name_for(off, ctype)}'
    text = re.sub(r'\(\s*([^()]*?)\s*near\s*\*\s*\)\s*(\(\s*)?(%s)(?(2)\s*\))' % HEX, cast, text)
    text = text.replace('@@', '0x')
    decl = {name: (f'extern char near {name}[];' if ctype == 'void' else f'extern {ctype} near {name};') for (off, ctype), name in names.items()}
    out = []; seen = set()
    for it in split(text):
        for name in re.findall(r'\babs_03_\w+', it[1]):
            if name not in seen: seen.add(name); out.append(decl[name] + '\n')
        out.append(it[1])
    assert seen == set(decl)
    return ''.join(out), {name: off for (off, ctype), name in names.items()}


# names a shard declares for a module address that its map does not list: (segment, offset)
EXTRA_SYMBOLS = {}
# per staged shard: text edits after macro expansion (none change a function's tokens)
STAGE_EDITS = {}


class Project:
    src = STAGE
    dll = DLL
    out = HERE
    shards = [u[0] for u in UNITS]
    sdk_headers = {'gcomm.h', 'majorbbs.h'}
    extra_symbols = {}
    extra_functions = {}
    always_rename = []
    pre_include = []
    post_include = []
    # back to the command line's options before each function, then the shard's own pragmas
    reset_pragmas = ['#pragma option -Od -O -Z- -k', '#pragma pack()']
    reset_align = ['#pragma pack()']
    functions_unaligned = False
    alias_symbols = True
    alias_imports_only = True       # Borland C++ 3.1 has no object of no size
    typed_tables = True
    # the code unit includes the unit of data segment 3: the original is one module, and its
    # instructions name the far tables of that segment as its own (no symbol in the relocation)
    data_unit_owns = True
    # types of data the shards only see part of: the module block at 3:0000 is the SDK's
    # `struct module` (its description is what part01 names), written with the SDK's members
    data_types = ['struct module { char descrp[25]; void (*lonrou)(); void (*sttrou)(); void (*stsrou)(); void (*injrou)(); '
                  'void (*lofrou)(); void (*huprou)(); void (*mcurou)(); void (*dlarou)(); void (*finrou)(); };',
                  'extern struct module d03_0000;']
    trusted_structs = ['module']
    opaque_data = []
    # original objects in link order: the one code segment loads data segment 3; segment 4 is
    # the same object's far data
    objects = [
        dict(name='W02', code=(2, 0, CODE_END), data=3, dname='D03', included=True),
        dict(name='W02', code=None, data=4, dname='D04'),
    ]

    def __init__(self):
        assert sha256(DLL.read_bytes()).hexdigest() == SHA
        stage()
        self.functions = []; self.symbol = {}
        for sid in self.shards:
            m = json.loads((STAGE / f'{sid}_map.json').read_text())
            for f in m['functions']:
                self.functions.append((f['segment'], f['offset'], f['size'], sid))
                self.symbol[(f['segment'], f['offset'])] = f['symbol'].lstrip('_')
        self.functions.sort()
        at = 0
        for s, o, n, sid in self.functions:
            assert (s, o) == (2, at), (s, hex(o), hex(at)); at += n
        assert at == CODE_END
        self.imports = implib.read(WGLIB / 'GALIMP.LIB'); self.imports.update(implib.read(WGLIB / 'GSBLIMP.LIB'))
        self.header_text = '\n'.join(p.read_text(encoding='latin1') for d in (SDK, BCINC) for p in sorted(d.glob('*.[hH]')))
        self.header_words = set(re.findall(r'[A-Za-z_]\w*', self.header_text))
        self.sdk_typenames = set(re.findall(r'\b([A-Z][A-Z0-9_]{2,})\b', self.header_text)) | {'FILE', 'size_t'}

    def include_dirs(self, sid):
        return [STAGE]

    def owner(self, seg, off):
        for s, o, n, sid in self.functions:
            if s == seg and o <= off < o + n: return sid
        return None

    def owned_name(self, addr, name):
        return self.symbol.get((addr[1], addr[2])) == name

    def in_object(self, obj, seg, off):
        c = obj['code']
        return c is not None and c[0] == seg and c[1] <= off < c[2]

    def defines(self, sid, obj):
        return [dict()]

    def import_name(self, module, ordinal):
        name = ordinal[5:] if isinstance(ordinal, str) else self.imports[(module, ordinal)]
        return name[1:].lower() if name.startswith('_') else name.lower()

    def known_sdk(self, name):
        return name in self.header_words


def segopts(name):
    # W02: code, and data segment 3 with its near, uninitialised and far objects in one segment
    # (in definition order), which is the group `_loadds` loads.  D04: the far data segment 4.
    n = 'W04' if name == 'D04' else 'W02'
    return (f'-zCW02_TEXT -zR{n}_DATA -zTFAR_DATA -zS{n}_GRP -zD{n}_DATA -zG{n}_GRP -zBFAR_DATA\n'
            f'-zE{n}_DATA -zFFAR_DATA -zH{n}_GRP')


def exports():
    """Resident and non-resident name tables of the original (names are the linker's upper case)."""
    b = DLL.read_bytes(); h = struct.unpack_from('<I', b, 60)[0]
    u = lambda p: struct.unpack_from('<H', b, p)[0]

    def table(p):
        out = []
        while b[p]:
            s = b[p + 1:p + 1 + b[p]].decode('latin1'); p += 1 + b[p]; out.append((s, u(p))); p += 2
        return out
    return table(h + u(h + 0x26)), table(struct.unpack_from('<I', b, h + 0x2c)[0])


def main():
    p = Project()
    for stale in list(HERE.glob('W[0-9][0-9].C')) + list(HERE.glob('D[0-9][0-9].C')): stale.unlink()
    g = wholedll.Generator(p)
    report = g.run()
    for r in report: print(r)
    print(f'{len(g.log)} notes in GENERATE.LOG')
    # the code unit reads the declarations of its data segment before the shards' and defines
    # the segment after its functions
    text = (HERE / 'W02.C').read_text(encoding='latin1')
    at = text.index('\n/* ---- ')
    text = text[:at] + '\n/* data segment 3: declared here, defined after the functions */\n#include "D03.H"\n' + text[at:] \
        + '\n/* data segment 3 */\n#pragma option -Od -O -Z- -k\n#include "D03.C"\n'
    (HERE / 'W02.C').write_text(text, encoding='latin1')
    crlf = lambda s: s.replace('\n', '\r\n')
    res, non = exports()
    entries = g.ne.entries
    lines = [f'LIBRARY {res[0][0]}', 'PROTMODE', f"DESCRIPTION '{non[0][0]}'", 'EXPORTS']
    for table in (res[1:], non[1:]):
        for name, ordinal in table:
            seg, off = entries[ordinal]
            fn = g.fn_name.get((seg, off))
            internal = f'={"_" + fn.upper()}' if fn and '_' + fn.upper() != name else ''
            lines.append(f'    {name}{internal}')
    (HERE / f'{OUT}.DEF').write_bytes(crlf('\n'.join(lines) + '\n').encode())
    # import libraries for the two kernel DLLs under the module names the original records
    # (MAJORBBS, GALGSBL): IMPLIB from module definitions listing the SDK libraries' ordinals
    by_mod = {}
    for (mod, ordinal), name in sorted(p.imports.items()): by_mod.setdefault(mod, []).append((ordinal, name))
    implibs = []
    for mod, stem in (('MAJORBBS', 'GALIMP'), ('GALGSBL', 'GSBLIMP')):
        d = [f'LIBRARY {mod}', 'EXPORTS'] + [f'    {name} @{ordinal}' for ordinal, name in by_mod[mod]]
        for (m, ordinal), names in sorted(g.import_alias.items()):
            if m == mod: d += [f'    _{n.upper()} @{ordinal}' for n in sorted(names)]
        (HERE / f'{mod}.DEF').write_bytes(crlf('\n'.join(d) + '\n').encode())
        implibs.append((stem, mod))
    import humanize
    if "--raw" not in sys.argv:
        humanize.apply()
        import verify_sources
        verify_sources.audit()
    print(f'alias symbols: {sum(len(v) for v in g.alias_syms.values())} data, {sum(len(v) for v in g.import_alias.values())} import; '
          f'{len(g.odd_alias)} names at odd addresses share the plain symbol')
    bat = ['@echo off']
    for name in ('W02', 'D04'):
        (HERE / f'{name}.CFG').write_bytes(crlf(f'{FLAGS}\n{segopts(name)}\n-w- -Ib:\\include -Is:\\\n').encode())
        bat.append(f'b:\\bin\\bcc @{name}.CFG {name}.C > {name}.LOG')
    bat += [f'b:\\bin\\implib {stem}.LIB {mod}.DEF > {stem}.LOG' for stem, mod in implibs]
    bat += [f'b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done',
            ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    (HERE / 'RUN.BAT').write_bytes(crlf('\n'.join(bat) + '\n').encode())
    lnk = ('p:\\c0phdll p:\\fpdmy +\nW02 +\nD04\n' + f'{OUT}.DLL\n{OUT}.MAP /m\n'
           'p:\\phapi b:\\lib\\mathh GALIMP GSBLIMP /Twd /s /n\n' + f'{OUT}.DEF\n')
    (HERE / 'BUILD.LNK').write_bytes(crlf(lnk).encode())


if __name__ == '__main__':
    main()
