"""Fast render-parity run: ONE live session per scene group in each client (timer-driven scene switching), then diff.
python run_live.py TAG [--mode 4] [--only a,b] [--skip-orig] [--skip-wasm] [--url U] [--T 1.5]
Reference: work/render-parity/live-ref-mode<N>/ (cached with --skip-orig).  Both clients run the identical master Lua, so scene history matches."""
import json, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[3]; WORK = ROOT / 'work/render-parity'
sys.path.insert(0, str(HERE)); import scenes
a = sys.argv[1:]; tag = a.pop(0); mode = 4; only = None; so = sw = False; url = 'http://localhost:8795'; T = 1.5
while a:
    k = a.pop(0)
    if k == '--mode': mode = int(a.pop(0))
    elif k == '--only': only = a.pop(0).split(',')
    elif k == '--skip-orig': so = True
    elif k == '--skip-wasm': sw = True
    elif k == '--url': url = a.pop(0)
    elif k == '--T': T = float(a.pop(0))
ms = scenes.masters(only, T); names = [n for m in ms.values() for n in m['names']]
ref = WORK / f'live-ref-mode{mode}'; run = WORK / 'runs' / tag; run.mkdir(parents=True, exist_ok=True)
(run / 'masters.json').write_text(json.dumps(ms))
procs = []
if not so: procs.append(subprocess.Popen([sys.executable, str(HERE / 'orig_live.py'), str(ref), '--mode', str(mode), '--T', str(T)] + (['--only', ','.join(only)] if only else [])))
# original needs the desktop foreground; wasm is headless, so they can overlap safely
if not sw: subprocess.run(['node', str(HERE / 'wasm_live.cjs'), str(run / 'masters.json'), str(run / 'wasm'), '--url', url], check=True)
for p in procs: p.wait()
subprocess.run([sys.executable, str(HERE / 'diff.py'), str(ref), str(run / 'wasm'), str(run / 'diff')] + names, check=True)
