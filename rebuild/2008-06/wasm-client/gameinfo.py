"""Descriptions and badges for library games, from Roblox's documented public APIs.

Offline:  python gameinfo.py fetch [data_dir]   (throttled, resumable) -> <data>/gameinfo/{gameinfo.json, icons/<badge id>.png}
Server:   serve.py calls info(data, file) / icon(data, path); it only reads that cache and never contacts Roblox.
A game is matched only when certain: one game of the creator (current or past username, or a group they own) with the
same name (punctuation/emoji and [tags] aside), from an account that existed by the game's year; or a place id (classic
catalog.md, or written in the place file) whose name and creator also agree. `python gameinfo.py test` checks the matching rules."""
import collections
import json
import re
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
DESC_MAX, BADGE_MAX, BADGE_DESC_MAX = 1000, 50, 300
_cache = {}   # path -> (mtime_ns, data)


# ---- server side (read only) ----
def _load(data):
    p = Path(data) / 'gameinfo' / 'gameinfo.json'
    try:
        m = p.stat().st_mtime_ns
        if _cache.get(p, (None,))[0] != m:
            _cache[p] = (m, json.loads(p.read_text(encoding='utf-8')))
        return _cache[p][1]
    except (OSError, ValueError):
        return {}


def info(data, game):
    g = _load(data).get(game)
    if not g:
        return {}
    return {'description': g['description'], 'source': f'https://www.roblox.com/games/{int(g["placeId"])}',
            'badges': [{'name': b['name'], 'description': b['description'],
                        'icon': f'/badge-icon/{int(b["id"])}.png' if b['icon'] else ''} for b in g['badges']]}


_miss_icons = set()   # badge ids whose icon failed/404'd this run: never re-query Roblox per page load


def icon(data, path):
    """'/badge-icon/<digits>.png' -> PNG bytes or None (fetches & caches missing icons on demand)."""
    m = re.fullmatch(r'/badge-icon/(\d{1,20})\.png', path)
    if not m:
        return None
    bid = m[1]
    p = Path(data) / 'gameinfo' / 'icons' / f'{bid}.png'
    try:
        return p.read_bytes()
    except OSError:
        pass
    if bid in _miss_icons:
        return None
    try:
        r = urllib.request.urlopen(urllib.request.Request(
            f'https://thumbnails.roblox.com/v1/badges/icons?badgeIds={bid}&size=150x150&format=Png',
            headers={'User-Agent': 'gameinfo-cache'}), timeout=10)
        rows = json.loads(r.read(65536)).get('data') or []
        url = next((t.get('imageUrl', '') for t in rows if t.get('state') == 'Completed'), '')
        if re.match(r'https://[a-z0-9]+\.rbxcdn\.com/', url):
            png = urllib.request.urlopen(urllib.request.Request(url, headers={'User-Agent': 'gameinfo-cache'}), timeout=10).read(300_000)
            if png.startswith(b'\x89PNG'):
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_bytes(png)
                return png
    except (OSError, ValueError):
        pass
    _miss_icons.add(bid)
    return None


def earned(data, uid):
    """{game: [{id, name, icon}]} this uid was awarded (mp_server.cjs appends <data>/badge-awards.jsonl)."""
    # ponytail: reads the whole log per request; index by uid when it grows past a few MB
    try:
        lines = (Path(data) / 'badge-awards.jsonl').read_text(encoding='utf-8').splitlines()
    except OSError:
        return {}
    out, seen, cache = {}, set(), _load(data)
    for line in lines:
        try:
            a = json.loads(line)
            if a['uid'] != uid.lower() or (a['game'], a['badge']) in seen:
                continue
            seen.add((a['game'], a['badge']))
            b = next((b for b in cache.get(a['game'], {}).get('badges', []) if b['id'] == a['badge']), None)
            if b:
                out.setdefault(a['game'], []).append({'id': int(b['id']), 'name': b['name'],
                                                      'icon': f'/badge-icon/{int(b["id"])}.png' if b['icon'] else ''})
        except (ValueError, KeyError, TypeError):
            continue
    return out


# ---- matching ----
def key(s):
    return ' '.join((s or '').split()).casefold()


def clean(s, cap):
    s = re.sub(r'[\x00-\x09\x0b-\x1f\x7f\ud800-\udfff‪-‮⁦-⁩]', '', (s or '').replace('\r\n', '\n')).strip()
    return '' if s == '[ Content Deleted ]' else s[:cap]


