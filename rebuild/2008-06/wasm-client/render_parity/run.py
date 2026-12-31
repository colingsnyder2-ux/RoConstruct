"""Render-parity runner.  python run.py TAG [--mode 4] [--only a,b] [--skip-orig] [--skip-wasm] [--url URL]
Reference PNGs (original client) are cached in work/render-parity/ref-mode<N>/ and reused; wasm shots go to runs/<TAG>/wasm and
diffs to runs/<TAG>/diff.  Re-run with a new TAG after each renderer change; --skip-orig reuses the cached reference."""
import json, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[3]; WORK = ROOT / 'work/render-parity'
sys.path.insert(0, str(HERE)); import scenes

def main():
    a = sys.argv[1:]; tag = a.pop(0); mode = 4; only = None; so = sw = False; url = 'http://localhost:8795'; settle = '2'
    while a:
        k = a.pop(0)
        if k == '--mode': mode = int(a.pop(0))
        elif k == '--only': only = a.pop(0).split(',')
        elif k == '--skip-orig': so = True
        elif k == '--skip-wasm': sw = True
        elif k == '--url': url = a.pop(0)
        elif k == '--settle': settle = a.pop(0)
    names = only or list(scenes.SCENES); ref = WORK / f'ref-mode{mode}'; run = WORK / 'runs' / tag
    run.mkdir(parents=True, exist_ok=True)
    (run / 'scenes.json').write_text(json.dumps(scenes.SCENES))
    if not so:
        need = [n for n in names if not (ref / f'{n}.png').is_file()]
        if need: subprocess.run([sys.executable, str(HERE / 'orig_capture.py'), str(ref), '--mode', str(mode)] + need, check=True)
    if not sw:
        subprocess.run(['node', str(HERE / 'wasm_capture.cjs'), str(run / 'scenes.json'), str(run / 'wasm'), '--url', url, '--settle', settle] + names, check=True)
    subprocess.run([sys.executable, str(HERE / 'diff.py'), str(ref), str(run / 'wasm'), str(run / 'diff')] + names, check=True)

if __name__ == '__main__': main()
