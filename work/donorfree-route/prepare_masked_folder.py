"""Create an isolated static-audit folder for a masked-rule candidate."""
import hashlib
import json
import shutil
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
EXES = {
    'ir3': 'run/RobloxQTSweepIR3.exe',
    'ir3z': 'run/RobloxQTSweepIR3Z.exe',
}
SITE_COUNTS = {'ir3': 360, 'ir3z': 363}
DESCRIPTIONS = {
    'ir3': '33 audited sites, 302 safe direct clones, 1 late safe clone, 2 safe vtable clone slots, a standalone gdi32!RectVisible import descriptor, one retargeted caller, and 21 accepted masked-equality call retargets.',
    'ir3z': '33 audited sites, 302 safe direct clones, 1 late safe clone, 2 safe vtable clone slots, a standalone gdi32!RectVisible import descriptor, one retargeted caller, 21 accepted masked-equality call retargets, and 3 zero-call repairs.',
}

if len(sys.argv) != 2 or sys.argv[1] not in EXES:
    raise SystemExit('usage: python prepare_masked_folder.py ir3|ir3z')
label = sys.argv[1]
source = H / 'auto' / 'sweep-ir2-20261128'
S = H / 'auto' / ('sweep-' + label + '-20261128')
exe_rel = EXES[label]
exe = H / exe_rel

shutil.copytree(source, S, dirs_exist_ok=True)
shutil.copy2(exe, S / 'rebuilt.exe')

inputs = json.loads((S / 'inputs.json').read_text())
inputs['rebuilt'] = {
    'source': str(exe),
    'snapshot': str(S / 'rebuilt.exe'),
    'sha256': hashlib.sha256(exe.read_bytes()).hexdigest(),
    'bytes': exe.stat().st_size,
}
(S / 'inputs.json').write_text(json.dumps(inputs, indent=2), encoding='utf-8')

render = S / 'render_dashboard.py'
text = render.read_text(encoding='utf-8')
old_text = '("Experimental patches", "339 candidate sites applied in this final copy", "33 audited sites, 302 safe direct clones, 1 late safe clone, 2 safe vtable clone slots, plus a standalone gdi32!RectVisible import descriptor and one retargeted caller. Runtime verification is separate.")'
new_text = '("Experimental patches", "%d candidate sites applied in this copy", "%s Runtime verification is separate.")' % (SITE_COUNTS[label], DESCRIPTIONS[label])
assert old_text in text
render.write_text(text.replace(old_text, new_text), encoding='utf-8')

print('prepared', S)
print('exe', exe, inputs['rebuilt']['sha256'])
