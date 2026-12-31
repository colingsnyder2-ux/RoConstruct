"""Keep the maps' pictures, meshes and sounds complete without anyone looking after it.

    python asset_auto.py setup     asks for the Roblox login (hidden), checks it, stores it encrypted, installs the Windows task
    python asset_auto.py run       one round (the task does this every 15 minutes); does nothing when no map changed, one full round a day
    python asset_auto.py remove    takes the task and the stored login away

The login is encrypted with Windows DPAPI: only this Windows account on this PC can read it. It is sent to assetdelivery.roblox.com only, never logged,
and the web server never sees it. Anyone can upload a map that names any asset id, so with the login only pictures, meshes and sounds are
kept: models, places and scripts are thrown away. Log: work/wasm-client/asset-audit/auto.log"""
import ctypes, getpass, json, os, subprocess, sys, time, urllib.error
from ctypes import wintypes
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
import asset_audit
import asset_bake
import asset_convert
import fetch_assets

LOGIN = Path.home() / '.banland/roblox-login.bin'
AUDIT = asset_bake.W / 'asset-audit'
STATE, REFUSED, LOGIN_REFUSED = AUDIT / 'auto-state.json', AUDIT / 'refused.json', AUDIT / 'refused-login.json'
TASK = 'Banland map assets'
MOST = 5000   # downloads with the login in one round
MEDIA = (b'version ', b'\x89PNG', b'\xff\xd8\xff', b'GIF8', b'BM', b'DDS ', b'OggS', b'ID3', b'RIFF', b'\xff\xfa', b'\xff\xfb', b'\xff\xf3', b'\xff\xf2')


class Blob(ctypes.Structure):
    _fields_ = [('n', wintypes.DWORD), ('p', ctypes.POINTER(ctypes.c_char))]


def dpapi(name, data):
    buf = ctypes.create_string_buffer(data, len(data))
    src, out = Blob(len(data), ctypes.cast(buf, ctypes.POINTER(ctypes.c_char))), Blob()
    if not getattr(ctypes.windll.crypt32, name)(ctypes.byref(src), None, None, None, None, 1, ctypes.byref(out)):   # 1 = never show a window
        raise ctypes.WinError()
    free = ctypes.windll.kernel32.LocalFree
    free.argtypes = [ctypes.c_void_p]
    try:
        return ctypes.string_at(out.p, out.n)
    finally:
        free(ctypes.cast(out.p, ctypes.c_void_p))


def accepted(cookie):
    """Does the asset server take this login? Without one it answers 401 for this picture."""
    try:
        fetch_assets.fetch('10013524', {'User-Agent': 'RoConstruct', 'Cookie': '.ROBLOSECURITY=' + cookie})
    except urllib.error.HTTPError as e:
        if e.code == 401:
            return False
        if e.code == 429 or e.code >= 500:
            raise
    return True   # 403 and 404 are about the picture, not the login


def load(path, empty):
    return json.loads(path.read_text(encoding='utf-8')) if path.is_file() else empty


def save(path, value):
    asset_bake.store(path, json.dumps(value).encode())


def rescan(state):
    """Read new and changed maps into scan.json. Returns how many maps differ from the last round."""
    dist, scan = Path('work/wasm-client/stable-build'), AUDIT / 'scan.json'
    rows = {r[0]: r for r in load(scan, [])}
    now = {str(p): [p.stat().st_size, p.stat().st_mtime] for p in [*(dist / 'games').rglob('*.rbxl'), *(dist / 'maps').glob('*.rbxl')]}
    old, first = state.get('maps', {}), not state.get('maps')
    if first and rows:   # scan.json was made by asset_audit.py: only maps saved after it are new
        made = scan.stat().st_mtime
        old = {p: v for p, v in now.items() if p in rows and v[1] < made}
    fresh = [p for p, v in now.items() if old.get(p) != v and time.time() - v[1] > 20]   # younger: maybe still being written, next round
    for p in fresh:
        rows[p] = asset_audit.scan(p)
    gone = [p for p in rows if p not in now]
    for p in gone:
        del rows[p]
    if fresh or gone:
        save(scan, list(rows.values()))
    state['maps'] = {p: v for p, v in now.items() if p in rows and (p in fresh or old.get(p) == v)}
    return len(fresh)


