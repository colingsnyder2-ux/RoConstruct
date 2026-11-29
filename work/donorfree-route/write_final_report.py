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
    ('idfixfinal', 'sweep-idfixfinal-20261128'),
    ('ret8ir6', 'sweep-ret8ir6-20261128'),
]
RUNTIME = ['sweep-max2-20261128', 'sweep-vt-20261128', 'sweep-ir2-20261128',
           'sweep-ir3-20261128', 'sweep-ir3z-20261128', 'sweep-ir4-20261128',
           'sweep-ir4z-20261128', 'sweep-ir5-20261128', 'sweep-ir5z-20261128',
           'sweep-ir6-20261128', 'sweep-callretarget-20261128',
           'sweep-bindingdedup-20261128', 'sweep-bindingworld-20261128',
           'sweep-idfixfinal-20261128', 'sweep-ret8ir6-20261128']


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
              'callretarget', 'bindingdedup', 'bindingworld',
              'idfixfinal', 'ret8ir6')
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
parts.append('- Code-level root cause: a link/alias/vtable binding fault puts a CODE pointer where an OBJECT pointer is expected. `ContactManager::getHit` loads `ecx = [esi+4]` (should be `World*`) and calls `World::update` at `0x00543430`; the faulting dereference is `mov esi,[ecx+0x88]` followed by `mov eax,[esi]` / `mov edx,[eax+4]` / `call edx`. `ecx` is observed as `0x005dd850`, the rebuilt folded `ret 4` stub (`c2 04 00` + int3 padding) shared by 152 symbols including `func_0070bdf0` and `?onAddListener@?$Notifier@VWorld@RBX@@UAssemblyPhysicsOn@2@@RBX@@...`. Dereferencing a code address as a `World` object produces the `World::update +9` fault.')
parts.append('- `World::update` is byte-equivalent to the original (original `0x005e9520`, rebuilt `0x00543430`); the defect is not in the update logic. Three reachable code sites can produce the same fault: rebuilt `0x50f196` (original `0x5a0e36`, AutoRecover thunk loads `World*` from `this+0x2e4` and tail-jumps to update), rebuilt `0x55db28` (original `0x60d6e8`, `ContactManager::getHit` -> the drag path), and rebuilt `0x57e5c0` (original `0x629de0`, `func_00629d60` loads `World*` from `[esp+0x10]`).')
parts.append('- The constructor path is byte-correct and does not introduce the bad pointer: `ContactManager(World*)` at rebuilt `0x55d730` (original `0x60d260`) stores its argument into `[esi+4]`, and its only caller `World::World()` at rebuilt `0x544628` pushes `esi` (the `World` this). The bad value therefore enters through a later data/vtable/relocation binding, which is why the repair must be a binding fix rather than a `World::update` code change.')
parts.append('- Direct evidence that the folded stub is used as an object pointer: the IR6 vtable audit contains 174 slots whose current value is `func_0070bdf0` (`0x005dd850`). Many of their original symbols are pointer-returning virtuals, e.g. `??_7SoundService@Soundscape@RBX@@6B@` slot 7 expected `?getAssembly@MovingNoPhysicsBase@HUMAN@RBX@@UAEPAVAssembly@3@XZ`, `??_7PercentPanel@RBX@@6B@` slot 7 expected `?getTechnique@Renderable@Ogre@@UBEPAVTechnique@2@XZ`, and `??_7CXTPRibbonBar@@6B@` slot 2 expected `?HitTestGroup@CXTPRibbonBar@@UBEPAVCXTPRibbonGroup@@VCPoint@@@Z`. A `ret 4` stub leaves EAX unchanged, so each of these returns the stub address `0x005dd850` to a caller that treats it as an object pointer. This is the same wrong-kind-of-pointer binding class as the `ContactManager+4` drag fault.')
parts.append('- The superseded ret-width theory is discarded: changing the shared ret-4 stub to ret-8 was tried as `bindingrootfix` and regressed the audit (`different_expected=10828`) and failed on open. `renamed/rename.json` now keeps `0070bdf0` and `00458e90` as distinct source identities, and the loader aliases were cleaned first-wins at HEAD, but neither had ever been linked into an exe; the guarded `IDFIX` relink below is the first build to carry both source fixes.')
parts.append('- The three reachable code sites (`0x50f196`, `0x55db28`, `0x57e5c0`) are byte-equivalent to their originals (`0x5a0e36`, `0x60d6e8`, `0x629de0`); no logic change is warranted in `World::update`.')
parts.append('- `bindingworld` applies the 557 conflict-free World subsystem patches (byte check: all 557 new values present in `run/RobloxQTBindingWorld.exe`, none in IR6). Under the frozen folded-identity convention (`python recheck_bindingworld_folded.py`, result in `auto/folded-identity-provenance.json`) IR6 has 557 World / 3265 recorded bad slots and bindingworld has 0 World / 2708 — a reduction of exactly 557. A fresh slot audit against the current split-identity `linkexp/qt.map` is not comparable with the frozen 2876 baseline because the map/pkl inputs drifted; no improvement is claimed from that fresh audit.')
parts.append('- `callretarget` repairs the separate rel32 at rebuilt `0x005fc7c5` (calls `0x005dd850` where the correct provider is `0x0043a120`).')
parts.append('- Alias cleanup is behavior-preserving first-wins deletion across 22 loader alias files; `aliases_override.txt` is untouched and loader-order conflicting rows are now 0 (180 conflicting keys / 560 removable rows before cleanup).')
parts.append('- Rejected `bindingrootfix`: the post-link ret-8 plan regresses the audit to `different_expected=10828` because `linkexp/qt.map` still encodes the old `func_0070bdf0` identity; the source fix requires a regenerated map/relink before it can be proven. The owner also observed it fail on open, so it is not a drag fix.')
parts.append('- Rejected `bindingfull`: the 6437-row full plan has colliding file offsets at folded vtables, so its applier context check fails; no candidate was produced from it.')
parts.append('- Count reconciliation (`python reconcile_binding_counts.py`, result in `auto/binding-count-reconciliation.json`): the whole-client `2876` and the World/Notifier/ContactManager `557 = 503 function-to-wrong-function + 54 data-to-function` are EXACTLY reproducible from `auto/sweep-ir6-20261128/vtable-audit.json` when MSVC mangling is classified correctly (`??_E`/`??_G` are deleting-destructor functions, not data; only `??_7`/`??_8`/`??_R`/`dat_`/`??_C`/`@@6B@`/`@@3` are data/vtable/RTTI). An earlier draft misclassified deleting destructors as data and wrongly called these counts unreproducible; that error is corrected here. The frozen audit stores at most 8 bad slots per table; the full `nbad` total is 6437, which is reported in the same reconciliation file so the count definition is explicit.')
parts.append('- Alias `331` and map `418` are reproduced by `python reconcile_alias_map_counts.py` (receipt `auto/alias-map-count-reconciliation.json`): `331` is the number of distinct conflicting keys in the pre-cleanup HEAD^ union of `aliases_renamed.txt` plus `aliases_override.txt` (HEAD now has 0); `418` is the number of `linkexp/qt.map` addresses carrying a function symbol plus a data/vtable/RTTI symbol under the recorded classifier (384 data+func and 34 data+func+other). `331` is historical and distinct from the unrelated static `direct_different=331`; `418` is a category-mix heuristic, not a count of proven bad bindings or a repair target by itself.')
parts.append('')
parts.append('## Candidate lineage')
parts.append('- `max_safe` (Max2) is the runtime-verified fallback: 33 audited sites plus 302 safe direct-clone retargets.')
parts.append('- `vt` adds two vtable-only gains over Max2 and is runtime-verified.')
parts.append('- `ir2` adds one late masked-equivalent clone retarget over IR.')
parts.append('- `ir5` adds nine call-site retargets from eight groups whose original body is masked-identical at the current and expected candidate addresses, whose callers are masked-identical, and whose normalized transfer targets agree.')
parts.append('- `ir5z` is IR5 plus three zero-call repairs; those sites have no current target body, so whole-runtime evidence was required before acceptance even though the static call count improves.')
parts.append('- `ir6` is IR5Z plus 426 masked-equivalent vtable slot retargets (111 strong, 315 redirect-only) after layout-shift and duplicate-offset filtering; a whole runtime sweep and valid PrintWindow captures were required before acceptance.')
parts.append('- A broader normalized recheck found additional semantic leads, but after requiring masked body equality at both addresses only the eight groups already applied remain safe; 64 groups / 249 sites remain rejected.')
parts.append('- `idfixfinal` is REJECTED: IDFIX plus the 334-patch World/Notifier plan has strong static counters but fails startup, crashes all 25 insert cases, has no scorecard/API parity, and has no valid PrintWindow proof. The nine-slot repair applied to IDFIX (`ret8idfix`) also exits with 0xC0000005, so IDFIX is not a safe base.')
parts.append('- `ret8ir6` is REJECTED. It is the minimal hash-guarded repair of the nine slots whose original target is `func_00458e90` (`ret 8`) but whose IR6 dword is the folded `ret 4` stub `0x005dd850`. The static receipt (`auto/ret8-candidate-static-receipt.json`) proves exactly 27 bytes in nine dwords and byte-exact `World::update`, and isolated Drag/ObjectValue probes pass. The full cumulative insert sweep nevertheless crashes `ObjectValue` with `0xC0000096`, one full gate lost the `remove_clone` milestone, and another crashed the Drag tool with `0xC0000005`. Slots 8 and 9 (Hint/Message `AncestorChanged` notifier vtables) interact to reproduce the insert crash; variants excluding either one still crash Drag on repeat. No PrintWindow proof was captured and no call-context chain from these slots to `ContactManager+4` was proven, so this ABI inference is not accepted as the drag fix.')
parts.append('- No main build was replaced; the evidence/tooling branches were pushed. `ir6` remains the only accepted safe fallback: it has a clean whole runtime sweep and valid real-PrintWindow camera captures. Acceptance requires a new candidate to beat that bar, not merely an isolated probe.')

(H / 'FINAL_EVIDENCE_REPORT.md').write_text('\n'.join(parts) + '\n', encoding='utf-8')
print(H / 'FINAL_EVIDENCE_REPORT.md')
