"""rewrite_donor_flags.py [--dry]: layout unit flags (evidence.json build.flags and a pinned `// native-flags:` line) without donor dirs.
An openrbx /I dir kept its place ahead of native-headers, so it becomes its vendored copy at the same place ({headers}/../layout/...);
a tools/rbxgs /I dir was always moved after every native dir, where the vendored copies now sit, so it is dropped.
Same mapping as native_check_runner's ROC_LAYOUT_NO_DONOR path (which then has nothing left to map)."""
import json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
LAYOUT = ROOT / 'rebuild/2008-06/layout'
EV = LAYOUT / 'evidence.json'
INPLACE = [(r'openrbx[\\/]Client[\\/]Network[\\/]raknet30[\\/]Source', 'libraries/raknet30-2008/Source'),
           (r'openrbx[\\/]Client[\\/]App[\\/]lua-5\.1\.1[\\/]src', 'libraries/lua'), (r'openrbx[\\/]Client[\\/]fmod[\\/]api[\\/]inc', 'libraries/fmod/inc'),
           (r'openrbx[\\/]Client[\\/]win$', 'libraries/scintilla'), (r'openrbx[\\/]3rdparty[\\/]scintilla[\\/]include', 'libraries/scintilla/include')]
DONOR = re.compile(r'(?i)tools[\\/](rbxgs|openrbx)')


def rewrite(flags):
    out = []
    for f in flags.split():
        if f.startswith('/I') and DONOR.search(f):
            hit = next((d for p, d in INPLACE if re.search('(?i)' + p, f)), None)
            if hit:
                out.append('/I{headers}/../layout/' + hit)
            continue
        out.append(f)
    return ' '.join(out)


def main(dry):
    ev = json.loads(EV.read_text(encoding='utf-8'))
    n = m = 0
    for k, v in ev.items():
        b = (v or {}).get('build') or {}
        if b.get('flags') and DONOR.search(b['flags']):
            b['flags'] = rewrite(b['flags']); n += 1
    for p in LAYOUT.rglob('*'):
        if p.suffix.lower() not in ('.cpp', '.c'):
            continue
        raw = p.read_bytes().decode('latin-1')
        mm = re.search(r'^// native-flags: (.*?)(\r?)$', raw, re.M)
        if mm and DONOR.search(mm[1]):
            m += 1
            if not dry:
                p.write_bytes((raw[:mm.start(1)] + rewrite(mm[1]) + raw[mm.end(1):]).encode('latin-1'))
    if not dry:
        EV.write_text(json.dumps(ev, indent=1), encoding='utf-8', newline='\r\n')
    print('evidence flags', n, 'native-flags lines', m)


if __name__ == '__main__':
    main('--dry' in sys.argv)