def by_name(title, listing):
    """The creator's one public experience with exactly this name, else None (two of the same name: not certain)."""
    hits = [x for x in listing if key(x['name']) == key(title)]
    return hits[0] if len(hits) == 1 else None


def loose(s):
    return ''.join(c for c in (s or '').casefold() if c.isalnum())


def same_name(title, name):
    """Equal but for punctuation/emoji, or a [tag] / digit-free (tag) the creator added later. Digits always count."""
    a = loose(title)
    return len(a) >= 4 and a in (loose(name), loose(re.sub(r'\[[^\]]*\]|\([^)\d]*\)', ' ', name or '')))


def one_game(title, listing):
    """by_name, else the only loosely equal name among the creator's games."""
    hits = [x for x in listing if key(x['name']) == key(title)] or [x for x in listing if same_name(title, x['name'])]
    return hits[0] if len({x['id'] for x in hits}) == 1 else None


def owner_names(owner):
    """'Nexus Development ( TheNexusAvenger)' / 'a, b' -> the Roblox names it may hold. Placeholders give none."""
    parts = [owner] + re.findall(r'\(([^)]*)\)', owner) + re.split(r',|&| and |\(', owner)
    return list(dict.fromkeys(p.strip() for p in parts if re.fullmatch(r'[\w. ]{3,20}', p.strip())
                              and key(p) not in ('unknown', 'rise of the killbots', 'dev', 'maybe')))


def file_place_ids(path):
    """Place ids a place file mentions (teleports, links): only candidates, each is verified against name and creator."""
    try:
        b = path.read_bytes()
    except OSError:
        return []
    return sorted({int(next(filter(None, m))) for m in re.findall(
        rb'(?i)(?:-place\?id=|/games/|placeid\s*(?:=|==|~=|&amp;id=)\s*)(\d{4,12})', b)})[:20]


def catalog_ids(md):
    """[(author, name, place id)] from the classic repo's catalog.md table."""
    rows = re.findall(r'<td>([^<]*)</td>\s*<td><a href="https?://www\.roblox\.com/[^"]*\?id=(\d+)">([^<]+)</a>', md)
    return [(a.strip(), n.strip(), int(i)) for a, i, n in rows]


# ---- offline fetch ----
HOSTS = ('https://users.roblox.com/v1/', 'https://groups.roblox.com/v1/', 'https://games.roblox.com/', 'https://apis.roblox.com/universes/v1/',
         'https://badges.roblox.com/v1/', 'https://thumbnails.roblox.com/v1/')


def http(url, body=None, raw=False):
    """GET/POST a fixed Roblox host (icons: *.rbxcdn.com only). One request per 0.7 s, backs off on 429."""
    assert url.startswith(HOSTS) or (raw and re.match(r'https://[a-z0-9]+\.rbxcdn\.com/', url)), url
    req = urllib.request.Request(url, json.dumps(body).encode() if body else None,
                                 {'User-Agent': 'gameinfo-cache', 'Content-Type': 'application/json'})
    for attempt in range(8):
        time.sleep(0.7)
        try:
            with urllib.request.urlopen(req, timeout=30) as r:
                out = r.read(2_000_000)
            return out if raw else json.loads(out)
        except urllib.error.HTTPError as e:
            if e.code in (400, 403, 404):
                return None
            wait = int(e.headers.get('Retry-After') or 0) or 10 * (attempt + 1)
        except (OSError, ValueError):
            wait = 5 * (attempt + 1)
        time.sleep(min(wait, 60))
    raise SystemExit('giving up (rate limit?): run again to resume: ' + url)


def pages(url, limit=10):
    out, cursor = [], ''
    for _ in range(limit):
        r = http(url + (f'&cursor={cursor}' if cursor else ''))
        if not r:
            return out, True
        out += r['data']
        cursor = r.get('nextPageCursor')
        if not cursor:
            return out, True
    return out, False


