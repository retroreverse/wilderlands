#!/usr/bin/env python3
"""Cross-platform Worldgroup 3.x NT build (WLD.DLL) using Borland C++ 5.0 (BCC32 + TLINK32)."""
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SRC = ROOT / 'dos'
OBJ = HERE / 'obj'
OUT = HERE / 'out'
PREFIX = HERE / '.wine'

WORKSPACE = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC5 = Path(os.environ.get('BC5', WORKSPACE / 'research/nt-gsbl/toolchain/BC5'))
WG3_INC = Path(os.environ.get('WG3_INC', WORKSPACE / 'reconstructions/unified-mbbs-repos/global-chatter/nt/vendor/inc'))
WG3_LIB = Path(os.environ.get('WG3_LIB', WORKSPACE / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'))

DLL_NAME = 'WLD.DLL'
DEF_NAME = 'WLD.DEF'

COMMON_FLAGS = [
    '-c', '-3', '-Od', '-k-', '-WM', '-D_RTLDLL', '-K', '-w-',
    '-DGCWINNT', '-Dfar=', '-D_far=', '-D__far=', '-Dnear=', '-Dhuge=',
]


def win(path: Path) -> str:
    return 'Z:' + str(path.resolve()).replace('/', '\\')


def wine_env() -> dict:
    return dict(
        os.environ,
        DISPLAY='',
        SDL_VIDEODRIVER='dummy',
        SDL_AUDIODRIVER='dummy',
        WINEDEBUG='-all',
        WINEDLLOVERRIDES='winemenubuilder.exe=d;winedbg.exe=d',
        TZ='UTC',
        WINEPREFIX=str(PREFIX),
        TMP=win(OBJ),
        TEMP=win(OBJ),
    )


def run_wine(cmd, log_path: Path, cwd: Path):
    env = wine_env()
    with log_path.open('wb') as logf:
        proc = subprocess.run(
            ['timeout', '60'] + [str(c) for c in cmd],
            cwd=cwd,
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=logf,
            stderr=subprocess.STDOUT,
            timeout=90,
        )
    text = log_path.read_bytes().decode('latin1', errors='replace')
    if proc.returncode != 0 or re.search(r'^\s*(Error|Fatal)\b', text, re.M):
        raise SystemExit(f'{log_path.name}: exit {proc.returncode}\n{text[-4000:]}')


def ensure_prefix():
    PREFIX.mkdir(parents=True, exist_ok=True)
    if not (PREFIX / 'system.reg').exists():
        run_wine(['wineboot', '-u'], OBJ / 'WINEBOOT.LOG', HERE)


def compile_unit(src_path: Path, extra_flags, log_name: str):
    inc_dirs = [HERE, SRC, WG3_INC, BC5 / 'INCLUDE']
    rsp = OBJ / (src_path.stem + '.RSP')
    rsp.write_text(
        ' '.join(COMMON_FLAGS + extra_flags)
        + ' -I' + ';'.join(map(win, inc_dirs))
        + ' -n' + win(OBJ) + '\n'
        + win(src_path) + '\n'
    )
    run_wine(['wine', BC5 / 'BIN/BCC32.EXE', '@' + win(rsp)], OBJ / log_name, OBJ)


def main():
    for d in (OBJ, OUT):
        if d.exists():
            shutil.rmtree(d)
        d.mkdir(parents=True)

    ensure_prefix()

    # Compile W02.C and D04.C with -a1 (1-byte packed DOS layout) and wg3_compat.c with -a4 (WG3 NT ABI).
    compile_unit(SRC / 'W02.C', ['-a1'], 'W02.LOG')
    compile_unit(SRC / 'D04.C', ['-a1'], 'D04.LOG')
    compile_unit(HERE / 'wg3_compat.c', ['-a4'], 'WG3_COMPAT.LOG')

    libs = [
        BC5 / 'LIB/CW32MTI.LIB',
        BC5 / 'LIB/IMPORT32.LIB',
        WG3_LIB / 'wgserver.lib',
        WG3_LIB / 'galgsbl.lib',
        WG3_LIB / 'galme.lib',
    ]
    objs = [
        BC5 / 'LIB/C0D32.OBJ',
        OBJ / 'W02.OBJ',
        OBJ / 'D04.OBJ',
        OBJ / 'wg3_compat.obj',
    ]
    out_dll = OUT / DLL_NAME
    def_path = HERE / DEF_NAME
    link_rsp = OBJ / 'LINK.RSP'
    link_rsp.write_text(
        '-V3.10 -Tpd -ap -m -s -L' + win(BC5 / 'LIB') + ' '
        + '+'.join(map(win, objs)) + ','
        + win(out_dll) + ','
        + win(OUT / (Path(DLL_NAME).stem + '.MAP')) + ','
        + '+'.join(map(win, libs)) + ','
        + win(def_path) + '\n'
    )
    run_wine(['wine', BC5 / 'BIN/TLINK32.EXE', '@' + win(link_rsp)], OBJ / 'TLINK32.LOG', OBJ)

    if not out_dll.exists():
        raise SystemExit(f'Expected output DLL not found: {out_dll}')
    print(f'BUILT NT DLL: {out_dll} ({out_dll.stat().st_size} bytes)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
