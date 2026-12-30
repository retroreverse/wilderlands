"""Rebuild from no generated C/H/OBJ/DLL/MAP and verify the complete artifact."""
import subprocess
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent


def main():
    for pattern in ('W[0-9][0-9].C', 'D[0-9][0-9].C', 'D[0-9][0-9].H', '*.OBJ', '*.DLL', '*.MAP'):
        for path in HERE.glob(pattern): path.unlink()
    for args in (['-m', 'unittest', '-v', 'test_humanize'], ['build.py'],
                 ['verify_sources.py'], ['compare.py'], ['fdiff.py']):
        subprocess.run([sys.executable, *args], cwd=HERE, check=True)
    import prepare
    subprocess.run(['cmp', '-s', str(HERE / 'WLD.DLL'), str(prepare.DLL)], check=True)
    print('full clean verification: cmp -s exit 0')


if __name__ == '__main__':
    main()
