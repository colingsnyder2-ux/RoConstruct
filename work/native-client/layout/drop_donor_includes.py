"""drop_donor_includes.py snapshot|apply|verify : remove donor include dirs (tools/rbxgs, tools/openrbx) from layout unit flags.

  snapshot  copy the current srcgate compile-layout objects to out/one-build/srcgate/donor-baseline (before any edit)
  apply     strip /I...rbxgs... and /I...openrbx... from evidence.json build.flags and from a first-line `// native-flags:` of every
            layout .cpp; writes the edited unit list to donor-drop.json
  verify    (after `srcgate.py TAG --compile`) compare each edited unit's new object with its baseline object by tu_signature;
            a unit whose object differs or failed is restored to its old flags. Report: donor-drop.json
A unit only keeps the new flags when its object is identical, so the link is unchanged by construction.
"""
import json, re, shutil, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import coff_compare as cc  # noqa: E402

LAYOUT = ROOT / 'rebuild/2008-06/layout'
EV = LAYOUT / 'evidence.json'
OBJ = ROOT / 'out/one-build/srcgate/compile-layout/obj'
BASE = ROOT / 'out/one-build/srcgate/donor-baseline'
STATE = HERE / 'donor-drop.json'
DONOR = re.compile(r'\s*/I\S*(?:tools[\\/]rbxgs|tools[\\/]openrbx)\S*', re.I)


def objname(rel):
    return re.sub(r'[^\w.]', '_', rel) + '.obj'


def load_ev():
    return json.loads(EV.read_text(encoding='utf-8'))


def save_ev(ev):
    EV.write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')   # the exporter's format: indent 1, ASCII, CRLF, no final newline


def units():
    ev = load_ev()
    for p in sorted(LAYOUT.rglob('*')):
        if p.suffix.lower() not in ('.cpp', '.c'):
            continue
        rel = p.relative_to(LAYOUT).as_posix()
        key = 'rebuild/2008-06/layout/' + rel
        first = p.read_text(encoding='latin-1').split('\n', 1)[0]
        evf = ((ev.get(key) or {}).get('build') or {}).get('flags') or ''
        if DONOR.search(evf) or (first.startswith('// native-flags:') and DONOR.search(first)):
            yield rel, key, p, evf, first


def main(cmd):
    if cmd == 'snapshot':
        if BASE.exists():
            shutil.rmtree(BASE)
        shutil.copytree(OBJ, BASE)
        print('baseline', len(list(BASE.glob('*.obj'))), 'objects')
    elif cmd == 'apply':
        ev, rows = load_ev(), []
        for rel, key, p, evf, first in list(units()):
            row = {'rel': rel, 'key': key, 'old_ev': evf, 'old_first': first if first.startswith('// native-flags:') else None}
            if DONOR.search(evf):
                ev[key]['build']['flags'] = re.sub(r'\s+', ' ', DONOR.sub('', evf)).strip()
            if row['old_first'] and DONOR.search(first):
                raw = p.read_bytes().decode('latin-1')
                new_first = re.sub(r'[ \t]+', ' ', DONOR.sub('', first.rstrip('\r'))).rstrip() + ('\r' if first.endswith('\r') else '')
                p.write_bytes((new_first + raw[len(first):]).encode('latin-1'))
            rows.append(row)
        save_ev(ev)
        STATE.write_text(json.dumps({'edited': rows}, indent=1))
        print('edited', len(rows), 'units')
    elif cmd == 'verify':
        st = json.loads(STATE.read_text())
        ev, kept, reverted = load_ev(), [], []
        for row in st['edited']:
            n = objname(row['rel'])
            a, b = BASE / n, OBJ / n
            same = a.exists() and b.exists() and cc.tu_signature(cc.parse(a)) == cc.tu_signature(cc.parse(b))
            if same:
                kept.append(row['rel'])
                continue
            reverted.append(row['rel'])
            if row['old_ev']:
                ev[row['key']]['build']['flags'] = row['old_ev']
            if row['old_first']:
                p = LAYOUT / row['rel']
                raw = p.read_bytes().decode('latin-1')
                p.write_bytes((row['old_first'] + raw[len(raw.split('\n', 1)[0]):]).encode('latin-1'))
        save_ev(ev)
        st.update(kept=kept, reverted=reverted)
        STATE.write_text(json.dumps(st, indent=1))
        print('kept', len(kept), 'reverted', len(reverted))


if __name__ == '__main__':
    main(sys.argv[1])
