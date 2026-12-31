"""Fill <dist>/assets with every asset the staged maps ask for, in a form the 2008 client can read.

Order of sources: the staged file, asset-cache, the local Novetus/ORRH folders, Roblox's anonymous asset delivery (meshes and sounds),
and for pictures that delivery refuses the public preview picture of the same asset (thumbnails API, no account).
Previews are kept apart in work/wasm-client/asset-cache-preview so they are never mistaken for the original file.
usage: python asset_bake.py fetch                 download what is missing into the caches (resumable)
       python asset_bake.py publish [dist]        convert and write <dist>/assets/<id> + index.json; replaced files go to asset-cache-replaced
Needs work/wasm-client/asset-audit/scan.json (asset_audit.py)."""
import collections, io, json, os, re, sys, time, urllib.error, urllib.request
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

import asset_convert
import stage_place_assets

W = Path(__file__).resolve().parents[3] / 'work/wasm-client'
CACHE, PREVIEW, REPLACED = W / 'asset-cache', W / 'asset-cache-preview', W / 'asset-cache-replaced'
SB = (W / 'stable-build/games/uploads/8dfb10ae9bb10bd1/sb_archive_scripts.json', W / 'sb_public_scripts.json')
ID = re.compile(r'(?:id=|shareddata/assets/|rbxassetid://)(\d+)', re.I)
PIC = {'Texture', 'TextureContent', 'TextureId', 'Graphic', 'ShirtTemplate', 'PantsTemplate', 'SkyboxBk', 'SkyboxDn', 'SkyboxFt', 'SkyboxLf', 'SkyboxRt', 'SkyboxUp', 'BaseTextureId', 'OverlayTextureId'}
SOLID = {'MeshId', 'MeshContent', 'SoundId', 'AudioContent', 'LinkedSource'}


def wanted():
    use = collections.defaultdict(set)
    for f, head, ids, props, quoted in json.loads((W / 'asset-audit/scan.json').read_text(encoding='utf-8')):
        for i in ids:
            use[i]
        for p, u, n in props:
            m = ID.search(u)
            if m:
                use[m[1]].add(p)
    for f in SB:   # Script Builder scripts write mesh and picture ids in many ways: any number that names a file we have counts
        for i in set(re.findall(r'(?<![\d.])\d{5,13}(?![\d.])', f.read_text(encoding='utf-8') if f.is_file() else '')):
            if (CACHE / i).is_file():
                use[i]
    return use


def get(url, limit=40 << 20):
    req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0', 'Accept-Encoding': 'identity'})
    with urllib.request.urlopen(req, timeout=20) as r:
        return r.read(limit)


