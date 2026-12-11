"""Stage the place assets (meshes, textures, sounds, sky, decals) that the browser client fetches on demand.

Maps name assets as http://www.roblox.com/asset/?id=N or rbxasset://../../../shareddata/assets/N. The browser client has
no network access to roblox.com, so index.html fetches assets/<N> next to itself for every id its place mentions and
writes it to /shareddata/assets/<N>; BrowserPlatformCompat.cpp maps asset?id=N to that path.
Source: local Novetus / OnlyRetroRobloxHere installs (files named by bare asset id, first root wins). Never downloads.
Also <dist>/scripts/N.lua for every linked script (rbxasset://../../../shareddata/scripts/N.lua) a map mentions, from
Novetus shareddata/scripts; the client fetches them on demand (BrowserPlatformCompat.cpp rbx_fetch_asset).
Output: <dist>/assets/<id> for every id a staged map mentions, plus <dist>/assets/index.json (id list, resolved/missing).
Usage: python stage_place_assets.py <dist-dir>      (called by build_browser_client.py; also runnable on a copied build)
"""
import json
import os
import re
import shutil
import sys
from pathlib import Path

JUNK = Path(os.environ.get('PLACE_ASSET_ROOT', 'C:/Users/colin/OneDrive/Documents/roblox junk'))
ROOTS = [JUNK / 'novetus-windows-beta/data/shareddata', JUNK / 'novetus-windows-beta/data/assets',
         JUNK / 'OnlyRetroRobloxHere-v1.2.0.1/data/assets', JUNK / 'OnlyRetroRobloxHere-v1.2.0.1/data/sets']
SKIP_DIRS = {'scripts', 'thumbnails', 'thumbnails2', 'charcustom'}   # scripts/charcustom are preloaded separately
REF = re.compile(rb'(?:asset/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata/assets/|rbxassetid://)(\d+)', re.I)


def index_sources():
    found = {}
    for root in ROOTS:
        for d, dirs, files in os.walk(root):
            dirs[:] = [x for x in dirs if x.lower() not in SKIP_DIRS]
            for f in files:
                stem = f.split('.')[0]
                if stem.isdigit() and stem not in found:
                    found[stem] = os.path.join(d, f)
    return found


SCRIPT_REF = re.compile(rb'shareddata/scripts/(\d+)\.lua', re.I)


def place_files(dist):
    # listed maps (maps.json) + every staged game (games/<year>/*.rbxl); stale unlisted maps/ files are ignored
    listed = [dist / m['file'] for m in json.loads((dist / 'maps.json').read_text(encoding='utf-8'))] if (dist / 'maps.json').is_file() else []
    return listed + sorted((dist / 'games').rglob('*.rbxl'))


def main(dist):
    dist = Path(dist)
    ids = set()
    for m in place_files(dist):
        ids.update(x.decode() for x in REF.findall(m.read_bytes()))
    src = index_sources()
    out = dist / 'assets'
    if out.exists():
        shutil.rmtree(out)
    out.mkdir()
    ok = sorted(i for i in ids if i in src)
    for i in ok:
        shutil.copyfile(src[i], out / i)
    missing = sorted(ids - set(ok))
    (out / 'index.json').write_text(json.dumps({'resolved': ok, 'missing': missing}), encoding='utf-8')
    scripts = set()
    for m in place_files(dist):
        scripts.update(x.decode() for x in SCRIPT_REF.findall(m.read_bytes()))
    sdir = dist / 'scripts'
    if sdir.exists():
        shutil.rmtree(sdir)
    sdir.mkdir()
    have = [i for i in sorted(scripts) if (JUNK / f'novetus-windows-beta/data/shareddata/scripts/{i}.lua').is_file()]
    for i in have:
        shutil.copyfile(JUNK / f'novetus-windows-beta/data/shareddata/scripts/{i}.lua', sdir / f'{i}.lua')
    print(f'linked scripts: {len(have)} of {len(scripts)} staged')
    print(f'place assets: {len(ok)} of {len(ids)} ids staged ({len(missing)} missing) -> {out}')


if __name__ == '__main__':
    main(sys.argv[1])
