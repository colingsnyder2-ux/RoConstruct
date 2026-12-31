"""Fill work/wasm-client/asset-cache/<id> with every asset id the staged maps reference (and ids inside those assets),
from Roblox asset delivery, using the host's own ROBLOSECURITY (or ROBLOX_API_KEY) environment variable. Run it by
hand in your own shell; serve.py only reads the cache and never uses credentials.

    python rebuild/2008-06/wasm-client/fetch_assets.py [maps_dir]   (searched recursively; .rbxl/.rbxlx/.rbxm/.rbxmx)
    python rebuild/2008-06/wasm-client/fetch_assets.py --place 3435799 2008 "Owner - Title"   (one place into the games list)
    python rebuild/2008-06/wasm-client/fetch_assets.py --avatar     (clothing/hats/faces found in the games; then restage avatar)
    python rebuild/2008-06/wasm-client/fetch_assets.py --refused    (what asset_bake.py could not get without a login; then asset_bake.py publish)
"""
import gzip
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / 'work/wasm-client/asset-cache'
LOCAL = ROOT / 'work/wasm-client/browser-build/assets'      # ids stage_place_assets.py already found locally
IDS = re.compile(rb'(?:asset/?\?(?:version=\d+&(?:amp;)?)?id=|shareddata/assets/|rbxassetid://)(\d+)', re.I)


def ids_in(data):
    return {m.decode() for m in IDS.findall(data)}


def fetch(asset_id, headers):
    req = urllib.request.Request(f'https://assetdelivery.roblox.com/v1/asset/?id={asset_id}')
    for k, v in headers.items():
        req.add_unredirected_header(k, v)   # the login goes to assetdelivery only, not to the file host it redirects to
    with urllib.request.urlopen(req, timeout=30) as r:
        data = r.read()
    return gzip.decompress(data) if data[:2] == b'\x1f\x8b' else data


def main():
    headers = {'User-Agent': 'RoConstruct'}
    if os.name == 'nt':   # saved with SetEnvironmentVariable(..., 'User'): terminals opened earlier don't have it yet
        import winreg
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, 'Environment') as k:
            for name in ('ROBLOSECURITY', 'ROBLOX_API_KEY'):
                if not os.environ.get(name):
                    try:
                        os.environ[name] = winreg.QueryValueEx(k, name)[0]
                    except OSError:
                        pass
    if os.environ.get('ROBLOSECURITY'):
        headers['Cookie'] = '.ROBLOSECURITY=' + os.environ['ROBLOSECURITY']
    if os.environ.get('ROBLOX_API_KEY'):
        headers['x-api-key'] = os.environ['ROBLOX_API_KEY']
    if len(headers) == 1:
        raise SystemExit('Set ROBLOSECURITY or ROBLOX_API_KEY in this shell first.')
    if sys.argv[1:2] == ['--place']:   # --place ID YEAR "Owner - Title": one place file into extra-games/<year>/ (stage_games lists it)
        pid, year, name = sys.argv[2], sys.argv[3], sys.argv[4]
        try:
            data = fetch(pid, headers)
        except urllib.error.HTTPError as e:   # 409/403 on a place: not copyable (only its owner may download it)
            raise SystemExit(f'place {pid}: HTTP {e.code} {e.read()[:300].decode("utf-8", "replace")}')
        out =ROOT / 'work/wasm-client/extra-games' / year / (re.sub(r'[\\/:*?"<>|]', '_', name) + '.rbxl')
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
        print(f'saved {out} ({len(data)} bytes, {"binary" if data[:8] == b"<roblox!" else "xml"})')
        return
    todo = set()
    if sys.argv[1:] == ['--avatar']:   # shirts/pants/t-shirts/hats/faces the games use (stage_avatar_assets.py scan cache)
        cache = json.loads((ROOT / 'work/wasm-client/avatar-place-cache.json').read_text('utf-8'))
        todo = {i for items in cache.values() for it in items for i in it['ids']}
    elif sys.argv[1:] == ['--refused']:
        import asset_bake
        refused = set(json.loads((ROOT / 'work/wasm-client/asset-audit/refused.json').read_text('utf-8')))
        use = asset_bake.wanted()
        todo = {i for i in refused if use[i] & (asset_bake.SOLID | asset_bake.PIC)}
    else:
        maps = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'work/wasm-client/browser-build/maps'
        for f in [p for p in maps.rglob('*') if p.suffix.lower() in ('.rbxl', '.rbxlx', '.rbxm', '.rbxmx')]:
            todo |= ids_in(f.read_bytes())
    CACHE.mkdir(parents=True, exist_ok=True)
    seen, ok, missing = set(), 0, []
    while todo:
        asset_id = todo.pop()
        seen.add(asset_id)
        path = CACHE / asset_id
        if path.is_file() or (LOCAL / asset_id).is_file():
            data = path.read_bytes() if path.is_file() else (LOCAL / asset_id).read_bytes()
        else:
            try:
                for wait in (10, 30, 60, 0):
                    try:
                        data = fetch(asset_id, headers)
                        break
                    except urllib.error.HTTPError as e:
                        if e.code != 429 or not wait:
                            raise
                        time.sleep(wait)
            except (urllib.error.URLError, OSError) as e:
                missing.append((asset_id, getattr(e, 'code', str(e))))
                continue
            path.write_bytes(data)
            ok += 1
            if ok % 100 == 0:
                print(f'{ok} fetched, {len(todo)} to go', flush=True)
            time.sleep(0.1)   # stay well under asset delivery rate limits
        todo |= ids_in(data) - seen   # models/meshes reference further textures, meshes and sounds
    print(f'fetched {ok}, cached total {len(list(CACHE.iterdir()))}, missing {len(missing)}')
    for asset_id, why in missing[:20]:
        print('  missing', asset_id, why)


if __name__ == '__main__':
    main()
