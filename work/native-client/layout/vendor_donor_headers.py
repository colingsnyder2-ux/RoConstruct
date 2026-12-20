"""vendor_donor_headers.py [--dry]: copy every tools/rbxgs|openrbx header the layout build read (donor-deps.json, from a donor-include
compile) into repo-owned include dirs, so the layout builds with no donor include dir (ROC_LAYOUT_NO_DONOR):
  Roblox headers (App/include, RbxView, RbxViewBase, AppDraw, RenderLib, g3d/include, util) -> rebuild/2008-06/native-headers
  third-party: lua -> layout/libraries/lua (openrbx copy: the one the lua units were built with), RakNet 3.0 ->
  layout/client/network/raknet30/source (rbxgs copy), SDL 1.2.6 -> layout/libraries/sdl/include, FMOD -> layout/libraries/fmod/inc,
  Scintilla -> layout/libraries/scintilla/include, zlib -> layout/libraries/zlib, client/win -> layout/client/win.
An existing destination file is never overwritten (reported). Object identity is checked afterwards by the srcgate compile."""
import json, os, re, shutil, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
NH, L = 'rebuild/2008-06/native-headers/', 'rebuild/2008-06/layout/'
MAP = [(r'client/app/include/(.*)', NH), (r'client/rbxview(?:base)?/(.*)', NH), (r'client/rendering/(?:appdraw|renderlib|g3d)/include/(.*)', NH),
       (r'util/(decomp\.h)', NH), (r'client/app/lua-5\.1\.1/src/(.*)', L + 'libraries/lua/'),
       (r'client/network/raknet30/source/(.*)', L + 'client/network/raknet30/source/'), (r'client/rendering/sdl-1\.2\.6/include/(.*)', L + 'libraries/sdl/include/'),
       (r'client/fmod/api/inc/(.*)', L + 'libraries/fmod/inc/'), (r'3rdparty/scintilla/include/(.*)', L + 'libraries/scintilla/include/'),
       (r'client/rendering/g3d/zlib/(.*)', L + 'libraries/zlib/'), (r'client/win/(.*\.h)', L + 'client/win/')]
PREFER = {'lua-5.1.1': 'openrbx', 'raknet30': 'rbxgs'}


def real(p):   # actual on-disk case of a case-folded donor path
    cur = ROOT / 'tools'
    for part in p.split('/'):
        hit = [n for n in os.listdir(cur) if n.lower() == part.lower()] if cur.is_dir() else []
        if not hit:
            return None
        cur = cur / hit[0]
    return cur


def main(dry):
    files = json.load(open(ROOT / 'work/native-client/layout/donor-deps.json'))['files']
    pick = {}
    for f in files:
        m = re.match(r'(?i)(rbxgs|openrbx)/(.*)', f)
        rest = re.sub(r'/[^/]+/\.\./', '/', m[2]).lower()
        if 'boost_1_34_1' in rest or not rest.endswith(('.h', '.hpp')):
            continue
        pref = next((v for k, v in PREFER.items() if k in rest), 'rbxgs')
        if rest not in pick or m[1].lower() == pref:
            pick[rest] = m[1].lower() + '/' + m[2]
    done, skip, unmapped = 0, [], []
    for rest, src in sorted(pick.items()):
        dst = next((d + re.match(p, rest)[1] for p, d in MAP if re.match(p, rest)), None)
        s = real(src)
        if not dst or not s:
            unmapped.append(src); continue
        rel = rest[len(rest) - len(dst.split('/')[-1]):]      # keep donor case for the tail
        tail = s.as_posix()[-len(re.match(next(p for p, d in MAP if re.match(p, rest)), rest)[1]):]
        d = ROOT / (dst[:len(dst) - len(tail)] + tail)
        hit = [x for x in (d.parent.iterdir() if d.parent.is_dir() else []) if x.name.lower() == d.name.lower()]
        if hit:
            skip.append(d.relative_to(ROOT).as_posix()); continue
        done += 1
        if not dry:
            d.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(s, d)
    print('copied', done, 'skipped(existing)', len(skip), 'unmapped', unmapped)
    for x in skip:
        print('  exists', x)


if __name__ == '__main__':
    main('--dry' in sys.argv)
