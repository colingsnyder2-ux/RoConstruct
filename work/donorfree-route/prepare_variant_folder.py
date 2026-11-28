"""Clone an isolated audit folder and point it at a new candidate executable.

Usage:
  python prepare_variant_folder.py SOURCE_FOLDER DEST_FOLDER EXE SITE_COUNT DESCRIPTION
"""
import hashlib
import json
import re
import shutil
import sys
from pathlib import Path

H = Path(__file__).resolve().parent
if len(sys.argv) != 6:
    raise SystemExit('usage: prepare_variant_folder.py SOURCE DEST EXE SITE_COUNT DESCRIPTION')
source, dest, exe_rel, site_count, description = sys.argv[1:]
S = H / 'auto' / source
D = H / 'auto' / dest
exe = H / exe_rel
assert S.is_dir(), S
assert exe.is_file(), exe

shutil.copytree(S, D, dirs_exist_ok=True)
shutil.copy2(exe, D / 'rebuilt.exe')

inputs = json.loads((D / 'inputs.json').read_text())
inputs['rebuilt'] = {
    'source': str(exe),
    'snapshot': str(D / 'rebuilt.exe'),
    'sha256': hashlib.sha256(exe.read_bytes()).hexdigest(),
    'bytes': exe.stat().st_size,
}
(D / 'inputs.json').write_text(json.dumps(inputs, indent=2), encoding='utf-8')

render = D / 'render_dashboard.py'
text = render.read_text(encoding='utf-8')
pattern = re.compile(r'^\s*parts\.append\(section\("2\. References",.*$', re.M)
replacement = ('parts.append(section("2. References", [("Direct calls: target candidate matches", '
               'pct(c["direct_match_candidate"], c["direct_total"]), '
               'f"{c[\'direct_different_candidate\']:,} candidate differences; {c[\'direct_unknown\']:,} unknown; inferred identities."), '
               '("Direct target differences: identical candidate bodies", '
               'pct(dg.get(\'same_target_bytes\', 0), dg[\'different\']), '
               '"Both linked target byte spans match. Same bytes do not prove same global state or address-sensitive behavior."), '
               '("Indirect calls", f"{c[\'indirect_unknown\']:,} observed, targets unknown", '
               '"Static scan cannot determine runtime targets."), '
               '("Calls to address zero", c.get("direct_zero", 0), '
               '"Static sites in this snapshot; runtime execution not established."), '
               '("Original imports present", '
               'pct(a[\'imports\'][\'present_in_rebuilt\'], a[\'imports\'][\'original\']), '
               '"Corrected parser limit; presence only, not proof of call use."), '
               '("Import call sites: same target", '
               'pct(ic[\'same_import\'], ic[\'observed_original_import_sites\']), '
               'f"{ic.get(\'different_import\', 0)} candidate mismatches; {ic[\'unpaired\']} unpaired. Matched function identities and offsets inferred."), '
               '("Import data references: same target", '
               'pct(dat[\'same\'], dat[\'observed\']), '
               'f"{dat.get(\'different\', 0)} candidate mismatch; {dat[\'unpaired\']} unpaired. Inferred identities and offsets."), '
               '("Experimental patches", "%s candidate sites applied in this copy", '
               '"%s Runtime verification is separate.")]))' % (site_count, description))
new_text, count = pattern.subn(lambda _: replacement, text)
assert count == 1, count
render.write_text(new_text, encoding='utf-8')

print('prepared', D)
print('exe', exe, inputs['rebuilt']['sha256'])
