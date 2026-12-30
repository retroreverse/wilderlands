"""Where the relocation table of code segment 2 first differs in order from the original's.

    python3 build/whole-dll/relorder.py

TLINK lists relocations object record by object record, so a run of the table is one record of
the compiler; the first run that ends elsewhere than the original's shows where the built
object was cut differently (a linker-resolved address the original has and the build lacks)."""
import struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(HERE / 'gen'))
import prepare
a = prepare.DLL.read_bytes(); b = (HERE / (prepare.OUT + '.DLL')).read_bytes()
base = 0xc00 + prepare.CODE_END
n = struct.unpack_from('<H', a, base)[0]
def runs(x):
    offs = [struct.unpack_from('<H', x, base + 2 + 8 * i + 2)[0] for i in range(n)]
    out = []; start = 0
    for i in range(1, n + 1):
        if i == n or offs[i] > offs[i - 1]: out.append((offs[i - 1], offs[start])); start = i
    return out
ra, rb = runs(a), runs(b)
bad = [(x, y) for x, y in zip(ra, rb) if x != y]
print(f'{len(ra)} runs in the original, {len(rb)} built, {len(bad)} differ')
for x, y in bad[:8]: print(f'  original {x[0]:04x}-{x[1]:04x}   built {y[0]:04x}-{y[1]:04x}')
