"""Prepare an isolated audit folder for the direct-clone max variant."""
import hashlib
import json
import shutil
from pathlib import Path

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'
S = H / 'auto' / 'sweep-max-20261128'
S.mkdir(parents=True, exist_ok=True)
candidate = H / 'run' / 'RobloxQTSweepMax.exe'
candidate_hash = hashlib.sha256(candidate.read_bytes()).hexdigest()
assert candidate_hash == 'a29214e46cf21070783060c7d00d1495f690fd3d7d341878f231fc35ace1a886'

for name in (
    'original.exe', 'report.json', 'reccmp_precise.json', 'analysis.jsonl',
    'full_audit.py', 'audit_import_calls.py', 'audit_import_data_refs.py',
    'group_direct_calls.py', 'render_dashboard.py', 'vtable-audit.json',
):
    shutil.copy2(A / name, S / name)
shutil.copy2(candidate, S / 'rebuilt.exe')
inputs = json.loads((A / 'inputs.json').read_text())
inputs['rebuilt'] = {'source': str(candidate), 'snapshot': str(S / 'rebuilt.exe'),
                     'sha256': candidate_hash, 'bytes': candidate.stat().st_size}
inputs['original']['snapshot'] = str(S / 'original.exe')
inputs['map']['snapshot'] = str(A / 'map.map')
inputs['registry']['snapshot'] = str(A / 'registry.json')
inputs['rename']['snapshot'] = str(A / 'rename.json')
inputs['functions']['snapshot'] = str(A / 'functions.json')
inputs['analysis']['snapshot'] = str(S / 'analysis.jsonl')
(S / 'inputs.json').write_text(json.dumps(inputs, indent=2), encoding='utf-8')
print(S, candidate_hash)
