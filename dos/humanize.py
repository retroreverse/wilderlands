"""Presentation-only C pass; preserve every executable token except identifiers.

The rename manifest records address provenance separately from readable names.
Never derive names from numeric literals or activation material.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
from csplit import tokens

SOURCES = ('W02.C', 'D03.C', 'D03.H', 'D04.C')
PLACEHOLDER = re.compile(r'\b(?:d\d\d_\w+|s_\w+|g_\w+|sub_\w+|loc_\w+|arg[12])\b')


def rewrite(text, names):
    out = []
    for kind, a, b in tokens(text):
        value = text[a:b]
        if kind == 'word': value = names.get(value, value)
        elif kind == 'pp':
            value = '#' + rewrite(' ' + value[1:], names)[1:]
        out.append(value)
    return ''.join(out)


def code_tokens(text):
    return [(kind, text[a:b]) for kind, a, b in tokens(text)
            if kind not in ('ws', 'comment')]


def apply():
    manifest = json.loads((HERE / 'names.json').read_text())
    names = {old: row['name'] for old, row in manifest.items()}
    functions = json.loads((HERE / 'FUNCTIONS.JSON').read_text())
    for filename in SOURCES:
        path = HERE / filename
        text = path.read_text('latin1')
        original = text
        # Keep compiler option and control-flow quirks visible at the function boundary.
        def comment(m):
            seg, off = int(m[1]), int(m[2], 16)
            old = next(k for k, v in functions.items() if v == [seg, off])
            row = manifest[old]
            return ('/*\n * ' + row['comment'] + '\n * Original address: '
                    + f'{seg:02X}:{off:04X}.\n */')
        if filename == 'W02.C':
            text = re.sub(r'/\* (\d+):([0-9A-F]{4})  \(part\w+\) \*/', comment, text)
        text = rewrite(text, names)
        # Use the same 16-bit type layout model as the data writer. Comments
        # describe offsets; they never participate in compiler input tokens.
        if filename == 'D03.H':
            import typed_data
            db = typed_data.TypeDB(int_size=2, default_pack=1)
            db.read(text)
            def fields(m):
                st = db.structs[m[1]][-1]
                members, _ = typed_data.layout(st, st.pack)
                offsets = {name: off for off, name, kind in members}
                rows = []
                for decl in m[2].split(';'):
                    if not decl.strip(): continue
                    words = re.findall(r'\b[A-Za-z_]\w*\b', decl)
                    field = next(w for w in words if w in offsets)
                    rows.append(f'    /* +0x{offsets[field]:02X} */ {decl.strip()};')
                return 'struct ' + m[1] + ' {\n' + '\n'.join(rows) + '\n};'
            text = re.sub(r'struct (\w+) \{([^{}]*)\};', fields, text)
        text = text.replace('Each object is named for its offset;', 'Names follow names.json;')
        assert code_tokens(rewrite(original, names)) == code_tokens(text), filename
        path.write_text(text, 'latin1')
    definition = HERE / 'WLD.DEF'
    export_names = {'_' + old.upper(): '_' + new.upper() for old, new in names.items()}
    definition.write_bytes(rewrite(definition.read_text(), export_names).replace("\n", "\r\n").encode())
    (HERE / 'FUNCTIONS.JSON').write_text(json.dumps({names[k]: v for k, v in functions.items()}, indent=1))


if __name__ == '__main__':
    apply()
