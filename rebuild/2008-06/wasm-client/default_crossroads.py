"""The default Crossroads (owner 2026-12-08): the 2011 update of Crossroads with its two Teleporter models removed and the 2008
Crossroads' LinkedPaintballGun added to the StarterPack. Writes <dist>/maps/crossroads-2011.rbxl and puts it first in
<dist>/maps.json with id "crossroads", so the page's default place and `mp_server.cjs --map crossroads` both use it.

    python rebuild/2008-06/wasm-client/default_crossroads.py work/wasm-client/stable-build   (run again after a build restages maps)
"""
import json, re, sys
from pathlib import Path

SRC = 'games/2011/Roblox_-_Crossroads_(2011_update).rbxl'
GUN_FROM = 'maps/crossroads.rbxl'   # the 2008 Crossroads (build_browser_client.py stages it)
OUT = 'maps/crossroads-2011.rbxl'
TAG = re.compile(r'<(/?)Item\b[^>]*>')


def item_spans(xml):
    """(start, end, open_tag) of every <Item>...</Item> element, by tag depth."""
    stack, out = [], []
    for m in TAG.finditer(xml):
        if m.group(1):
            s, t = stack.pop()
            out.append((s, m.end(), t))
        else:
            stack.append((m.start(), m.group(0)))
    return out


def name_of(xml, start):
    m = re.compile(r'<string name="Name">([^<]*)</string>').search(xml, start)
    return m.group(1) if m else ''


def build(dist):
    dist = Path(dist)
    xml = (dist / SRC).read_text('utf-8')
    gun_src = (dist / GUN_FROM).read_text('utf-8')
    # 1. drop the Teleporter models (outermost first, back to front so offsets stay valid)
    tele = [(s, e) for s, e, t in item_spans(xml) if 'class="Model"' in t and name_of(xml, s) == 'Teleporter']
    tele = [x for x in tele if not any(o != x and o[0] <= x[0] and x[1] <= o[1] for o in tele)]
    for s, e in sorted(tele, reverse=True):
        xml = xml[:s] + xml[e:]
    # 2. the 2008 paintball gun, with referents renamed so they cannot clash with the 2011 file's
    s, e, _ = next(x for x in item_spans(gun_src) if 'class="Tool"' in x[2] and name_of(gun_src, x[0]) == 'LinkedPaintballGun')
    gun = gun_src[s:e]
    refs = dict((r, f'RBXPBG{i}') for i, r in enumerate(dict.fromkeys(re.findall(r'referent="([^"]+)"', gun))))
    gun = re.sub(r'referent="([^"]+)"', lambda m: f'referent="{refs[m.group(1)]}"', gun)
    gun = re.sub(r'(<Ref name="[^"]*">)([^<]+)(</Ref>)', lambda m: m.group(1) + refs.get(m.group(2), 'null') + m.group(3), gun)
    sp = next(x for x in item_spans(xml) if 'class="StarterPack"' in x[2])
    close = xml.rindex('</Item>', sp[0], sp[1])
    xml = xml[:close] + gun + '\n' + xml[close:]
    (dist / OUT).write_text(xml, 'utf-8')
    maps = json.loads((dist / 'maps.json').read_text('utf-8'))
    maps = [m for m in maps if m.get('file') != OUT]
    maps.insert(0, {'id': 'crossroads', 'file': OUT, 'label': 'Crossroads', 'bytes': len(xml.encode())})
    (dist / 'maps.json').write_text(json.dumps(maps, indent=2), 'utf-8')
    return len(tele)


if __name__ == '__main__':
    n = build(sys.argv[1])
    print(f'{OUT}: {n} teleporters removed, paintball gun added')
