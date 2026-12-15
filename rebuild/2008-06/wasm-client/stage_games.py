"""Stage the uncopylocked games library (work/wasm-client/maplib-src/repo/<year>/*.rbxl[x]) into <dist>/games/<year>/
and write <dist>/games.json: [{year,author,title,file,bytes,format,supported,thumb}]. Binary ('<roblox!') places are listed
but not staged (the 2008 engine reads XML only). The source dir is untrusted data: files are only read/copied."""
import json, os, re, shutil, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SRC = ROOT / 'work/wasm-client/maplib-src/repo'
CLASSIC = ROOT / 'work/wasm-client/classic-src/repo'   # github.com/Roblox/Old-Open-Source-Levels -> the "Classic" tab
THUMBS = ROOT / 'work/wasm-client/games-thumbs'   # render_game_thumbs.cjs cache: <games/...rbxl path>.png (the repo ships no thumbnails)


def safe(s):
    return re.sub(r'[^A-Za-z0-9._()\'!&,+-]+', '_', s).strip(' .') or 'x'   # no spaces: plain static servers need no URL decoding


# Repo naming patterns (775 files): "Owner - Title" 752, "Owner -[Title]" 1, "Owner's Title" 1 (Totti's Domino Rally); the rest
# ("(2007-2008) arena", "Has-Science-Gone-Too-Far", "Travelers Tale", "builderman Martian Invasion", ...) carry no reliable owner.
PATTERNS = [re.compile(r'^(.+?) - (.+)$'), re.compile(r'^(\S+) -\[(.+)\]$'), re.compile(r"^(Totti)'s (Domino Rally)$")]


def split_name(stem):
    for rx in PATTERNS:
        m = rx.match(stem)
        if m:
            return m.group(1).strip(), m.group(2).strip()
    return '', stem.strip()


EXTRA = ROOT / 'work/wasm-client/extra-games'
CONVERTED = ROOT / 'work/wasm-client/games-converted'          # convert_binary_games.py output (binary -> 2008 XML)
CONVERT_REPORT = ROOT / 'work/wasm-client/games-convert-report.json'
HIDDEN = ROOT / 'work/wasm-client/games-hidden.json'           # {rel: reason}: load-test failures (sweep); permanently unlisted
HIDDEN_REPORT = ROOT / 'work/wasm-client/games-hidden-report.json'


MAX_BYTES = 100 << 20   # places whose (converted) XML is bigger do not fit the browser's memory/load budget


def webp(src, dst):
    if dst.is_file() and dst.stat().st_mtime >= src.stat().st_mtime:
        return
    from PIL import Image
    dst.parent.mkdir(parents=True, exist_ok=True)
    Image.open(src).save(dst, 'WEBP', quality=80)


def link(src, dst):
    dst.parent.mkdir(parents=True, exist_ok=True)
    if dst.is_file() and dst.stat().st_size == src.stat().st_size:
        return
    dst.unlink(missing_ok=True)
    try:
        os.link(src, dst)   # same drive: no second copy of multi-GB XML
    except OSError:
        shutil.copyfile(src, dst)


UNKNOWN_YEAR = re.compile(r'^\(?(\d{4})(?:-\d{4})?(?:[ _]maybe)?\)?[ _]+(.*)$')


def unknown_name(stem):
    """Unknown/ files name their era and owners loosely: "(2007-2008)_kyuubi325_-_winter_castle",
    "(2008-2009)_andy725_f1dude_(possible_owners)_-_red_vs_blue". -> (year tab or 'Unknown', owners, title); the tab is
    the earliest year of the range (the place existed by then)."""
    m = UNKNOWN_YEAR.match(stem)
    year, rest = (m.group(1), m.group(2)) if m else ('Unknown', stem)
    rest = rest.replace('_', ' ').strip()
    if rest.endswith(' -'):
        rest += ' Untitled'
    owner, title = split_name(rest)
    owner = re.sub(r'\((?:maybe|possible owners?)\)', '', owner, flags=re.I)
    owner = ', '.join(n for n in re.split(r'[\s,]+', owner) if n)   # Roblox names have no spaces: each word is one owner
    return year, owner, title


# Newest asset id (approx.) published by the start of each year: places with no year in their name or folder go in the tab of
# the newest asset they reference (the place can be no older). ponytail: coarse table, refine if a tab looks wrong.
ASSET_YEAR = [(2007, 0), (2008, 1_500_000), (2009, 7_000_000), (2010, 20_000_000), (2011, 37_000_000), (2012, 60_000_000),
              (2013, 100_000_000), (2014, 140_000_000), (2015, 190_000_000), (2016, 250_000_000), (2017, 330_000_000)]


def asset_year(f):
    newest = max((int(x) for x in re.findall(rb'id=(\d+)', f.read_bytes())), default=0)
    return str(max(y for y, first in ASSET_YEAR if newest >= first))


