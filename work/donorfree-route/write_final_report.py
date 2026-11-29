"""Build a consolidated static/runtime evidence report for the frozen audit snapshots."""
import json
import re
from pathlib import Path

H = Path(__file__).resolve().parent
FOLDERS = [
    ('baseline', 'linked-audit-20261128'),
    ('sweep', 'sweep-20261128'),
    ('max_safe', 'sweep-max2-20261128'),
    ('vt', 'sweep-vt-20261128'),
    ('ir', 'sweep-ir-20261128'),
    ('ir2', 'sweep-ir2-20261128'),
    ('ir3', 'sweep-ir3-20261128'),
    ('ir3z', 'sweep-ir3z-20261128'),
    ('ir4', 'sweep-ir4-20261128'),
    ('ir4z', 'sweep-ir4z-20261128'),
    ('ir5', 'sweep-ir5-20261128'),
    ('ir5z', 'sweep-ir5z-20261128'),
    ('ir6', 'sweep-ir6-20261128'),
    ('callretarget', 'sweep-callretarget-20261128'),
    ('bindingdedup', 'sweep-bindingdedup-20261128'),
    ('bindingworld', 'sweep-bindingworld-20261128'),
    ('bindingrootfix', 'sweep-bindingrootfix-20261128'),
]
RUNTIME = ['sweep-max2-20261128', 'sweep-vt-20261128', 'sweep-ir2-20261128',
           'sweep-ir3-20261128', 'sweep-ir3z-20261128', 'sweep-ir4-20261128',
           'sweep-ir4z-20261128', 'sweep-ir5-20261128', 'sweep-ir5z-20261128',
           'sweep-ir6-20261128', 'sweep-callretarget-20261128',
           'sweep-bindingdedup-20261128', 'sweep-bindingworld-20261128']


def read_text(path):
    data = path.read_bytes()
    for encoding in ('utf-8-sig', 'utf-16', 'utf-8'):
        try:
            return data.decode(encoding)
        except UnicodeDecodeError:
            continue
    return data.decode('utf-8', errors='replace')


def load(p):
    return json.loads(read_text(p))


def tail(path, n=12):
    if not path.exists():
        return ['(missing)']
    return read_text(path).splitlines()[-n:]


literal_path = H / 'literal-body-stats.json'
literal = load(literal_path) if literal_path.exists() else None


def literal_text(label):
    if not literal or label not in literal.get('folders', {}):
        return '-'
    d = literal['folders'][label]
    return '%d/%d' % (d['literal_functions'], d['mapped_functions'])


