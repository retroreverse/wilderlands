"""Headless DOSBox Staging runner for the INFCT.DLL whole-DLL build (Borland C++ 3.1, TLINK 5.1).

    dos.py <workdir> <batch-file-in-workdir> [timeout]

Mounts  B: Borland C++ 3.1   P: Phar Lap RUN286 BC3 libraries   S: Worldgroup 2 SDK src
        C: workdir (cwd)
No window, no sound (SDL dummy drivers, DISPLAY unset).  Nothing but the batch runs.
"""
import os, subprocess, sys
from pathlib import Path

DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
MOUNTS = {
    'b': DEDOS / 'research/mbbs-62-td/toolchain/BC31',
    'p': DEDOS / 'research/mbbs-62-td/toolchain/RUN286/BC3/LIB',
    's': DEDOS / 'research/wg200-patches/work/base200/src',
}
CONF = "[sdl]\noutput=surface\n[dosbox]\nmemsize=32\n[cpu]\ncore=normal\ncpu_cycles=max\n[mixer]\nnosound=true\n"


def run(work, batch, timeout=600):
    work = Path(work).resolve()
    conf = work / 'dosbox.conf'
    conf.write_text(CONF)
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    env.pop('DISPLAY', None); env.pop('WAYLAND_DISPLAY', None)
    for kind in ('CONFIG', 'STATE', 'CACHE', 'DATA'):
        q = work / ('xdg-' + kind.lower()); q.mkdir(exist_ok=True); env['XDG_' + kind + '_HOME'] = str(q)
    args = ['timeout', str(timeout), 'dosbox-staging', '-conf', str(conf), '-noprimaryconf']
    for d, p in MOUNTS.items():
        args += ['-c', f'mount {d} {p}']
    args += ['-c', f'mount c {work}', '-c', 'c:', '-c', batch, '-c', 'exit']
    with (work / 'dosbox.log').open('w') as f:
        return subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode


if __name__ == '__main__':
    sys.exit(run(sys.argv[1], sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 600))