def entries(src=SRC):
    """Yield (tab, category, owner, title, rel, source path) for every place: library <year>/ files, then the Classic repo."""
    for ydir in sorted(p for p in src.iterdir() if p.is_dir() and not p.name.startswith('.')):
        for f in sorted(ydir.rglob('*')):
            if f.suffix.lower() in ('.rbxl', '.rbxlx') and f.is_file():
                owner, title = split_name(f.stem)
                tab = ydir.name
                if tab == 'Unknown':   # file path (thumbnail/visit key) stays games/Unknown/...; only the tab and names change
                    tab, owner, title = unknown_name(f.stem)
                if tab in ('Unknown', 'Unreleased'):   # no year tab for these: date them by their assets
                    tab = asset_year(f)
                yield tab, '', owner, title, f'games/{safe(ydir.name)}/{safe(f.stem)}.rbxl', f
    if EXTRA.is_dir():   # places fetched by hand (fetch_assets.py --place ID YEAR "Owner - Title"): <year>/<Owner - Title>.rbxl
        for f in sorted(EXTRA.glob('*/*.rbxl')):
            owner, title = split_name(f.stem)
            if not owner or re.fullmatch(r'(19|20)\d\d[EML]?', owner):   # Novetus names its era packs "2007M - Title": no real creator
                owner = 'Unknown'
            # Novetus maps (extract_novetus_maps.py): undated folders (Dev, Novetus Exclusives) are dated by their assets
            yield f.parent.name if f.parent.name.isdigit() else asset_year(f), '', owner, title, f'games/{safe(f.parent.name)}/{safe(f.stem)}.rbxl', f
    # The Classic tab (CLASSIC) was removed by the owner on 2026-12-08.


def stage(dist, src=SRC):
    dist = Path(dist)
    out, hidden = [], {}
    conv = json.loads(CONVERT_REPORT.read_text()) if CONVERT_REPORT.is_file() else {}
    skip = json.loads(HIDDEN.read_text()) if HIDDEN.is_file() else {}
    for tab, cat, owner, title, rel, f in entries(src):
            with open(f, 'rb') as fh:
                binary = fh.read(8).startswith(b'<roblox!')
            if rel in skip:
                hidden[rel] = skip[rel]
                continue
            if binary:
                c = conv.get(rel)
                if not c or not c['ok'] or not (CONVERTED / rel).is_file():
                    hidden[rel] = (c or {}).get('reason') or 'not converted (run convert_binary_games.py)'
                    continue
                size = (CONVERTED / rel).stat().st_size
            else:
                size = f.stat().st_size
            if size > MAX_BYTES:
                hidden[rel] = f'too large for the wasm client ({size >> 20} MB XML > {MAX_BYTES >> 20} MB)'
                continue
            link(CONVERTED / rel if binary else f, dist / rel)
            thumb = None
            cached = THUMBS / (rel + '.png')
            if cached.is_file():   # served as WebP: ~9 KB instead of a ~120 KB PNG per tile
                thumb = 'games/thumbs/' + rel[len('games/'):] + '.webp'
                webp(cached, dist / thumb)
                large = cached.with_suffix('.lg.png')
                if large.is_file():
                    webp(large, dist / (thumb[:-5] + '.lg.webp'))
            out.append({'year': tab, 'category': cat, 'owner': owner, 'title': title, 'file': rel, 'bytes': size,
                        'format': 'binary-converted' if binary else 'xml', 'supported': True, 'thumb': thumb})
    # One place per name (owner, 2026-12-08): titles that match ignoring case/spaces/punctuation keep a single entry,
    # preferring a named creator, then XML over converted binary, then the earliest year, then the bigger file.
    def rank(x):
        anon = x['owner'] in ('', 'Unknown', 'Rise of the Killbots')
        return (anon, x['format'] != 'xml', x['year'] if x['year'].isdigit() else '9999', -x['bytes'])
    best = {}
    for x in out:
        k = re.sub(r'[^a-z0-9]', '', x['title'].lower())
        if k not in best or rank(x) < rank(best[k]):
            best[k] = x
    for x in out:
        b = best[re.sub(r'[^a-z0-9]', '', x['title'].lower())]
        if b is not x:
            hidden[x['file']] = 'duplicate name of ' + b['file']
    out = [x for x in out if best[re.sub(r'[^a-z0-9]', '', x['title'].lower())] is x]
    keep = {dist / x['file'] for x in out} | {dist / x['thumb'] for x in out if x['thumb']} | {dist / (x['thumb'][:-5] + '.lg.webp') for x in out if x['thumb']}
    for stale in (dist / 'games').rglob('*'):   # hidden / renamed places and old thumbnails (hardlinks: the cache stays)
        if stale.is_file() and stale not in keep and stale.relative_to(dist / 'games').parts[:2] not in (('uploads',), ('thumbs', 'uploads')) and stale.relative_to(dist / 'games').parts[:1] != ('uploads',):   # never user uploads
            stale.unlink()
    (dist / 'games.json').write_text(json.dumps(out, indent=1), encoding='utf-8')
    HIDDEN_REPORT.write_text(json.dumps(hidden, indent=1), encoding='utf-8')
    return out


if __name__ == '__main__':
    g = stage(sys.argv[1])
    print(f'games: {len(g)} listed ({sum(x["format"] != "xml" for x in g)} converted from binary), hidden report: {HIDDEN_REPORT}')