def usable(data):
    """(keep it?, id of the picture it points at)"""
    if data.startswith(MEDIA):
        return True, None
    if data.lstrip()[:7] == b'<roblox':
        kind, out = asset_convert.to_2008(data)
        if kind == 'id':
            return True, out
        return False, None
    # A linked script (LinkedSource gear): plain Lua text. Without this every linked-gear script a new place
    # names was refused here and never baked, so the tool did nothing in game.
    try:
        text = data.decode('utf-8')
    except UnicodeDecodeError:
        return False, None
    head = text.lstrip()
    if head.startswith(('{', '<')) or '\x00' in text[:4096]:
        return False, None
    if sum(c.isalpha() for c in text[:2000]) > 20:
        return True, None
    return False, None


def with_login(cookie):
    use, no = asset_bake.wanted(), set(load(LOGIN_REFUSED, []))
    # Retry ids refused with the login last time too: refusals include transient errors and bodies this build
    # now accepts (Lua linked scripts), and a permanently excluded list meant the round tried 0 ids forever.
    todo = [i for i in load(REFUSED, []) if use[i] & (asset_bake.SOLID | asset_bake.PIC) and not (asset_bake.CACHE / i).is_file()]
    headers, ok, tries = {'User-Agent': 'RoConstruct', 'Cookie': '.ROBLOSECURITY=' + cookie}, 0, 0
    print(len(todo), 'to try with the login', flush=True)
    while todo and tries < MOST:
        i = todo.pop(); tries += 1
        try:
            data = fetch_assets.fetch(i, headers)
            keep, picture = usable(data)
            if keep:
                asset_bake.store(asset_bake.CACHE / i, data); ok += 1; no.discard(i)
                if picture and not any((d / picture).is_file() for d in (asset_bake.CACHE, asset_bake.PREVIEW)) and picture not in no:
                    todo.append(picture)
            else:
                no.add(i)
        except urllib.error.HTTPError as e:
            if e.code == 429:
                todo.append(i); time.sleep(60)
            elif e.code == 401:
                print('Roblox stopped accepting the login'); break
            elif e.code < 500:
                no.add(i)
        except OSError:
            pass   # network trouble: the next daily round asks again
        if tries % 100 == 0:
            print(tries, 'tried,', ok, 'new', flush=True); save(LOGIN_REFUSED, sorted(no))
        time.sleep(0.15)
    save(LOGIN_REFUSED, sorted(no))
    print('with the login:', ok, 'new files,', len(no), 'refused in all', flush=True)
    return ok


def run():
    os.chdir(ROOT)
    state, today = load(STATE, {}), time.strftime('%Y-%m-%d')
    changed = rescan(state)
    if not changed and state.get('day') == today:
        return save(STATE, state)
    print(time.strftime('%Y-%m-%d %H:%M'), changed, 'new or changed maps', flush=True)
    asset_bake.fetch(asset_bake.W / 'stable-build')
    if LOGIN.is_file():
        cookie = dpapi('CryptUnprotectData', LOGIN.read_bytes()).decode()
        if accepted(cookie):
            with_login(cookie)
        else:
            print('LOGIN EXPIRED: run  python asset_auto.py setup  again (public files were still fetched)', flush=True)
    asset_bake.publish(asset_bake.W / 'stable-build')
    state['day'] = today
    save(STATE, state)   # last: a round that failed is done again
    print('done', flush=True)


def setup():
    cookie = getpass.getpass('ROBLOSECURITY (hidden while you paste, then Enter): ').strip().strip('"')
    cookie = cookie.removeprefix('.ROBLOSECURITY=')
    if not cookie or not accepted(cookie):
        raise SystemExit('Roblox does not accept this login. Nothing was saved.')
    asset_bake.store(LOGIN, dpapi('CryptProtectData', cookie.encode()))
    save(STATE, {**load(STATE, {}), 'day': ''})   # a new login: the full round is due even if today's was done
    pyw = Path(sys.executable).with_name('pythonw.exe')
    subprocess.run(['schtasks', '/Create', '/F', '/SC', 'MINUTE', '/MO', '15', '/TN', TASK, '/TR', f'"{pyw}" "{HERE / "asset_auto.py"}" run'], check=True)
    subprocess.run(['schtasks', '/Run', '/TN', TASK], check=True)
    print(f'Login works and is stored encrypted. First round started; progress: {AUDIT / "auto.log"}')


def remove():
    subprocess.run(['schtasks', '/Delete', '/F', '/TN', TASK])
    LOGIN.unlink(missing_ok=True)
    print('Task and stored login removed.')


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'run' and sys.stdout is None:   # started by the task (pythonw has no console)
        sys.stdout = sys.stderr = open(AUDIT / 'auto.log', 'a', encoding='utf-8')
    {'setup': setup, 'run': run, 'remove': remove}.get(what, lambda: print(__doc__))()
