"""Compare IR6, bindingworld and dragfix under the frozen folded-identity map.

The frozen IR6 audit was produced when func_00458e90 and func_0070bdf0 shared
the rebuilt folded address 0x005dd850.  The current linkexp/qt.map splits those
identities, so a fresh audit reports different totals and is not comparable with
the frozen 2876/557 evidence.  This script models the frozen convention with a
single-symbol map override and runs the SAME slot auditor on each candidate.

Result (2026-11-28): IR6 557 World / 3265 recorded bad slots; bindingworld
0 World / 2708 recorded bad slots; dragfix 0 World / 2717 recorded bad slots.
The World delta is exactly 557.  Dragfix intentionally adds nine non-World
folded-model divergences; those are the nine true ret-8 slots repaired from
0x005dd850 to 0x0044cc10.  This is a code-level identity check, not a real
relink, runtime or camera proof.
"""
import hashlib
import json
import subprocess
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
MAP = H / 'linkexp' / 'qt.map'
OUTMAP = H / 'auto' / 'folded-identity.map'
PROV = H / 'auto' / 'folded-identity-provenance.json'
CANDIDATES = {
    'ir6': ('run/RobloxQTSweepIR6.exe', 'c491568be4cea0f0693d02d335d72eea1996643eb826895d3f2d8938d7602e7c'),
    'bindingworld': ('run/RobloxQTBindingWorld.exe', '7351dc40aed2cb0540b47b7fa2014bdf94a78d1be9f920f16877ad9ad6ea4c43'),
    'dragfix': ('run/RobloxQTDragFix.exe', '06ca83a26c1fd20b30bd37712ec1a9b048739ca1f1b34bf995e9fea8f7485a38'),
}
SYMBOL = 'func_00458e90'
FOLDED = '005dd850'
WORLD_KEYS = ('World', 'Notifier', 'ContactManager')


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    map_hash = sha256(MAP)
    assert map_hash == '69aca4693a6a7f05039db909c68986f6df49e6cbc1e36c988cbf3c5710420cd1', map_hash
    lines = MAP.read_text(encoding='utf-8', errors='replace').splitlines(keepends=True)
    out, changed = [], []
    for lineno, line in enumerate(lines, 1):
        p = line.split()
        if len(p) >= 4 and ':' in p[0] and p[1] == SYMBOL:
            p[2] = FOLDED
            line = ' '.join(p) + ('\n' if line.endswith('\n') else '')
            changed.append(lineno)
        out.append(line)
    assert len(changed) == 1, changed
    OUTMAP.write_text(''.join(out), encoding='utf-8', errors='replace')

    results = {}
    for label, (exe, want_hash) in CANDIDATES.items():
        h = sha256(exe)
        assert h == want_hash, (label, h)
        outjson = H / 'auto' / ('%s-folded-recheck.json' % label)
        log = H / 'auto' / ('%s-folded-recheck.log' % label)
        proc = subprocess.run([sys.executable, 'vtable_audit_candidate.py', exe,
                               str(OUTMAP), str(outjson)], cwd=H,
                              capture_output=True, text=True)
        log.write_text(proc.stdout + proc.stderr, encoding='utf-8')
        assert proc.returncode == 0, (label, proc.stderr[-1000:])
        d = json.loads(outjson.read_text())
        m = d['mismatches']
        world = {n: v for n, v in m.items() if any(k in n for k in WORLD_KEYS)}
        results[label] = {
            'exe_sha256': h,
            'recorded_bad_slots': sum(len(v['bad']) for v in m.values()),
            'full_nbad': sum(v.get('nbad', len(v['bad'])) for v in m.values()),
            'world_slots': sum(len(v['bad']) for v in world.values()),
            'matching_expected': d['slots']['matching_expected'],
        }

    delta = results['ir6']['recorded_bad_slots'] - results['bindingworld']['recorded_bad_slots']
    ret8_divergence = (results['dragfix']['full_nbad'] -
                       results['bindingworld']['full_nbad'])
    prov = {
        'input_map_sha256': map_hash,
        'override_symbol': SYMBOL,
        'override_address': FOLDED,
        'changed_lines': changed,
        'output_map_sha256': sha256(OUTMAP),
        'results': results,
        'world_delta': delta,
        'ret8_slot_divergence': ret8_divergence,
        'limit': 'Identity model of the frozen folded map, not a real relink, runtime or camera proof.',
    }
    PROV.write_text(json.dumps(prov, indent=2), encoding='utf-8')
    print(json.dumps(prov, indent=2))
    assert results['ir6']['world_slots'] == 557, prov
    assert results['bindingworld']['world_slots'] == 0, prov
    assert delta == 557, prov


if __name__ == '__main__':
    main()