def fetch(data):
    out = Path(data) / 'gameinfo'
    (out / 'icons').mkdir(parents=True, exist_ok=True)
    raw_file = out / 'raw.json'
    raw = json.loads(raw_file.read_text(encoding='utf-8')) if raw_file.is_file() else {}
    users, lists, badges = raw.setdefault('users', {}), raw.setdefault('lists', {}), raw.setdefault('badges', {})

    def save():
        raw_file.write_text(json.dumps(raw), encoding='utf-8')

    library = json.loads((ROOT / 'work/wasm-client/stable-build/games.json').read_text(encoding='utf-8'))
    matches = {}   # file -> (universe id, place id, description, how)

    md = ROOT / 'work/wasm-client/classic-src/repo/catalog.md'
    for author, name, place in catalog_ids(md.read_text(encoding='utf-8')) if md.is_file() else []:
        u = http(f'https://apis.roblox.com/universes/v1/places/{place}/universe')
        d = u and u.get('universeId') and http(f'https://games.roblox.com/v1/games?universeIds={int(u["universeId"])}')
        d = d['data'][0] if d and d['data'] else None
        for g in library:
            creators = {key(author)} | ({key(d['creator']['name'])} if d else set())
            if d and d['rootPlaceId'] == place and key(g['owner']) in creators and key(g['title']) in (key(name), key(d['name'])):
                matches[g['file']] = (d['id'], place, d.get('description'), 'catalog place id')

    # Creator names. The usernames endpoint also answers for past usernames (then x['name'] is the current one).
    names = {g['file']: owner_names(g['owner']) for g in library}
    todo = sorted({o for g in library for o in names[g['file']] if not users.get(key(o)) and key(o) not in raw.setdefault('asked', [])})
    for i in range(0, len(todo), 100):
        r = http('https://users.roblox.com/v1/usernames/users', {'usernames': todo[i:i + 100], 'excludeBannedUsers': False})
        for x in r['data']:
            users[key(x['requestedUsername'])] = x['id']
        raw['asked'] += [key(o) for o in todo[i:i + 100]]
        save()
    born, groups, glists = raw.setdefault('born', {}), raw.setdefault('groups', {}), raw.setdefault('glists', {})

    def game_list(cache, ident, url):
        if ident not in cache:
            rows, complete = pages(url, 20)
            cache[ident] = [{'id': x['id'], 'name': x['name'], 'place': x['rootPlace']['id'], 'description': x.get('description')}
                            for x in rows if x.get('rootPlace')] if complete else []   # a partial list cannot prove the name is unique
            save()
        return cache[ident]

    def account(uid):
        """(creation year, ids of groups this account owns)."""
        u = str(uid)
        if u not in born:
            born[u] = int((http(f'https://users.roblox.com/v1/users/{int(uid)}') or {}).get('created', '9999')[:4])
        if u not in groups:
            r = http(f'https://groups.roblox.com/v1/users/{int(uid)}/groups/roles') or {}
            groups[u] = [x['group']['id'] for x in r.get('data', []) if x['role']['rank'] == 255]
            save()
        return born[u], groups[u]

    wanted = sorted({users[key(o)] for v in names.values() for o in v if users.get(key(o))})
    print(f'{len(wanted)} creator accounts', flush=True)
    for n, g in enumerate(library, 1):
        year = int(g['year']) if str(g['year']).isdigit() else 9999
        ids = {users[key(o)] for o in names[g['file']] if users.get(key(o))}
        hits = {}
        for uid in sorted(ids):
            made, owned = account(uid)
            if made > year + 1:
                matches.pop(g['file'], None)   # a later account with the old name cannot be the author
                continue
            own = game_list(lists, str(uid), f'https://games.roblox.com/v2/users/{int(uid)}/games?accessFilter=Public&limit=50&sortOrder=Asc')
            pool = list(own)
            for gid in owned:
                pool += game_list(glists, str(gid), f'https://games.roblox.com/v2/groups/{int(gid)}/gamesV2?accessFilter=2&limit=50&sortOrder=Asc')
            hit = one_game(g['title'], own) or (None if any(same_name(g['title'], x['name']) for x in own) else one_game(g['title'], pool))
            if hit:
                how = 'name and creator' if key(hit['name']) == key(g['title']) else 'loose name and creator'
                hits[hit['id']] = (hit['id'], hit['place'], hit['description'], how + ('' if hit in own else ' group'))
        if len(hits) == 1 and g['file'] not in matches:
            matches[g['file']] = next(iter(hits.values()))
        if n % 100 == 0:
            print(f'library {n}/{len(library)}, matched {len(matches)}', flush=True)

    # Place ids written in the files of still unmatched games: attach only when name AND creator of that place agree.
    infile = raw.setdefault('places', {})
    for g in library:
        owners = {key(o) for o in names[g['file']]}
        ids = {users[o] for o in owners if users.get(o)}
        if g['file'] in matches or not owners:
            continue
        year = int(g['year']) if str(g['year']).isdigit() else 9999
        for place in file_place_ids(ROOT / 'work/wasm-client/stable-build' / g['file']):
            if str(place) not in infile:
                u = http(f'https://apis.roblox.com/universes/v1/places/{place}/universe')
                d = u and u.get('universeId') and http(f'https://games.roblox.com/v1/games?universeIds={int(u["universeId"])}')
                infile[str(place)] = d['data'][0] if d and d['data'] else None
                save()
            d = infile[str(place)]
            c = d and d['creator']
            if (c and d['rootPlaceId'] == place and same_name(g['title'], d['name']) and c['type'] == 'User'
                    and (c['id'] in ids or key(c['name']) in owners) and account(c['id'])[0] <= year + 1):
                matches[g['file']] = (d['id'], place, d.get('description'), 'file place id')
                break

    result, done = {}, 0
    for f, (universe, place, desc, how) in matches.items():
        k = str(int(universe))
        if k not in badges:
            rows, _ = pages(f'https://badges.roblox.com/v1/universes/{k}/badges?limit=100&sortOrder=Asc', 1)
            badges[k] = [{'id': b['id'], 'name': b['name'], 'description': b.get('description')} for b in rows[:BADGE_MAX]]
            save()
        need = [int(b['id']) for b in badges[k] if not (out / 'icons' / f'{int(b["id"])}.png').is_file()]
        if need:
            r = http('https://thumbnails.roblox.com/v1/badges/icons?badgeIds=' + ','.join(map(str, need)) + '&size=150x150&format=Png')
            for t in (r or {}).get('data', []):
                if t.get('state') == 'Completed' and str(t.get('imageUrl', '')).startswith('https://'):
                    png = http(t['imageUrl'], raw=True)
                    if png and png.startswith(b'\x89PNG') and len(png) < 300_000:
                        (out / 'icons' / f'{int(t["targetId"])}.png').write_bytes(png)
        result[f] = {'placeId': place, 'universeId': universe, 'how': how, 'description': clean(desc, DESC_MAX),
                     'badges': [{'id': b['id'], 'name': clean(b['name'], 100), 'description': clean(b['description'], BADGE_DESC_MAX),
                                 'icon': (out / 'icons' / f'{int(b["id"])}.png').is_file()} for b in badges[k]]}
        done += 1
        if done % 25 == 0:
            print(f'badges {done}/{len(matches)}', flush=True)
            (out / 'gameinfo.json').write_text(json.dumps(result, indent=1), encoding='utf-8')
    (out / 'gameinfo.json').write_text(json.dumps(result, indent=1), encoding='utf-8')
    print(f'library {len(library)}, matched {len(result)} {dict(collections.Counter(x["how"] for x in result.values()))}, '
          f'descriptions {sum(bool(x["description"]) for x in result.values())}, '
          f'badge games {sum(bool(x["badges"]) for x in result.values())}, badges {sum(len(x["badges"]) for x in result.values())}')


