"""Real names for avatar catalog items that only have a placeholder ("Shirt 11632822", "Hat 101713052"): asks Roblox's public
asset details API (no credentials) for the name of the asset id in the placeholder and caches it in work/wasm-client/avatar-names.json.
stage_avatar_assets.py publish applies the cache.   python rebuild/2008-06/wasm-client/fetch_avatar_names.py [avatar_catalog.json]"""
import json, re, sys, time, urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / 'work/wasm-client/avatar-names.json'
GENERIC = re.compile(r'^(?:Hat|Shirt|Pants|Face|T-?Shirt|Tshirt|Head) (\d{4,})$')
BAD = {'', 'image', 'mesh', 'hat', 'shirt', 'pants', 'face', 'decal', 'texture', 'untitled', 'shirt graphic'}


def fetch(i):
    req = urllib.request.Request(f'https://economy.roblox.com/v2/assets/{i}/details', headers={'User-Agent': 'RoConstruct'})
    with urllib.request.urlopen(req, timeout=15) as r:
        return json.load(r).get('Name') or ''


def main():
    src = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'work/wasm-client/stable-build/avatar_catalog.json'
    cat = json.loads(src.read_text('utf-8'))
    cache = json.loads(CACHE.read_text('utf-8')) if CACHE.is_file() else {}
    for v in cat.values():
        for x in v if isinstance(v, list) else []:
            m = isinstance(x, dict) and GENERIC.match(x.get('name', ''))
            if m and m.group(1) not in cache:
                try:
                    cache[m.group(1)] = fetch(m.group(1)).strip()
                except Exception as e:
                    print('skip', m.group(1), e)
                    continue
                print(m.group(0), '->', ascii(cache[m.group(1)]))
                time.sleep(0.3)
    CACHE.write_text(json.dumps(cache, indent=1), encoding='utf-8')


def rename(cat):
    """Apply the cache to a catalog dict in place (placeholder names only; generic or empty answers are ignored)."""
    cache = json.loads(CACHE.read_text('utf-8')) if CACHE.is_file() else {}
    for v in cat.values():
        for x in v if isinstance(v, list) else []:
            m = isinstance(x, dict) and GENERIC.match(x.get('name', ''))
            n = m and re.sub(r'(?i)(\.mesh|\s+mesh|\s*(Shirt|Pants)?Template\[\d+\]|\.(png|jpe?g))$', '', cache.get(m.group(1), '')).strip()
            if n and n.lower() not in BAD:
                x['name'] = n[:40]
    return cat


if __name__ == '__main__':
    main()
