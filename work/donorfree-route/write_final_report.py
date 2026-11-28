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
]
RUNTIME = ['sweep-max2-20261128', 'sweep-vt-20261128', 'sweep-ir2-20261128',
           'sweep-ir3-20261128', 'sweep-ir3z-20261128', 'sweep-ir4-20261128',
           'sweep-ir4z-20261128', 'sweep-ir5-20261128', 'sweep-ir5z-20261128',
           'sweep-ir6-20261128']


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
    labels = ('max2', 'vt', 'ir2', 'ir5', 'ir5z', 'ir6')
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
         'No main build was replaced and nothing was pushed.', '']
parts.append('## Static snapshots')
parts.append('| Label | SHA-256 | direct match | direct different | direct zero | import call same | import data same | vtable match | literal body |')
parts.append('|---|---|---:|---:|---:|---:|---:|---:|---:|')
for label, folder in FOLDERS:
    S = H / 'auto' / folder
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
parts.append('## Candidate lineage')
parts.append('- `max_safe` (Max2) is the runtime-verified fallback: 33 audited sites plus 302 safe direct-clone retargets.')
parts.append('- `vt` adds two vtable-only gains over Max2 and is runtime-verified.')
parts.append('- `ir2` adds one late masked-equivalent clone retarget over IR.')
parts.append('- `ir5` adds nine call-site retargets from eight groups whose original body is masked-identical at the current and expected candidate addresses, whose callers are masked-identical, and whose normalized transfer targets agree.')
parts.append('- `ir5z` is IR5 plus three zero-call repairs; those sites have no current target body, so whole-runtime evidence was required before acceptance even though the static call count improves.')
parts.append('- `ir6` is IR5Z plus 426 masked-equivalent vtable slot retargets (111 strong, 315 redirect-only) after layout-shift and duplicate-offset filtering; a whole runtime sweep and valid PrintWindow captures were required before acceptance.')
parts.append('- A broader normalized recheck found additional semantic leads, but after requiring masked body equality at both addresses only the eight groups already applied remain safe; 64 groups / 249 sites remain rejected.')
parts.append('- No main build was replaced and nothing was pushed; acceptance requires clean whole runtime sweeps and valid PrintWindow camera captures.')

(H / 'FINAL_EVIDENCE_REPORT.md').write_text('\n'.join(parts) + '\n', encoding='utf-8')
print(H / 'FINAL_EVIDENCE_REPORT.md')
