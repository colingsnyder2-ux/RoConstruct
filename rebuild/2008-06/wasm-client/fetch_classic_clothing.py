"""Popular classic-era shirts / pants / t-shirts from Roblox's PUBLIC endpoints (no cookie, no API key, no credentials):
  catalog.roblox.com/v1/search/items/details   item names, descriptions, dates, favourites (search by clothing subcategory)
  assetdelivery.roblox.com/v1/asset/?id=N      the clothing .rbxm and its template image (anonymous; stop if it ever answers 401/403)
Classic era only: asset id <= MAX_ID (68.5M, end of 2011), template ids too. Popular first (favourites, then sales sort).
Cache: work/wasm-client/clothing-cache/{candidates.json, items.json, tex/<templateId>}; stage_avatar_assets.py publish reads items.json.
Usage: python fetch_classic_clothing.py [--max-per-kind 150] [--no-download]
"""
import argparse, json, re, sys, time, urllib.error, urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
CACHE = ROOT / 'work/wasm-client/clothing-cache'
MAX_ID = 68_500_000
SUBCAT = {'tshirts': 55, 'shirts': 56, 'pants': 57}   # catalog.roblox.com Category=3 (Clothing) subcategories
WANT = {'tshirts': 'Graphic', 'shirts': 'ShirtTemplate', 'pants': 'PantsTemplate'}
KEYWORDS = ['', 'classic', 'suit', 'jacket', 'hoodie', 'armor', 'jeans', 'tuxedo', 'vest', 'robe', 'camo', 'logo', 'smiley', 'skull', 'flame', 'heart',
            'football', 'sports', 'uniform', 'ninja', 'pirate', 'knight', 'wizard', 'cool', 'awesome', 'bloxxer', 'builderman', 'roblox']
UA = {'User-Agent': 'RoConstruct-avatar-staging'}
AUTH = []   # urls answered 401/403 (not downloadable anonymously)


def http(url, binary=False, tries=5):
    for i in range(tries):
        try:
            with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=30) as r:
                b = r.read()
                return b if binary else b.decode('utf-8', 'replace')
        except urllib.error.HTTPError as e:
            if e.code == 429:
                time.sleep(6 * (i + 1))
                continue
            if e.code in (401, 403):   # this asset is not public: never retried, never worked around (no credentials are used here)
                AUTH.append(url)
            return None
        except Exception:
            time.sleep(2)
    return None


def search(kind, sort, kw, pages, cands):
    cur = ''
    for _ in range(pages):
        u = f'https://catalog.roblox.com/v1/search/items/details?Category=3&Subcategory={SUBCAT[kind]}&SortType={sort}&Limit=30' + \
            (f'&Keyword={kw}' if kw else '') + (f'&cursor={cur}' if cur else '')
        t = http(u)
        d = json.loads(t) if t else None
        if not d:
            return
        for x in d.get('data', []):
            if x.get('itemType', 'Asset') == 'Asset' and x['id'] <= MAX_ID:
                c = cands.setdefault(str(x['id']), {'kind': kind})
                c.update(name=x.get('name', ''), desc=(x.get('description') or '')[:160], created=(x.get('itemCreatedUtc') or '')[:10],
                         fav=max(c.get('fav', 0), x.get('favoriteCount') or 0))
        cur = d.get('nextPageCursor')
        if not cur:
            return
        time.sleep(1.2)


def template_id(kind, xml):
    m = re.search(r'<Content name="%s">\s*<url>[^<]*?(?:id=|assets/)(\d+)' % WANT[kind], xml) or re.search(r'<url>[^<]*?id=(\d+)', xml)
    return m.group(1) if m else None


def is_img(b):
    return b[:4] == b'\x89PNG' or b[:2] == b'\xff\xd8' or b[:3] == b'GIF' or b[:2] == b'BM'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-per-kind', type=int, default=150)
    ap.add_argument('--pages', type=int, default=4)
    ap.add_argument('--no-download', action='store_true')
    ap.add_argument('--skip-search', action='store_true', help='download from the cached candidates.json only')
    a = ap.parse_args()
    (CACHE / 'tex').mkdir(parents=True, exist_ok=True)
    cf, itf = CACHE / 'candidates.json', CACHE / 'items.json'
    cands = json.loads(cf.read_text('utf-8')) if cf.is_file() else {}
    items = json.loads(itf.read_text('utf-8')) if itf.is_file() else {}
    if not a.skip_search:
        for kind in SUBCAT:
            for sort in (1, 2):
                for kw in (KEYWORDS if sort == 2 else ['']):
                    search(kind, sort, kw, a.pages if kw == '' else 2, cands)
                    cf.write_text(json.dumps(cands, indent=1), encoding='utf-8')
            print(kind, sum(1 for c in cands.values() if c['kind'] == kind), 'candidates', flush=True)
    if a.no_download:
        return 0
    for kind in SUBCAT:
        pool = sorted((i for i, c in cands.items() if c['kind'] == kind), key=lambda i: -cands[i].get('fav', 0))[:a.max_per_kind]
        for i in pool:
            if i in items:
                continue
            xml = http(f'https://assetdelivery.roblox.com/v1/asset/?id={i}')
            if len(AUTH) >= 40 and not any(items.values()):
                raise SystemExit('assetdelivery answers 401 for every item: the downloads need authentication; stopping (no credentials are used here)')
            tid = template_id(kind, xml) if xml and '<roblox' in xml else None
            if not tid or int(tid) > MAX_ID:
                items[i] = None
                continue
            f = CACHE / 'tex' / tid
            if not f.is_file():
                b = http(f'https://assetdelivery.roblox.com/v1/asset/?id={tid}', binary=True)
                if b and not is_img(b) and b'<url>' in b:   # an Image/Decal wrapper: follow it once
                    m = re.search(rb'<url>[^<]*?id=(\d+)', b)
                    b = http(f'https://assetdelivery.roblox.com/v1/asset/?id={m.group(1).decode()}', binary=True) if m else None
                if not b or not is_img(b):
                    items[i] = None
                    continue
                f.write_bytes(b)
            items[i] = {'kind': kind, 'tid': tid, **{k: cands[i].get(k) for k in ('name', 'desc', 'created', 'fav')}}
            print(kind, i, tid, cands[i].get('name'), flush=True)
            itf.write_text(json.dumps(items, indent=1), encoding='utf-8')
            time.sleep(0.5)
    itf.write_text(json.dumps(items, indent=1), encoding='utf-8')
    print({k: sum(1 for v in items.values() if v and v['kind'] == k) for k in SUBCAT}, 'not public (401/403, skipped):', len(AUTH))
    return 0


if __name__ == '__main__':
    sys.exit(main())
