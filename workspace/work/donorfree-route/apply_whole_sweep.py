"""Create a non-leased whole-sweep candidate from the frozen audit test copies.

The audit folder already contains three verified experimental patch steps:
  23 import-call sites, 9 direct-handler sites, 1 tokenizer data reference.
This script does not edit leased shared inputs.  It only copies the final test
executable to a fresh run path and records an exact manifest.
"""
import hashlib
import json
from pathlib import Path

H = Path(__file__).resolve().parent
A = H / 'auto' / 'linked-audit-20261128'


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


baseline = H / 'run' / 'RobloxQT.exe'
source = A / 'tokenizer-fixed-test.exe'
target = H / 'run' / 'RobloxQTSweep.exe'
manifests = {
    'import': A / 'import-fix-manifest.json',
    'batch': A / 'batch-fix-manifest.json',
    'tokenizer': A / 'tokenizer-fix-manifest.json',
}
data = {name: json.loads(path.read_text()) for name, path in manifests.items()}
expected = {
    'baseline': '2f52de7b6f9e3e13d3237b40f7d94257a90eab2f16b5da55f2b139d0809e3fa4',
    'after_import': data['import']['output_sha256'],
    'after_batch': data['batch']['output_sha256'],
    'final': data['tokenizer']['output_sha256'],
}
actual = {
    'baseline': sha256(baseline),
    'after_import': sha256(A / 'import-fixed-test.exe'),
    'after_batch': sha256(A / 'batch-fixed-test.exe'),
    'final': sha256(source),
}
assert actual == expected, (actual, expected)
target.write_bytes(source.read_bytes())
assert sha256(target) == actual['final']
manifest = {
    'name': 'whole-sweep-20261128',
    'target': str(target),
    'baseline_sha256': actual['baseline'],
    'candidate_sha256': actual['final'],
    'chain': [
        {'step': 'import_calls', 'patched': data['import']['patched'],
         'skipped': data['import']['skipped'], 'sha256': actual['after_import']},
        {'step': 'direct_handlers', 'patched': data['batch']['handler_sites'],
         'sha256': actual['after_batch']},
        {'step': 'tokenizer_data_ref', 'patched': data['tokenizer']['patched'],
         'sha256': actual['final']},
    ],
    'total_patched_sites': 33,
    'warning': 'Static candidate sites inherited from the frozen audit. Runtime and feature verification is separate.',
}
out = H / 'auto' / 'sweep-candidate-manifest.json'
out.write_text(json.dumps(manifest, indent=2), encoding='utf-8')
print(json.dumps(manifest, indent=2))
