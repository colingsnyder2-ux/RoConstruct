"""Prepare the isolated static audit folder for the minimal IR6 ret-8 repair."""
import hashlib
import json
import shutil
from pathlib import Path

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-ret8ir6-20261128'
EXE = H / 'run' / 'RobloxQTRet8IR6.exe'
MAP = H / 'linkexp' / 'qt.map'


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


S.mkdir(parents=True, exist_ok=True)
for name in (
    'original.exe', 'analysis.jsonl', 'registry.json', 'rename.json',
    'functions.json', 'audit.py', 'full_audit.py', 'audit_import_calls.py',
    'audit_import_data_refs.py', 'group_direct_calls.py', 'render_dashboard.py',
):
    shutil.copy2(A / name, S / name)
shutil.copy2(MAP, S / 'map.map')
shutil.copy2(EXE, S / 'rebuilt.exe')

inputs = json.loads((A / 'inputs.json').read_text())
inputs['rebuilt'] = {
    'source': str(EXE), 'snapshot': str(S / 'rebuilt.exe'),
    'sha256': sha(EXE), 'bytes': EXE.stat().st_size,
}
inputs['map'] = {
    'source': str(MAP), 'snapshot': str(S / 'map.map'),
    'sha256': sha(MAP), 'bytes': MAP.stat().st_size,
}
for key, name in (('original', 'original.exe'), ('registry', 'registry.json'),
                  ('rename', 'rename.json'), ('functions', 'functions.json'),
                  ('analysis', 'analysis.jsonl')):
    inputs[key]['snapshot'] = str(S / name)
(S / 'inputs.json').write_text(json.dumps(inputs, indent=2), encoding='utf-8')

precise = Path(__file__).with_name('audit_reccmp_precise.py')
text = precise.read_text(encoding='utf-8')
old = "(H / 'auto/linked-audit-20261128/reccmp_precise.json').write_text"
new = "(Path(r'%s') / 'reccmp_precise.json').write_text" % S
assert text.count(old) == 1
(H / 'audit_reccmp_precise_ret8.py').write_text(text.replace(old, new), encoding='utf-8')
print(S, inputs['rebuilt']['sha256'], inputs['map']['sha256'])
