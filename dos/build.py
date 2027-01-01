"""Build WLD.DLL from the generated sources, headless.

    python3 build/whole-dll/build.py [--no-prepare]

Runs prepare.py, then RUN.BAT under DOSBox Staging (Borland C++ 3.1 BCC, IMPLIB, TLINK 5.1),
prints every compiler error and the linker log, and exits 0 only if TLINK returned 0 with no
error line and WLD.DLL exists.
"""
import re, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dos

if '--no-prepare' not in sys.argv and (HERE.parent / 'src').exists():
    subprocess.run([sys.executable, str(HERE / 'prepare.py')], check=True)
for stale in list(HERE.glob('*.OBJ')) + list(HERE.glob('*.LOG')) + [HERE / n for n in ('LINK.RC', 'WLD.DLL', 'WLD.MAP')] + [HERE / n for n in ("GALIMP.LIB", "GSBLIMP.LIB")]:
    if stale.name != 'GENERATE.LOG': stale.unlink(missing_ok=True)
rc = dos.run(HERE, 'RUN.BAT', 1500)
bad = 0
for log in sorted(HERE.glob('[WD]0[0-9].LOG')):
    text = log.read_text('cp437', 'replace')
    errs = [l for l in text.splitlines() if l.startswith('Error') or l.startswith('Fatal')]
    warns = sum(l.startswith('Warning') for l in text.splitlines())
    obj = log.with_suffix('.OBJ').exists()
    if errs or not obj:
        bad += 1; print(f'{log.stem}: {len(errs)} errors, object {"made" if obj else "MISSING"}')
        for l in errs[:int(next((a.split('=')[1] for a in sys.argv if a.startswith('--errors=')), 12))]: print('   ', l)
    else:
        print(f'{log.stem}: ok ({warns} warnings)')
link = (HERE / 'LINK.LOG').read_text('cp437', 'replace') if (HERE / 'LINK.LOG').exists() else ''
code = (HERE / 'LINK.RC').read_text().strip() if (HERE / 'LINK.RC').exists() else '?'
lines = [l for l in link.splitlines() if l.strip()]
errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
undefined = [l for l in errors if 'Undefined symbol' in l]
print(f'dosbox exit {rc}; TLINK exit {code}; linker errors {len(errors)}; unresolved symbols {len(undefined)}')
for l in lines[:40]: print('   ', l)
ok = rc == 0 and code == '0' and not errors and not bad and (HERE / 'WLD.DLL').exists()
if ok:
    import prepare
    identical = (HERE / 'WLD.DLL').read_bytes() == prepare.DLL.read_bytes()
    print(f'whole-DLL byte identity: {identical}')
    ok = ok and identical
sys.exit(0 if ok else 1)