def camera_summary():
    out = []
    from PIL import Image, ImageChops, ImageStat
    labels = ('max2', 'vt', 'ir2', 'ir5', 'ir5z', 'ir6',
              'callretarget', 'bindingdedup', 'bindingworld')
    for phase in ('gui', 'run'):
        base_path = H / 'auto' / ('camera_%s_pw_orig.png' % phase)
        if not base_path.exists():
            out.append('- %s: original PrintWindow capture missing' % phase)
            continue
        base = Image.open(base_path).convert('RGB')
        for label in labels:
            p = H / 'auto' / ('camera_%s_pw_%s.png' % (phase, label))
            if not p.exists():
                continue
            im = Image.open(p).convert('RGB')
            if im.size != base.size:
                out.append('- %s/%s: size mismatch %s vs %s' % (phase, label, im.size, base.size))
                continue
            view = im.crop((im.width // 4, im.height // 3, 3 * im.width // 4, 5 * im.height // 6))
            stddev = sum(ImageStat.Stat(view).stddev) / 3
            d = ImageChops.difference(base, im)
            pixels = list(d.getdata())
            out.append('- %s/%s vs orig: %d/%d pixels changed, mean %.3f, viewport stddev %.1f%s' % (
                phase, label, sum(any(px) for px in pixels), len(pixels),
                sum(ImageStat.Stat(d).mean) / 3, stddev,
                '' if stddev >= 5 else ' INVALID: low detail/black capture'))
    return out or ['- no PrintWindow camera captures present']


def runtime_summary(S):
    out = {}
    if not (S / 'scorecard.log').exists():
        return {'status': 'not runtime-verified'}
    p = S / 'featladder.json'
    if p.exists():
        rows = load(p)['rows']
        out['featladder'] = '%d/%d' % (sum(r['ok'] == 'ok' for r in rows), len(rows))
    p = S / 'insertsweep.json'
    if p.exists():
        d = load(p)
        out['insertsweep'] = 'ours %d/%d, broken=%s' % (
            sum(v == 'ok' for v in d['ours'].values()),
            sum(v == 'ok' for v in d['orig'].values()), d.get('bad'))
    p = S / 'propsweep.json'
    if p.exists():
        d = load(p)
        out['propsweep'] = '%d cases, %d crashes' % (d['cases'], len(d['crash']))
    sweep = None
    for name in ('sweep_report.json', 'sweep-cases.json'):
        if (S / name).exists():
            sweep = load(S / name)
            break
    if sweep is not None:
        ok = sum(v['result'] == 'ok' for v in sweep.values())
        out['milestone_cases'] = '%d/%d' % (ok, len(sweep))
    p = S / 'scorecard.log'
    if p.exists():
        m = re.search(r'LEGACY SCORECARD: (\d+/\d+)', read_text(p))
        if m:
            out['scorecard'] = m.group(1)
        k = re.search(r'keyboard shortcut survival\s+:\s+(\d+/\d+)', read_text(p))
        if k:
            out['keybinds'] = k.group(1) + (' (foreground unavailable)' if k.group(1).startswith('0/') else '')
    for name in ('api_parity_scorecard.json', 'api-parity.json'):
        p = S / name
        if p.exists():
            d = load(p)
            c = d.get('counts', {})
            out['api_parity'] = '%d pass / %d fail / %d original-failed / complete=%s / %d batches' % (
                c.get('pass', 0), c.get('fail', 0), c.get('original_failed', 0),
                d.get('complete'), len(d.get('batches', [])))
            break
    return out


parts = ['# Client byte-exactness evidence', '',
         'Static percentages use different denominators and inferred identities; there is no overall literal byte-exact percentage.',
         'Runtime survival does not prove behavior. Keyboard shortcuts were not exercised when the client could not take foreground.',
         'The five API parity failures (`stringvalue_default`, `weld_part0`, `weld_part1`, `weld_c0`, `weld_c1`) are identical in the untouched baseline and all audited candidates; they are pre-existing, not new candidate mismatches.',
         'No main build was replaced; the evidence/tooling branches were pushed.',
         'Mew\'s 22 listed native files are present byte-for-byte from his integration branch, but they are uncommitted and not linked/runtime-proven; they were not silently folded into an accepted candidate.',
         'The donor-free relink path has an opt-in, hash-guarded post-link stage that reapplies the accepted PE deltas after relink; the source/alias-level port remains in progress.', '']
parts.append('## Static snapshots')
parts.append('| Label | SHA-256 | direct match | direct different | direct zero | import call same | import data same | vtable match | literal body |')
parts.append('|---|---|---:|---:|---:|---:|---:|---:|---:|')
for label, folder in FOLDERS:
    S = H / 'auto' / folder
    if not (S / 'full-audit.json').exists():
        parts.append('| %s | (static-only: full audit not generated) | - | - | - | - | - | - | - |' % label)
        continue
    fa = load(S / 'full-audit.json')
    dc = fa['direct_calls']['counts']
    ic = load(S / 'import-call-audit.json')['counts']
    da = load(S / 'import-data-reference-audit.json')['counts']
    vt = load(S / 'vtable-audit.json')['slots']
    sha = fa['inputs']['rebuilt']['sha256']
    parts.append('| %s | `%s` | %s | %s | %s | %s | %s | %s | %s |' % (
        label, sha, dc['direct_match_candidate'], dc['direct_different_candidate'],
        dc.get('direct_zero', 0), ic['same_import'], da['same'], vt['matching_expected'],
        literal_text(label)))
parts.append('')
parts.append('## Runtime sweeps')
parts.append('| Snapshot | Results |')
parts.append('|---|---|')
for folder in RUNTIME:
    S = H / 'auto' / folder
    summary = runtime_summary(S)
    if summary:
        parts.append('| %s | %s |' % (folder, '; '.join('%s=%s' % kv for kv in summary.items())))
parts.append('')
parts.append('## Camera controls (PrintWindow only)')
parts.extend(camera_summary())
parts.append('')
parts.append('## Audit caveats')
parts.append('- No overall byte-exact percentage is established.')
parts.append('- Normalized function matches are not literal byte matches; the separate literal-body column counts exact bytes at inferred linked addresses.')
parts.append('- Direct/import/vtable identities are inferred from the map and can be wrong.')
parts.append('- Zero-call and masked-handler repairs require runtime evidence before acceptance.')
parts.append('- Static audits do not launch the client; runtime sweeps do not prove every code path.')
parts.append('')
parts.append('## World / Notifier binding fault (2026-11-28)')
parts.append('- Code-level root cause: original `0x0070bdf0` is `ret 8` (`c2 08 00`) while rebuilt `0x005dd850` is `ret 4` (`c2 04 00`). Eight World Notifier vtable slots inherited the ret-4 folded stub where the caller supplies two arguments, so the stack is not balanced at the virtual listener call.')
parts.append('- Source fix: `renamed/rename.json` now maps original `0070bdf0` to the already-correct ret-8 provider `func_00458e90` (rebuilt `0x0044cc10`), splitting the identity instead of changing the 152-symbol shared ret-4 stub.')
parts.append('- `0070bdf0` is not stored into `ContactManager+4`, `World+0x88`, or `World+0x84`; those constructor/caller paths are byte-equivalent to the original. The defect is the vtable slot ABI mismatch plus a distinct direct-call retarget, not a code pointer assigned to an object field.')
parts.append('- The three reachable code sites (`0x50f196`, `0x55db28`, `0x57e5c0`) are byte-equivalent to their originals (`0x5a0e36`, `0x60d6e8`, `0x629de0`); no logic change is warranted in `World::update`.')
parts.append('- `bindingworld` applies the 557 conflict-free World subsystem patches (byte check: all 557 new values present in `run/RobloxQTBindingWorld.exe`, none in IR6). Under the frozen folded-identity convention (`python recheck_bindingworld_folded.py`, result in `auto/folded-identity-provenance.json`) IR6 has 557 World / 3265 recorded bad slots and bindingworld has 0 World / 2708 — a reduction of exactly 557. A fresh slot audit against the current split-identity `linkexp/qt.map` is not comparable with the frozen 2876 baseline because the map/pkl inputs drifted; no improvement is claimed from that fresh audit.')
parts.append('- `callretarget` repairs the separate rel32 at rebuilt `0x005fc7c5` (calls `0x005dd850` where the correct provider is `0x0043a120`).')
parts.append('- Alias cleanup is behavior-preserving first-wins deletion across 22 loader alias files; `aliases_override.txt` is untouched and loader-order conflicting rows are now 0 (180 conflicting keys / 560 removable rows before cleanup).')
parts.append('- Rejected `bindingrootfix`: the post-link ret-8 plan regresses the audit to `different_expected=10828` because `linkexp/qt.map` still encodes the old `func_0070bdf0` identity; the source fix requires a regenerated map/relink before it can be proven.')
parts.append('- Rejected `bindingfull`: the 6437-row full plan has colliding file offsets at folded vtables, so its applier context check fails; no candidate was produced from it.')
parts.append('- Count reconciliation (`python reconcile_binding_counts.py`, result in `auto/binding-count-reconciliation.json`): the whole-client `2876` and the World/Notifier/ContactManager `557 = 503 function-to-wrong-function + 54 data-to-function` are EXACTLY reproducible from `auto/sweep-ir6-20261128/vtable-audit.json` when MSVC mangling is classified correctly (`??_E`/`??_G` are deleting-destructor functions, not data; only `??_7`/`??_8`/`??_R`/`dat_`/`??_C`/`@@6B@`/`@@3` are data/vtable/RTTI). An earlier draft misclassified deleting destructors as data and wrongly called these counts unreproducible; that error is corrected here. The frozen audit stores at most 8 bad slots per table; the full `nbad` total is 6437, which is reported in the same reconciliation file so the count definition is explicit.')
parts.append('- Alias `331` and map `418` are not reproduced by the current frozen artifacts: the loader-order cleanup plan accounts for 180 conflicting-key rows and 380 duplicate-same-target rows (560 deletions total), while the map has 1338 broad or 3 strict function-vs-data-address overlaps. No count is invented; `reconcile_binding_counts.py` records the exact provenance for the three that are proven.')
parts.append('')
parts.append('## Candidate lineage')
parts.append('- `max_safe` (Max2) is the runtime-verified fallback: 33 audited sites plus 302 safe direct-clone retargets.')
parts.append('- `vt` adds two vtable-only gains over Max2 and is runtime-verified.')
parts.append('- `ir2` adds one late masked-equivalent clone retarget over IR.')
parts.append('- `ir5` adds nine call-site retargets from eight groups whose original body is masked-identical at the current and expected candidate addresses, whose callers are masked-identical, and whose normalized transfer targets agree.')
parts.append('- `ir5z` is IR5 plus three zero-call repairs; those sites have no current target body, so whole-runtime evidence was required before acceptance even though the static call count improves.')
parts.append('- `ir6` is IR5Z plus 426 masked-equivalent vtable slot retargets (111 strong, 315 redirect-only) after layout-shift and duplicate-offset filtering; a whole runtime sweep and valid PrintWindow captures were required before acceptance.')
parts.append('- A broader normalized recheck found additional semantic leads, but after requiring masked body equality at both addresses only the eight groups already applied remain safe; 64 groups / 249 sites remain rejected.')
parts.append('- No main build was replaced; the evidence/tooling branches were pushed. Acceptance requires clean whole runtime sweeps and valid PrintWindow camera captures.')

(H / 'FINAL_EVIDENCE_REPORT.md').write_text('\n'.join(parts) + '\n', encoding='utf-8')
print(H / 'FINAL_EVIDENCE_REPORT.md')