def test():
    rows = [{'name': 'Crossroads'}, {'name': 'Twin'}, {'name': 'twin '}]
    assert by_name('crossroads ', rows) is rows[0]
    assert by_name('Twin', rows) is None and by_name('Cross', rows) is None
    assert clean('[ Content Deleted ]', 9) == '' and clean('a\x00\r\nb' + 'c' * 9, 4) == 'a\nbc'
    assert catalog_ids('<td>ROBLOX</td>\n<td><a href="http://www.roblox.com/X-place?id=12">X y</a></td>') == [('ROBLOX', 'X y', 12)]
    assert icon('.', '/badge-icon/../x.png') is None and info('.', 'nope') == {}
    assert one_game('Pinball Wizards', [{'id': 1, 'name': '\u2605Pinball Wizards! [NEW]'}])['id'] == 1
    assert one_game('Crossroads v2', [{'id': 1, 'name': 'Crossroads'}]) is None and not same_name('Cemetery', 'Cemetery (Part 2)')
    assert one_game('Twin!', [{'id': 1, 'name': 'twin'}, {'id': 2, 'name': 'Twin?'}]) is None
    assert set(owner_names('Nexus Dev ( TheNexusAvenger)')) == {'Nexus Dev', 'TheNexusAvenger'} and owner_names('Unknown') == []
    print('ok')


if __name__ == '__main__':
    if sys.argv[1:2] == ['fetch']:
        fetch(sys.argv[2] if len(sys.argv) > 2 else ROOT / 'work/wasm-client')
    else:
        test()
