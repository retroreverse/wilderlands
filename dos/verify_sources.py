"""Audit every active translation unit and header without displaying game data."""
import json
import re
from pathlib import Path
from humanize import HERE, SOURCES, PLACEHOLDER, tokens


def audit():
    manifest = json.loads((HERE / 'names.json').read_text())
    names = [row['name'] for row in manifest.values()]
    assert len(set(n[:31] for n in names)) == len(names), 'BCC identifier collision'
    assert all(len(n) <= 30 for n in names), 'BCC identifier length'
    assert all(re.fullmatch('[a-z][a-z0-9_]*', n) for n in names), 'identifier style'
    for filename in SOURCES:
        text = (HERE / filename).read_text('latin1')
        assert not PLACEHOLDER.search(text), filename + ': placeholder remains'
        significant = ' '.join(text[a:b] for kind, a, b in tokens(text)
                               if kind not in ('ws', 'comment', 'str', 'chr'))
        assert not re.search(r'\b(?:asm|__asm|__emit__|goto)\b', significant), filename + ': forbidden operation'
        assert not re.search(r'\b0x[0-9a-fA-F]{2}\s*,\s*0x[0-9a-fA-F]{2}\s*,\s*0x[0-9a-fA-F]{2}\b', significant), filename + ': raw hex byte run'
    code = (HERE / 'W02.C').read_text('latin1')
    functions = json.loads((HERE / 'FUNCTIONS.JSON').read_text())
    addresses = re.findall(r'Original address: ([0-9A-F]{2}):([0-9A-F]{4})\.', code)
    assert len(addresses) == len(functions) == 271, 'function comment coverage'
    assert {(int(s, 16), int(o, 16)) for s, o in addresses} == {tuple(v) for v in functions.values()}
    header = (HERE / 'D03.H').read_text('latin1')
    for body in re.findall(r'struct \w+ \{([^{}]*)\};', header):
        for line in body.splitlines():
            if ';' in line: assert re.match(r'\s*/\* \+0x[0-9A-F]+ \*/', line), 'field offset missing'
    print('source audit: zero placeholders; 271 address comments; field offsets and BCC names checked')


if __name__ == '__main__':
    audit()