def store(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix('.part')
    tmp.write_bytes(data)
    os.replace(tmp, path)


def picture(data, template, asset_id):
    """A preview as a small file: JPEG when opaque, PNG otherwise; clothing goes back to the template size.
    Until about 2011 Roblox stored pictures at 256 pixels at most, later ones were bigger: a preview is scaled the same way (texture memory on phones)."""
    from PIL import Image
    im = Image.open(io.BytesIO(data)).convert('RGBA')
    if template:
        im = im.resize((585, 559), Image.LANCZOS)
    else:
        side = 256 if int(asset_id) < 40_000_000 else 512
        im.thumbnail((side, side), Image.LANCZOS)
    out = io.BytesIO()
    if im.getchannel('A').getextrema()[0] == 255:
        im.convert('RGB').save(out, 'JPEG', quality=90)
    else:
        im.save(out, 'PNG')
    return out.getvalue()


def fetch(dist):
    use, local = wanted(), stage_place_assets.index_sources()
    miss = [i for i in use if not any((d / i).is_file() for d in (dist / 'assets', CACHE, PREVIEW)) and i not in local]
    solid, pics = [i for i in miss if use[i] & SOLID], [i for i in miss if use[i] & PIC and not use[i] & SOLID]
    refused = W / 'asset-audit/refused.json'
    no = set(json.loads(refused.read_text())) if refused.is_file() else set()
    print(len(miss), 'missing:', len(solid), 'meshes/sounds,', len(pics), 'pictures;', len(no), 'refused before', flush=True)
    count = collections.Counter()

    def one(i):
        for wait in (3, 15, 60):
            try:
                data = get('https://assetdelivery.roblox.com/v1/asset/?id=' + i)
                if data[:2] == b'\x1f\x8b':
                    import gzip
                    data = gzip.decompress(data)
                if data and data.lstrip()[:1] != b'{':
                    store(CACHE / i, data); count['ok'] += 1
                return
            except urllib.error.HTTPError as e:
                if e.code != 429:
                    count[e.code] += 1; no.add(i); return
            except Exception:
                pass
            time.sleep(wait)
        count['gave up'] += 1

    with ThreadPoolExecutor(6) as ex:
        list(ex.map(one, [i for i in solid if i not in no]))
    print('meshes/sounds', dict(count), flush=True); count.clear()

    def save(x):
        i = str(x['targetId'])
        try:
            store(PREVIEW / i, picture(get(x['imageUrl']), bool(use[i] & {'ShirtTemplate', 'PantsTemplate'}), i)); count['ok'] += 1
        except Exception as e:
            count[type(e).__name__] += 1

    todo = [i for i in pics if i not in no]
    for turn in range(3):   # previews still being made ("Pending") are asked for again
        again = []
        with ThreadPoolExecutor(12) as ex:
            for k in range(0, len(todo), 100):
                part = todo[k:k + 100]
                for wait in (5, 20, 60, 120):
                    try:
                        rows = json.loads(get('https://thumbnails.roblox.com/v1/assets?size=700x700&format=Png&assetIds=' + ','.join(part)))['data']; break
                    except Exception:
                        time.sleep(wait); rows = []
                good = [x for x in rows if x['state'] == 'Completed' and x.get('imageUrl')]
                again += [str(x['targetId']) for x in rows if x['state'] in ('Pending', 'TemporarilyUnavailable')]
                for x in rows:
                    if x['state'] not in ('Completed', 'Pending', 'TemporarilyUnavailable'):
                        count[x['state']] += 1; no.add(str(x['targetId']))
                list(ex.map(save, good))
                if k % 2000 == 0:
                    print(turn, k, dict(count), flush=True)
        todo = again
        if not todo:
            break
        time.sleep(20)
    refused.write_text(json.dumps(sorted(no)))
    print('pictures', dict(count), len(todo), 'still pending', flush=True)


def shrink(job):
    path, template = job
    data = path.read_bytes(); small = picture(data, template, path.name)
    if len(small) < len(data):
        store(path, small)
    return len(small) < len(data)


def best(job):
    """(id, bytes or None, changed) for one id."""
    i, paths, depth = job
    for p in paths:
        try:
            data = Path(p).read_bytes(); break
        except OSError:
            pass
    else:
        return i, None, False
    try:
        kind, out = asset_convert.to_2008(data)
    except Exception:
        return i, data, False
    if kind == 'data' and out[:8] == b'version ' and out[:12] != b'version 1.00':
        return i, None, False   # no form the 2008 reader knows (too many faces): the page draws its stand-in
    changed = out is not data or Path(p).parent == PREVIEW
    return i, (out if kind == 'data' else 'id:' + out), changed


def publish(dist):
    use, local = wanted(), stage_place_assets.index_sources()
    where = lambda i: [str(d / i) for d in (dist / 'assets', CACHE)] + ([local[i]] if i in local else []) + [str(PREVIEW / i)]
    count, index = collections.Counter(), json.loads((dist / 'assets/index.json').read_text(encoding='utf-8'))
    have = set(index['resolved'])
    with ProcessPoolExecutor(8) as ex:
        for i, out, changed in ex.map(best, [(i, where(i), 0) for i in use], chunksize=32):
            for _ in range(3):   # a decal that only names its picture
                if not isinstance(out, str):
                    break
                n = out[3:]; _, out, _ = best((n, where(n), 0)); changed = True
            if not isinstance(out, bytes):
                count['missing'] += 1; continue
            at = dist / 'assets' / i
            old = at.read_bytes() if at.is_file() else None
            if old == out:
                count['kept'] += 1
            else:
                if old is not None:
                    if not (REPLACED / i).exists():
                        store(REPLACED / i, old)
                    count['converted'] += 1
                else:
                    count['added'] += 1
                store(at, out)
            have.add(i)
    # The page asks assets/<id> for 'resolved' (cacheable, so the next game can be downloaded ahead) and never asks for 'missing'.
    index['resolved'], index['missing'] = sorted(have), sorted(set(use) - have)
    store(dist / 'assets/index.json', json.dumps(index).encode())
    print(dict(count), len(have), 'ids served')


if __name__ == '__main__':
    d = Path(sys.argv[2]) if len(sys.argv) > 2 else W / 'stable-build'
    {'fetch': fetch, 'publish': publish}[sys.argv[1]](d)
