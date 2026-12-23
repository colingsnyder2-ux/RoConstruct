"""layout_fold.py OP.json: apply one fold.py merge (prepared text for INTO), delete the merged FROM units, and carry their evidence
entries (sources, compile flags) over to INTO."""
import json, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent; L = HERE.parents[2] / 'rebuild/2008-06/layout'; K = 'rebuild/2008-06/layout/'
op = json.loads(Path(sys.argv[1]).read_text())
ev = json.loads((L / 'evidence.json').read_text(encoding='utf-8')); e = ev.setdefault(K + op['into'], {})
src = lambda x: list(x.get('sources') or ([x['source']] if x.get('source') else []))
have = src(e)
for f in op['from']:
    have += [s for s in src(ev.get(K + f) or {}) if s not in have]
if have:
    e.pop('source', None); e['sources'] = have
e.setdefault('build', {})['flags'] = op['flags']
(L / 'evidence.json').write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')
(L / op['into']).write_bytes(Path(op['text']).read_bytes())
subprocess.run([sys.executable, str(HERE / 'layout_delete.py'), *op['from']], capture_output=True, check=True)
