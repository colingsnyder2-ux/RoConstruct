"""Prepare an isolated audit folder for the binding-repair World candidate."""
import hashlib
import json
import shutil
from pathlib import Path

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-bindingworld-20261128'
S.mkdir(parents=True, exist_ok=True)
candidate = H / 'run' / 'RobloxQTBindingWorld.exe'
candidate_hash = hashlib.sha256(candidate.read_bytes()).hexdigest()
assert candidate_hash == '7351dc40aed2cb0540b47b7fa2014bdf94a78d1be9f920f16877ad9ad6ea4c43', candidate_hash
for name in ('original.exe', 'report.json', 'reccmp_precise.json', 'analysis.jsonl',
             'full_audit.py', 'audit_import_calls.py', 'audit_import_data_refs.py',
             'group_direct_calls.py', 'render_dashboard.py', 'map.map',
             'registry.json', 'rename.json', 'functions.json'):
    shutil.copy2(A / name, S / name)
shutil.copy2(candidate, S / 'rebuilt.exe')
inputs = json.loads((A / 'inputs.json').read_text())
inputs['rebuilt'] = {'source': str(candidate), 'snapshot': str(S / 'rebuilt.exe'),
                     'sha256': candidate_hash, 'bytes': candidate.stat().st_size}
inputs['original']['snapshot'] = str(S / 'original.exe')
inputs['map']['snapshot'] = str(S / 'map.map')
inputs['registry']['snapshot'] = str(S / 'registry.json')
inputs['rename']['snapshot'] = str(S / 'rename.json')
inputs['functions']['snapshot'] = str(S / 'functions.json')
inputs['analysis']['snapshot'] = str(S / 'analysis.jsonl')
(S / 'inputs.json').write_text(json.dumps(inputs, indent=2), encoding='utf-8')
print(S, candidate_hash)
