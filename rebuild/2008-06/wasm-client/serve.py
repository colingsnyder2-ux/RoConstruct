"""Static server for the browser client plus POST /crash -> work/wasm-client/crash-logs/<time>.json,
GET /rbxasset/<id> (asset cache), POST /visit?game=<path> (+1, once per page load of a game) and GET /visits (counts).
Also: game uploads (POST /upload, POST /upload/replace, GET /uploads, POST /upload/delete), the tix ledger (GET /tix, POST /tix/claim,
POST /tix/join; work/wasm-client/economy.json), custom shirt/pants uploads (POST /avatar/upload, GET /avatar/uploads;
work/wasm-client/avatar-uploads.json, 20 Credits per upload) and on-demand multiplayer servers (GET /servers, POST /servers/start).
Team Create: POST /teamcreate/start {uid,game,name} -> {key,port}, GET /teamcreate/resolve?key, GET /teamcreate/save?key,
POST /teamcreate/stop {uid,key} (host only); an edit-mode mp_server.cjs per session, autosaved into the host's uploads.
Browser self-hosting (opt-in "Help host games"): POST /selfhost/claim {game} -> {port, token} starts a relay-only mp_server.cjs
for a game with no server; the claiming tab's Worker binds the game port with the token and runs the server (host_worker.js).
POST /selfhost/beat {game, token, sps} every 2 s, POST /selfhost/release {game, token}. A host that leaves, stops beating or
steps < 25/s for 10 s is replaced by the normal Node server (joiners reload onto it).
Games tab: GET /game/votes, /game/creator?game= (creator avatar; creator-cache.json), POST /game/play, /game/vote, /game/claim, /game/edit (social.json). Once a uid has claimed its
owner secret (X-Owner header), the uid alone no longer uploads, replaces, deletes, renames, edits or hosts Team Create.
People tab: POST /presence (heartbeat, in memory, expires after 90 s), GET /people (names, looks, current game).
Identity = a client-chosen 16-hex uid; there are no accounts or passwords.

    python serve.py [port] [dir]     (defaults: 8795 work/wasm-client/stable-build)
"""
import atexit
import base64
import hashlib
import http.server
import ipaddress
import json
import mimetypes
import os
import re
import secrets
import shutil
import socket
import subprocess
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
from functools import partial
from pathlib import Path

import game_comments   # game card comments: /comments*
import asset_convert
import gameinfo   # cached Roblox descriptions/badges (gameinfo.py fetch)

HERE = Path(__file__).resolve().parent
ROOT = Path(__file__).resolve().parents[3]
LOGS = ROOT / 'work/wasm-client/crash-logs'
DIST = ROOT / 'work/wasm-client/stable-build'   # set from argv in main


DATA = Path(os.environ.get('BANLAND_DATA') or ROOT / 'work/wasm-client')   # test servers set it: never share live ledgers
VISITS = DATA / 'visits.json'
VISITS_LOCK = threading.Lock()

# ---- MCP bridge relay: a local MCP process (mcp/bridge.cjs on the user's machine) drives a
# browser tab running Studio/Play Solo (the page long-polls /mcp/poll with its pairing code,
# executes the tool via window.__mcpExec, posts /mcp/result; the local process POSTs /mcp/call
# and waits). In-memory only; sessions expire after 10 min idle.
MCP_SESSIONS = {}
MCP_COND = threading.Condition()
MCP_CODE_RE = re.compile(r'^[A-Za-z0-9-]{6,64}$')


def mcp_session(code):
    now = time.time()
    for k in [k for k, s in MCP_SESSIONS.items() if now - s['updated'] > 600]:
        del MCP_SESSIONS[k]
    return MCP_SESSIONS.setdefault(code, {'calls': [], 'results': {}, 'lastPoll': 0, 'bridgeAt': 0, 'updated': now})


def read_visits():
    try:
        return json.loads(VISITS.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        return {}


# ---- bans: persistent owner-managed name and real client-IP blocks (no accounts/passwords required)
BANS = Path(os.environ.get('BANS_FILE') or ROOT / 'work/wasm-client/bans.json')
BANS_LOCK = threading.Lock()
AC_LOG = Path(os.environ.get('AC_LOG') or ROOT / 'work/wasm-client/ac_alerts.jsonl')
SB_ARCHIVE_JSON = ROOT / 'work/wasm-client/stable-build/games/uploads/8dfb10ae9bb10bd1/sb_archive_scripts.json'
SB_PUBLIC_JSON = DATA / 'sb_public_scripts.json'
SB_LOCK = threading.Lock()
SB_RL = {}

def sb_read_list(path):
    try:
        d = json.loads(path.read_text(encoding='utf-8'))
        return d if isinstance(d, list) else []
    except Exception:
        return []
AC_SHOTS = ROOT / 'work/wasm-client/ac_shots'
AC_RL = {}
AC_SHOT_RE = re.compile(r'^[a-z0-9_.-]+\.jpg$')
AC_HTML = """<!doctype html><meta charset="utf-8"><title>Banland Anticheat Alerts</title>
<style>
  body{margin:0;background:#111;color:#eee;font:13px/1.4 Consolas,monospace;padding:16px}
  h1{margin:0 0 12px;font-size:16px;display:flex;align-items:center;gap:10px;flex-wrap:wrap}
  button{background:#222;color:#eee;border:1px solid #444;padding:4px 10px;font:inherit;cursor:pointer}
  button.on{background:#355;border-color:#6aa}
  button.ban{padding:2px 7px;font-size:12px;border-color:#633;color:#ff8787}
  button.ban:hover{background:#422}
  table{width:100%;border-collapse:collapse;margin-top:10px}
  th,td{text-align:left;padding:6px 8px;border-bottom:1px solid #262626;vertical-align:top}
  th{color:#999;font-weight:normal;position:sticky;top:0;background:#111}
  .tamper{color:#ff4d6d;font-weight:bold}.dom{color:#da77f2;font-weight:bold}.infyield{color:#ff6b6b;font-weight:bold}.script{color:#ffa94d}.godmode{color:#ff8787}.walkspeed{color:#ffd43b}.oob{color:#74c0fc}.shot{color:#69db7c}
  .dim{color:#888;font-size:11px}
  .thumb{width:110px;height:62px;object-fit:cover;border:1px solid #444;cursor:pointer;display:block}
  #lb{position:fixed;inset:0;background:rgba(0,0,0,.88);display:none;place-items:center;z-index:99;cursor:pointer}
  #lb.on{display:grid}#lb img{max-width:94vw;max-height:92vh;border:1px solid #555}
</style>
<h1>Banland Anticheat Alerts <span id="cnt" class="dim"></span>
  <span style="margin-left:auto;display:flex;gap:6px;flex-wrap:wrap">
    <button data-f="all" class="on">All</button><button data-f="tamper">Tamper</button><button data-f="dom">DOM</button><button data-f="shot">Shot</button><button data-f="infyield">InfYield</button><button data-f="script">Script</button><button data-f="walkspeed">WalkSpeed</button><button data-f="godmode">Godmode</button><button data-f="oob">OOB</button>
    <button id="clr">Clear</button>
  </span>
</h1>
<table><thead><tr><th>Time</th><th>Kind</th><th>Player</th><th>Detail / Code / Meta</th><th>Shot</th><th>Server / Map</th><th>IP / UID</th><th>Action</th></tr></thead><tbody id="tb"></tbody></table>
<div id="lb"><img id="lbImg"></div>
<script>
let filt='all', rows=[];
const esc=s=>String(s||'').replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
document.getElementById('lb').onclick=()=>document.getElementById('lb').classList.remove('on');
function render(){
  const list=filt==='all'?rows:rows.filter(r=>r.kind===filt);
  document.getElementById('cnt').textContent='('+list.length+' / '+rows.length+')';
  document.getElementById('tb').innerHTML=list.map((r,i)=>{
    const ip=r.ip||(r.ips&&r.ips.length===1?r.ips[0]:'');
    const uid=r.uid||(r.uids&&r.uids.length===1?r.uids[0]:'');
    const id=ip||uid?[ip,uid].filter(Boolean).join(' / '):[...(r.ips||[])].join(', ');
    const ua=r.ua||(r.uas&&r.uas[0])||'';
    const meta=[r.screen,r.tz,ua].filter(Boolean).join(' · ');
    const shot=r.shot?'<img class=thumb src="/ac/shot/'+esc(r.shot)+'" data-s="/ac/shot/'+esc(r.shot)+'">':'';
    const canBan=!!(ip||uid||r.player);
    const btn=canBan?'<button class=ban data-i='+i+'>Ban</button>':'';
    return '<tr><td class=dim>'+esc((r.ts||'').replace('T',' ').slice(0,19))+'</td><td class='+esc(r.kind)+'>'+esc(r.kind)+'</td><td>'+esc(r.player||'-')+'</td><td><div>'+esc(r.detail)+'</div>'+(meta?'<div class=dim>'+esc(meta)+'</div>':'')+'</td><td>'+shot+'</td><td class=dim>'+(r.port?':'+esc(r.port)+' ':'')+esc((r.map||'').split('/').pop())+'</td><td class=dim>'+esc(id||'-')+'</td><td>'+btn+'</td></tr>';
  }).join('')||'<tr><td colspan=8 class=dim>No alerts yet.</td></tr>';
  document.querySelectorAll('img.thumb').forEach(im=>im.onclick=()=>{ document.getElementById('lbImg').src=im.dataset.s; document.getElementById('lb').classList.add('on'); });
  document.querySelectorAll('button.ban').forEach(b=>b.onclick=async()=>{
    const r=(filt==='all'?rows:rows.filter(x=>x.kind===filt))[+b.dataset.i]; if(!r) return;
    const ip=r.ip||(r.ips&&r.ips.length===1?r.ips[0]:'');
    const uid=r.uid||(r.uids&&r.uids.length===1?r.uids[0]:'');
    const name=r.player||'';
    if(!confirm('Ban '+[name,ip,uid].filter(Boolean).join(' / ')+'?')) return;
    const res=await fetch('/ac/ban',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ip,uid,name})});
    b.textContent=res.ok?'Banned':'Err'; b.disabled=true;
  });
}
async function poll(){ try{ rows=(await (await fetch('/ac/events')).json()).reverse(); render(); }catch(e){} }
document.querySelectorAll('button[data-f]').forEach(b=>b.onclick=()=>{ filt=b.dataset.f; document.querySelectorAll('button[data-f]').forEach(x=>x.classList.toggle('on',x===b)); render(); });
document.getElementById('clr').onclick=async()=>{ await fetch('/ac/clear',{method:'POST'}); poll(); };
poll(); setInterval(poll,2000);
</script>"""


def is_local_direct(handler):
    if handler.headers.get('CF-Connecting-IP') or handler.headers.get('X-Forwarded-For') or handler.headers.get('X-Real-IP'):
        return False
    peer = norm_ip(handler.client_address[0] if handler.client_address else '')
    try:
        return ipaddress.ip_address(peer).is_loopback
    except ValueError:
        return False


def norm_name(value):
    return str(value or '').strip().casefold()


def norm_ip(value):
    s = str(value or '').strip()
    if not s:
        return ''
    # X-Forwarded-For may contain a list; callers normally pass only its first entry.
    s = s.split(',')[0].strip()
    if s.startswith('::ffff:'):
        s = s[7:]
    try:
        return ipaddress.ip_address(s).compressed
    except ValueError:
        return s


def ban_load():
    try:
        d = json.loads(BANS.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        d = {}
    if not isinstance(d, dict):
        d = {}
    d.setdefault('names', [])
    d.setdefault('ips', [])
    d.setdefault('uids', [])
    d.setdefault('shadow_names', [])
    d.setdefault('shadow_uids', [])
    if not isinstance(d['names'], list):
        d['names'] = []
    if not isinstance(d['ips'], list):
        d['ips'] = []
    if not isinstance(d['uids'], list):
        d['uids'] = []
    if not isinstance(d['shadow_names'], list):
        d['shadow_names'] = []
    if not isinstance(d['shadow_uids'], list):
        d['shadow_uids'] = []
    return d


def ban_save(d):
    BANS.parent.mkdir(parents=True, exist_ok=True)
    tmp = BANS.with_suffix(BANS.suffix + '.tmp')
    tmp.write_text(json.dumps(d, indent=1), encoding='utf-8')
    os.replace(tmp, BANS)


def name_banned(name):
    wanted = norm_name(name)
    if not wanted:
        return False
    with BANS_LOCK:
        names = ban_load()['names']
    return wanted in {norm_name(x) for x in names}


def norm_uid(value):
    return str(value or '').strip().casefold()


def shadow_name_banned(name):
    wanted = norm_name(name)
    if not wanted:
        return False
    with BANS_LOCK:
        names = ban_load()['shadow_names']
    return wanted in {norm_name(x) for x in names}


def shadow_uid_banned(uid):
    wanted = norm_uid(uid)
    if not wanted:
        return False
    with BANS_LOCK:
        uids = ban_load()['shadow_uids']
    return wanted in {norm_uid(x) for x in uids}


def uid_banned(uid):
    wanted = norm_uid(uid)
    if not wanted:
        return False
    with BANS_LOCK:
        uids = ban_load()['uids']
    return wanted in {norm_uid(x) for x in uids}


def ip_banned(ip):
    wanted = norm_ip(ip)
    if not wanted:
        return False
    with BANS_LOCK:
        ips = ban_load()['ips']
    return wanted in {norm_ip(x) for x in ips}


def request_ip(handler):
    """Real client IP. Trust forwarded headers only from a local reverse proxy (Cloudflared/serve.py)."""
    peer = norm_ip(handler.client_address[0] if handler.client_address else '')
    trusted_proxy = False
    try:
        trusted_proxy = ipaddress.ip_address(peer).is_loopback
    except ValueError:
        pass
    if trusted_proxy:
        forwarded = (handler.headers.get('CF-Connecting-IP') or handler.headers.get('X-Real-IP') or
                     handler.headers.get('X-Forwarded-For') or '')
        if forwarded:
            candidate = norm_ip(forwarded)
            if candidate:
                return candidate
    return peer


def send_banned(handler):
    print('[ban] rejected ip=%s path=%s' % (request_ip(handler), handler.path.split('?', 1)[0]), flush=True)
    return handler.send_json({'error': 'forbidden'}, 403)


CACHE = ROOT / 'work/wasm-client/asset-cache'
ASSET = re.compile(r'^/(rbxasset|assets)/(\d+)$')
SCRIPT_LUA = re.compile(r'^/scripts/(\d+)\.lua$')
CACHE_2008 = ROOT / 'work/wasm-client/asset-cache-2008'   # bodies asset_convert.py had to change
NOVETUS_INDEX = {}
NOVETUS_INDEX_AT = 0.0
NOVETUS_INDEX_LOCK = threading.Lock()
NOVETUS_SHARED = Path(os.environ.get('PLACE_ASSET_ROOT', 'C:/Users/colin/OneDrive/Documents/roblox junk')) / 'novetus-windows-beta/data/shareddata'
SHARED_EXTENSIONS = {'.png', '.jpg', '.jpeg', '.bmp', '.gif', '.dds', '.tga', '.mesh',
                     '.wav', '.mp3', '.ogg', '.rbxm', '.rbxmx', '.lua', '.xml'}


def novetus_shared_path(relative):
    """Resolve only content files inside the owner's Novetus shareddata folder."""
    if not relative or '\\' in relative or ':' in relative or '\x00' in relative:
        return None
    pieces = relative.split('/')
    if any(not p or p in ('.', '..') for p in pieces):
        return None
    if Path(pieces[-1]).suffix.lower() not in SHARED_EXTENSIONS and not pieces[-1].isdecimal():
        return None
    try:
        root = NOVETUS_SHARED.resolve()
        path = root.joinpath(*pieces).resolve()
        if not path.is_relative_to(root) or not path.is_file():
            return None
        return path
    except (OSError, ValueError):
        return None


def roblox_asset(asset_id):
    """Read an asset by numeric ID from the cache or the local Novetus installs.

    The endpoint never contacts Roblox or uses the host's credentials. Refreshing
    the local index also makes assets added after the last build available.
    """
    path = CACHE / asset_id
    if path.is_file():
        return path.read_bytes()
    global NOVETUS_INDEX, NOVETUS_INDEX_AT
    with NOVETUS_INDEX_LOCK:
        if not NOVETUS_INDEX_AT or time.monotonic() - NOVETUS_INDEX_AT >= 60:
            from stage_place_assets import index_sources
            NOVETUS_INDEX = index_sources()
            NOVETUS_INDEX_AT = time.monotonic()
        source = NOVETUS_INDEX.get(asset_id)
    if source:
        try:
            return Path(source).read_bytes()
        except OSError:
            return None
    return roblox_download(asset_id)


ASSET_FETCH_SLOTS = threading.Semaphore(6)   # a place load asks for every referenced id at once
ASSET_MISS = {}                              # id -> monotonic expiry: ids Roblox refused/timed out recently
ASSET_MAX = 40 << 20


def roblox_download(asset_id):
    """Owner decision 2026-12-21: public assets a map references and we do not have are fetched once from Roblox's
    asset delivery (anonymous, no credentials), cached in CACHE, and served from there afterwards."""
    if ASSET_MISS.get(asset_id, 0) > time.monotonic():
        return None
    with ASSET_FETCH_SLOTS:
        path = CACHE / asset_id
        if path.is_file():
            return path.read_bytes()
        try:
            req = urllib.request.Request(f'https://assetdelivery.roblox.com/v1/asset/?id={asset_id}',
                                         headers={'User-Agent': 'Mozilla/5.0', 'Accept-Encoding': 'identity'})
            with urllib.request.urlopen(req, timeout=12) as r:
                data = r.read(ASSET_MAX + 1)
            if data[:2] == b'\x1f\x8b':   # delivery may gzip despite Accept-Encoding: identity
                import gzip
                data = gzip.decompress(data)
            if not data or len(data) > ASSET_MAX or data.lstrip()[:1] == b'{':   # empty, oversize, or a JSON error body
                raise ValueError('unusable asset body')
            CACHE.mkdir(parents=True, exist_ok=True)
            tmp = path.with_suffix('.part')
            tmp.write_bytes(data)
            os.replace(tmp, path)
            return data
        except urllib.error.HTTPError as e:
            ASSET_MISS[asset_id] = time.monotonic() + (60 if e.code == 429 else 6 * 3600)
        except Exception:
            ASSET_MISS[asset_id] = time.monotonic() + 600
    return None


def _ungzip(data):
    """Asset bodies stored raw from delivery are sometimes still gzipped (the client cannot read those: FMOD/decode fails silently)."""
    if data[:2] == b'\x1f\x8b':
        try:
            import gzip
            return gzip.decompress(data)
        except Exception:
            return data
    return data


def asset_2008(asset_id, staged=False, depth=0):
    """The asset as the 2008 client can read it: newer meshes converted, a decal id replaced by its picture. None = not found."""
    done = CACHE_2008 / asset_id
    if done.is_file():
        return _ungzip(done.read_bytes())
    data = None
    if staged:
        try:
            data = (DIST / 'assets' / asset_id).read_bytes()
        except OSError:
            return None   # the page asks /rbxasset/<id> next
    data = data or roblox_asset(asset_id)
    if data is None:
        return None
    kind, out = asset_convert.to_2008(data)
    if kind == 'id':
        return (asset_2008(out, depth=depth + 1) if depth < 3 and out != asset_id else None) or _ungzip(data)
    out = _ungzip(out)
    if out is not data:
        CACHE_2008.mkdir(parents=True, exist_ok=True)
        tmp = done.with_suffix('.%d.part' % threading.get_ident())
        tmp.write_bytes(out)
        os.replace(tmp, done)
    return out


# ---- economy: tix ledger + upload records (one JSON file, one lock, atomic writes)
ECON = DATA / 'economy.json'
ECON_LOCK = threading.Lock()
UID = re.compile(r'^[a-f0-9]{16}$')
START_TIX, CLAIM_TIX, CLAIM_MS, JOIN_TIX, JOIN_MS = 100, 10, 3600_000, 5, 3600_000
MAX_UPLOAD, MAX_UPLOADS_PER_UID, UPLOAD_GAP_MS = 25 << 20, 20, 10_000
XML_PLACE = re.compile(rb'^\s*(<\?xml[^>]*\?>\s*)?<roblox[ \t\r\n>]')


def now_ms():
    return int(time.time() * 1000)


def econ_load():
    # Never turn a locked or damaged ledger into an empty one: the next save would erase every upload and balance.
    for attempt in range(20):
        try:
            d = json.loads(ECON.read_text(encoding='utf-8'))
            break
        except FileNotFoundError:
            d = {}
            break
        except (OSError, ValueError):
            if attempt == 19:
                raise
            time.sleep(0.05)
    for k in ('users', 'uploads', 'joins'):
        d.setdefault(k, [] if k == 'uploads' else {})
    return d


def econ_save(d):
    ECON.parent.mkdir(parents=True, exist_ok=True)
    bak = ECON.with_name(time.strftime('economy.bak-%Y%m%d-%H.json'))
    if ECON.is_file() and not bak.exists():   # hourly snapshot, last 72 kept
        shutil.copyfile(ECON, bak)
        for old in sorted(ECON.parent.glob('economy.bak-*.json'))[:-72]:
            old.unlink(missing_ok=True)
    tmp = ECON.with_suffix('.tmp')
    tmp.write_text(json.dumps(d), encoding='utf-8')
    os.replace(tmp, ECON)   # atomic


def owner_dir(uid):
    """Public folder name for a player's uploads. The uid is their only credential, so it never appears in a URL."""
    return hashlib.sha256(b'rc-upload:' + uid.encode()).hexdigest()[:16]


def user(d, uid):
    return d['users'].setdefault(uid, {'tix': START_TIX, 'lastClaim': 0, 'lastUpload': 0})


# ---- custom avatar uploads: a player's own shirt/pants texture for 20 Credits per upload.
# Template texture size verified on disk in stable-build: shirts/textures/GuestShirt.png is 585x559 and every staged
# shirt texture is 585x559 (52/52); there is no GuestPants file, but pants/textures/Jeans.png and ClassicBlackPants.png
# are also 585x559 (36/37; the one outlier is 225x225). Owner decision: uploads must be EXACTLY 585x559 — the server
# decodes and re-encodes to PNG but never resizes/crops; any other dimensions are rejected (no charge).
AVATAR_UPLOAD_PRICE = 20
AVATAR_TEX_SIZE = {'shirt': (585, 559), 'pants': (585, 559), 'tshirt': None}   # None: any size, fitted into 256x256

AVATAR_TEX_TEMPLATE = {'shirt': 'avatar/charcustom/shirts/GuestShirt.rbxm', 'pants': 'avatar/charcustom/pants/Jeans.rbxm'}
AVATAR_INDEX = Path(os.environ.get('AVATAR_UPLOADS_FILE') or DATA / 'avatar-uploads.json')
AVATAR_LOCK = threading.Lock()
MAX_AVATAR_UPLOAD = 10 << 20
AVATAR_MAX_PIXELS = 25_000_000


def avatar_uploads_load():
    try:
        d = json.loads(AVATAR_INDEX.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        d = {}
    return d if isinstance(d, dict) else {}


def avatar_uploads_save(d):
    AVATAR_INDEX.parent.mkdir(parents=True, exist_ok=True)
    tmp = AVATAR_INDEX.with_name(AVATAR_INDEX.name + '.tmp')
    tmp.write_text(json.dumps(d), encoding='utf-8')
    os.replace(tmp, AVATAR_INDEX)   # atomic


def avatar_uploads_for(uid):
    with AVATAR_LOCK:
        return [dict(x) for x in avatar_uploads_load().get(uid, []) if isinstance(x, dict)]


def avatar_png(body, size):
    """Image bytes -> PNG bytes, dimensions unchanged. ValueError('Image must be 585x559') when the size is not
    exactly the template size; ValueError on a non/corrupt image. Format is checked by magic bytes first, then by
    a real Pillow decode; the upload body is never trusted. No resize/crop is ever applied."""
    if not (body[:8] == b'\x89PNG\r\n\x1a\n' or body[:3] == b'\xff\xd8\xff' or body[:4] == b'GIF8' or
            body[:2] == b'BM' or (len(body) >= 12 and body[:4] == b'RIFF' and body[8:12] == b'WEBP')):
        raise ValueError('not an image')
    import io
    from PIL import Image
    try:
        with Image.open(io.BytesIO(body)) as im:
            if im.format not in ('PNG', 'JPEG', 'GIF', 'BMP', 'WEBP'):
                raise ValueError('unsupported image')
            if im.width <= 0 or im.height <= 0 or im.width * im.height > AVATAR_MAX_PIXELS:
                raise ValueError('image too large')
            if size and (im.width, im.height) != tuple(size):
                raise ValueError('Image must be %dx%d' % size)
            im.seek(0)   # first frame of an animated GIF/WebP
            im.load()
            im = im.convert('RGBA')
            if not size:   # T-shirt graphic: keep aspect, centre on a transparent 256x256 square
                im.thumbnail((256, 256))
                square = Image.new('RGBA', (256, 256))
                square.paste(im, ((256 - im.width) // 2, (256 - im.height) // 2))
                im = square
            out = io.BytesIO()
            im.save(out, 'PNG')
            return out.getvalue()
    except ValueError:
        raise
    except Exception as e:
        raise ValueError('bad image') from e


def avatar_rbxm_text(kind, name, tex_url):
    """Item .rbxm cloned from the kind's template in DIST (GuestShirt for shirts, Jeans for pants — there is no
    GuestPants), with its texture Content url and Name replaced; a minimal Shirt/Pants item if the template is absent."""
    from xml.sax.saxutils import escape as xml_escape
    cls, prop = {'shirt': ('Shirt', 'ShirtTemplate'), 'pants': ('Pants', 'PantsTemplate'), 'tshirt': ('ShirtGraphic', 'Graphic')}[kind]
    if kind == 'tshirt':
        name = 'Shirt Graphic'
    fallback = ('<roblox version="4">\n\t<Item class="%s" referent="RBX0">\n\t\t<Properties>\n'
                '\t\t\t<string name="Name">%s</string>\n\t\t\t<Content name="%s"><url>%s</url></Content>\n'
                '\t\t\t<bool name="archivable">true</bool>\n\t\t</Properties>\n\t</Item>\n</roblox>\n'
                % (cls, xml_escape(name), prop, xml_escape(tex_url)))
    try:
        text = (DIST / AVATAR_TEX_TEMPLATE[kind]).read_text(encoding='utf-8')
    except (OSError, KeyError):
        return fallback
    text, n1 = re.subn(r'(<Content name="%s">\s*<url>)[^<]*(</url>)' % prop,
                       lambda m: m.group(1) + xml_escape(tex_url) + m.group(2), text, count=1)
    text, n2 = re.subn(r'<string name="Name">[^<]*</string>',
                       lambda m: '<string name="Name">' + xml_escape(name) + '</string>', text, count=1)
    return text if n1 and n2 and tex_url in text else fallback


def avatar_upload(uid, kind_raw, name_raw, body):
    """POST /avatar/upload core (unit-testable without HTTP): -> (code, obj).
    20 Credits are deducted exactly once, only after the image validated, converted and saved."""
    kind = {'shirt': 'shirt', 'shirts': 'shirt', 'pants': 'pants', 'tshirt': 'tshirt', 'tshirts': 'tshirt'}.get(str(kind_raw or '').strip().lower())
    if kind not in AVATAR_TEX_SIZE:
        return 400, {'error': 'kind must be shirt, pants or tshirt'}
    if not isinstance(uid, str) or not UID.match(uid):
        return 400, {'error': 'bad uid'}
    if not body:
        return 400, {'error': 'empty body'}
    if len(body) > MAX_AVATAR_UPLOAD:
        return 413, {'error': 'file too large (max 10 MB)'}
    name = clean(re.sub(r'\s+', ' ', re.sub(r'[\x00-\x1f\x7f<>"\'&\\/]', ' ', str(name_raw or ''))).strip()[:40])
    name = name or {'shirt': 'Custom Shirt', 'pants': 'Custom Pants', 'tshirt': 'Custom T-Shirt'}[kind]
    try:
        png = avatar_png(body, AVATAR_TEX_SIZE[kind])
    except ValueError as e:
        msg = str(e)
        return 415, {'error': msg if msg.startswith('Image must be') else 'not a valid image (PNG/JPEG/WebP/GIF/BMP)'}
    plural = {'shirt': 'shirts', 'pants': 'pants', 'tshirt': 'tshirts'}[kind]
    stem = 'custom_%s_%s' % (owner_dir(uid)[:8], secrets.token_hex(4))
    tex_rel = f'avatar/charcustom/{plural}/textures/{stem}.png'
    item_rel = f'avatar/charcustom/{plural}/{stem}.rbxm'
    tex_url = f'rbxasset://../../../shareddata/charcustom/{plural}/textures/{stem}.png'
    item = {'id': stem, 'name': name, 'kind': kind, 'url': f'rbxasset://../../../shareddata/charcustom/{plural}/{stem}.rbxm',
            'desc': '', 'files': [f'{plural}/{stem}.rbxm', f'{plural}/textures/{stem}.png'], 'assets': [], 'src': 'upload',
            'thumb': tex_rel, 'price': 0}
    with ECON_LOCK:
        d = econ_load()
        u = user(d, uid)
        if u['tix'] < AVATAR_UPLOAD_PRICE:
            return 402, {'error': 'not enough Credits (upload costs 20)', 'tix': u['tix'], 'price': AVATAR_UPLOAD_PRICE}
        try:   # files first: no charge for an upload that never lands on disk
            tex_path, item_path = DIST / tex_rel, DIST / item_rel
            tex_path.parent.mkdir(parents=True, exist_ok=True)
            while tex_path.exists() or item_path.exists():
                stem = 'custom_%s_%s' % (owner_dir(uid)[:8], secrets.token_hex(4))
                tex_rel = f'avatar/charcustom/{plural}/textures/{stem}.png'
                item_rel = f'avatar/charcustom/{plural}/{stem}.rbxm'
                tex_url = f'rbxasset://../../../shareddata/charcustom/{plural}/textures/{stem}.png'
                item = {**item, 'id': stem, 'url': f'rbxasset://../../../shareddata/charcustom/{plural}/{stem}.rbxm',
                        'files': [f'{plural}/{stem}.rbxm', f'{plural}/textures/{stem}.png'], 'thumb': tex_rel}
                tex_path, item_path = DIST / tex_rel, DIST / item_rel
            tex_path.write_bytes(png)
            item_path.write_text(avatar_rbxm_text(kind, name, tex_url), encoding='utf-8')
        except OSError:
            return 500, {'error': 'could not save upload'}
        u['tix'] -= AVATAR_UPLOAD_PRICE
        deducted = False
        try:
            econ_save(d)
            deducted = True   # the ledger on disk moved; only from here may a failure refund it
            with AVATAR_LOCK:
                idx = avatar_uploads_load()
                idx.setdefault(uid, []).append(item)
                avatar_uploads_save(idx)
        except OSError:   # roll back: refund (if charged), drop the index entry, remove the files
            try:
                with AVATAR_LOCK:
                    idx = avatar_uploads_load()
                    idx[uid] = [x for x in idx.get(uid, []) if x.get('id') != item['id']]
                    avatar_uploads_save(idx)
                if deducted:
                    d2 = econ_load()
                    user(d2, uid)['tix'] += AVATAR_UPLOAD_PRICE
                    econ_save(d2)
            except OSError:
                pass
            tex_path.unlink(missing_ok=True)
            item_path.unlink(missing_ok=True)
            return 500, {'error': 'could not save upload'}
        print('AVATAR-UPLOAD', item_rel, len(png), 'tix', u['tix'], flush=True)
        return 200, {'ok': True, 'item': item, 'tix': u['tix']}


_CAT = {'mtime': None, 'price': {}}


def item_price(key):
    """Credits price of 'kind/id' from the served avatar_catalog.json (stage_avatar_assets.py shop_rules), None if not sold."""
    f = DIST / 'avatar_catalog.json'
    try:
        m = f.stat().st_mtime
        if m != _CAT['mtime']:
            cat = json.loads(f.read_text(encoding='utf-8'))
            _CAT['price'] = {f'{k}/{x["id"]}': int(x.get('price', 0)) for k, v in cat.items() if k != 'brickcolors' and isinstance(v, list) for x in v}
            _CAT['mtime'] = m
    except (OSError, ValueError):
        return None
    return _CAT['price'].get(key)


def next_claim_ms(u):
    return max(0, u['lastClaim'] + CLAIM_MS - now_ms())


def is_tc(u):
    """A Team Create working copy (saved by the session, not published by its owner): not listed under User made."""
    return bool(u.get('tc')) or '-tc-' in u['file'] or u['title'] == 'Team Create' or u['title'].endswith('(Team Create)')


def upload_entry(u, d=None, viewer=None):
    e = {'year': 'upload', 'category': '', 'owner': owner_name(u['uid'], d),
         'title': u['title'], 'file': u['file'], 'bytes': u['bytes'], 'format': u['format'], 'supported': True,
         'thumb': upload_thumb(u['file']), 'time': u['time'], 'description': u.get('description', '')}
    if u.get('created'):
        e['created'] = u['created']
    if viewer == u['uid']:
        e['uid'] = viewer   # the page shows Edit / Reupload on these
    return e


def private_upload(dist, path):
    """True when a resolved file is an upload (or its thumbnail) that is not publicly listed."""
    rel = os.path.relpath(os.path.realpath(path), os.path.realpath(dist)).replace(os.sep, '/')
    if not rel.lower().startswith(('games/uploads', 'games/thumbs/uploads')):
        return False
    with ECON_LOCK:
        ups = econ_load()['uploads']
    public_tc = {r['file'] for r in tc_keys().values() if r.get('public')}
    files = [u['file'] for u in ups if not is_tc(u) or u['file'] in public_tc]
    return rel not in files and rel.replace('.lg.webp', '.webp') not in {thumb_rel(f) for f in files}


UPLOAD_IP_MAX, UPLOAD_IP_WINDOW = 30, 3600
UPLOAD_IPS = {}
UPLOAD_IPS_LOCK = threading.Lock()


def ip_upload_limited(ip, cap=UPLOAD_IP_MAX, window=UPLOAD_IP_WINDOW):
    """Per-address cap on place uploads (the per-uid limits are bypassed by making a new uid). Also rates /game/*."""
    with UPLOAD_IPS_LOCK:
        now = time.time()
        hits = [t for t in UPLOAD_IPS.get(ip, []) if now - t < window]
        limited = len(hits) >= cap
        UPLOAD_IPS[ip] = hits if limited else hits + [now]
        return limited


# Thumbnails for uploads and Team Create places: render_game_thumbs.cjs (THUMB_FILE) renders one place in the background
# after it is uploaded or autosaved; the WebP lands at games/thumbs/<...>.webp. One render at a time; a Team Create
# place re-renders at most every 2.5 hours, only after edits.
THUMB_CACHE = ROOT / 'work/wasm-client/games-thumbs'
THUMB_CV = threading.Condition()
THUMB_Q, THUMB_LAST = [], {}
SERVE_PORT = 8795


def thumb_rel(file):
    return 'games/thumbs/' + file[len('games/'):] + '.webp'


def upload_thumb(file):
    t = DIST / thumb_rel(file)
    return thumb_rel(file) + '?v=' + str(int(t.stat().st_mtime)) if t.is_file() else None


def queue_thumb(file, every=0):
    with THUMB_CV:
        if file in THUMB_Q or time.time() - THUMB_LAST.get(file, 0) < every:
            return
        THUMB_LAST[file] = time.time()
        THUMB_Q.append(file)
        THUMB_CV.notify()


def thumb_worker():
    import stage_games
    node = shutil.which('node')
    while True:
        with THUMB_CV:
            while not THUMB_Q:
                THUMB_CV.wait()
            f = THUMB_Q.pop(0)
        png = THUMB_CACHE / (f + '.png')
        try:
            png.unlink(missing_ok=True)
            subprocess.run([node, str(HERE / 'render_game_thumbs.cjs'), f'http://127.0.0.1:{SERVE_PORT}', str(DIST)],
                           env={**os.environ, 'THUMB_FILE': f}, timeout=300, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                           creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            if png.is_file():
                stage_games.webp(png, DIST / thumb_rel(f))
                lg = THUMB_CACHE / (f + '.lg.png')
                if lg.is_file():
                    stage_games.webp(lg, DIST / (thumb_rel(f)[:-5] + '.lg.webp'))
            print('THUMB', f, 'ok' if png.is_file() else 'failed', flush=True)
        except Exception as e:   # a failed render only leaves the place without a thumbnail
            print('THUMB', f, 'error', e, flush=True)


CONVERT_SEM = threading.BoundedSemaphore(2)   # conversions are CPU-heavy: at most 2 at once


def convert_binary(body):
    """Binary '<roblox!' place -> 2008 XML via convert_binary_place.py in a subprocess (untrusted input, never executed). None on failure."""
    with tempfile.TemporaryDirectory() as td:
        src, dst = Path(td, 'in.rbxl'), Path(td, 'out.rbxl')
        src.write_bytes(body)
        try:
            subprocess.run([sys.executable, '-I', str(HERE / 'convert_binary_place.py'), str(src), str(dst)],
                           cwd=td, timeout=120, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                           creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            out = dst.read_bytes()
        except (OSError, subprocess.SubprocessError):
            return None
    return out if XML_PLACE.match(out[:200]) else None


# ---- server manager: one `node mp_server.cjs` child per running game (ports from a pool), idle ones reaped
POOL = range(8900, 8916)
MAX_SERVERS, IDLE_S = 6, 300
SERVERS = {}   # game file (or 'tc:<key>' for a Team Create edit server) -> {'proc', 'port', 'idle', ['tc']}  (idle = time.time() since 0 players, or None)
TC_IDLE_S, TC_SAVE_S = 600, 300   # Team Create: stop 10 min after the last editor leaves; autosave every 5 min
KEY = re.compile(r'^[a-f0-9]{32}$')
NAME = re.compile(r'^[A-Za-z0-9_ ]{1,20}$')
# Hard slurs only (owner, 2026-12-08): replaced by '#' in player names, place titles and chat. Matched on a lower-cased copy
# with digit/symbol look-alikes mapped 1:1 to letters, so spans line up with the original text. Same list as index.html.
_LEET = str.maketrans('013457@$!|', 'oieastasil')
SLUR = re.compile(r'(?<!s)n+[i!1y]+g+[e3a@4u]+[r]+s?|(?<!s)n+[i1!]+g+[g]+[a@4]+[hz]*s?|(?<!s)n+[i1!]+g+[g]+[u]+[h]+s?|f+[a@4]+g+[g]+[o0e3]+t+s?|'
                  r'\bf+[a@4]+g+s?\b|\bk+[i1y]+k+[e3]+s?\b|\bc+h+[i1]+n+k+s?\b|\bs+p+[i1]+c+k?s?\b|\bw+e+t+b+a+c+k+s?\b|'
                  r'\bc+o+o+n+s?\b|\bt+r+[a@4]+n+n+(y|i+e+)s?\b|\bb+e+a+n+e+r+s?\b|\bg+o+o+k+s?\b|\br+a+g+h+e+a+d+s?\b')


def clean(text):
    low = text.lower().translate(_LEET)
    out = list(text)
    for m in SLUR.finditer(low):
        out[m.start():m.end()] = '#' * (m.end() - m.start())
    return ''.join(out)


def owner_name(uid, d=None):
    u = (d or econ_load())['users'].get(uid) or {}
    return u.get('name') or 'user-' + owner_dir(uid)[:6]
# ---- Games tab: plays, votes (social.json) and the upload owner secret (economy.json users[uid].ownerHash)
SOCIAL = DATA / 'social.json'
SOCIAL_LOCK = threading.Lock()
MIN_PLAY_MS = 30_000     # vote no sooner than this after the first recorded play
VOTES_PER_IP = 3         # distinct uids whose votes count for one game from one address (uids are free to make)
TITLE_MAX, DESC_MAX = 60, 500


def sha(text):
    return hashlib.sha256(text.encode('utf-8', 'replace')).hexdigest()


def social_load():
    try:
        d = json.loads(SOCIAL.read_text(encoding='utf-8'))
    except FileNotFoundError:
        d = {}
    d.setdefault('salt', secrets.token_hex(16))   # addresses are stored only as salted hashes
    d.setdefault('plays', {})
    d.setdefault('votes', {})
    return d


def social_save(d):   # ponytail: whole-file rewrite per play/vote; sqlite if this file gets past a few MB
    SOCIAL.parent.mkdir(parents=True, exist_ok=True)
    tmp = SOCIAL.with_suffix('.tmp')
    tmp.write_text(json.dumps(d), encoding='utf-8')
    os.replace(tmp, SOCIAL)


def owner_ok(uid, secret, d=None):
    """True while the uid has no owner secret yet, or when the right one is presented."""
    h = ((d or econ_load())['users'].get(uid) or {}).get('ownerHash')
    return not h or secrets.compare_digest(h, sha(secret or ''))


def vote_counts(votes):
    return [sum(1 for v in votes.values() if v['v'] > 0), sum(1 for v in votes.values() if v['v'] < 0)]


def game_social(game, uid, secret):
    """Favorite count and the caller's own favorite / follow flags; uids are never sent."""
    with ECON_LOCK:
        mine_ok = bool(uid and UID.match(uid)) and owner_ok(uid, secret)
    with SOCIAL_LOCK:
        d = social_load()
    fav, follow = d.get('fav', {}).get(game, {}), d.get('follow', {}).get(game, {})
    return {'favorites': len(fav), 'fav': mine_ok and uid in fav, 'follow': mine_ok and uid in follow}


EVENT_UID = {}   # uid -> last event time; the server-wide cooldown lives in the Discord bot
EVENT_UID_COOLDOWN = 3600   # one event per player per hour, so one player cannot hold the shared slot


def event_bot_secret():
    try:
        for l in (ROOT / 'work/discord-bot/.env').read_text(encoding='utf-8').splitlines():
            if l.startswith('BOT_SECRET='):
                return l.split('=', 1)[1].strip()
    except OSError:
        pass
    return ''


def event_avatar(data):
    """The host's character render (a 112x140 PNG data URL from the page) -> '/event-av/<hash>.png', or '' if it is anything else."""
    m = re.fullmatch(r'data:image/png;base64,([A-Za-z0-9+/=]{1,60000})', data if isinstance(data, str) else '')
    if not m:
        return ''
    try:
        raw = base64.b64decode(m.group(1), validate=True)
    except ValueError:
        return ''
    if raw[:8] != b'\x89PNG\r\n\x1a\n' or raw[12:16] != b'IHDR' or int.from_bytes(raw[16:20], 'big') != 112 or int.from_bytes(raw[20:24], 'big') != 140:
        return ''
    name = hashlib.sha256(raw).hexdigest()[:16] + '.png'
    d = DIST / 'event-av'
    d.mkdir(exist_ok=True)
    (d / name).write_bytes(raw)
    return '/event-av/' + name


def event_post(uid, game, name, avatar=''):
    """Ask the Discord bot (127.0.0.1:8796) to post an event -> (reply, status)."""
    secret = os.environ.get('EVENT_BOT_SECRET') or event_bot_secret()
    if not secret:
        return {'error': 'events are not set up'}, 503
    wait = EVENT_UID.get(uid, 0) + EVENT_UID_COOLDOWN - time.time()
    if wait > 0:
        return {'error': 'you hosted an event recently', 'retry_after': int(wait)}, 429
    tidy = lambda s, n: clean(re.sub(r'[\x00-\x1f\x7f<>@`*_~|\\]', ' ', s)).strip()[:n]
    body = json.dumps({'game': game, 'host': tidy(name, 32) or 'Someone', 'icon': event_avatar(avatar)}).encode()
    rq = urllib.request.Request('http://127.0.0.1:8791/create', body, {'X-Secret': secret, 'Content-Type': 'application/json'})
    try:
        with urllib.request.urlopen(rq, timeout=15) as r:
            out, code = json.load(r), 200
    except urllib.error.HTTPError as e:
        try:
            out, code = json.load(e), e.code
        except ValueError:
            return {'error': 'event bot error'}, 502
    except OSError:
        return {'error': 'events are offline right now'}, 503
    if code == 200:
        EVENT_UID[uid] = time.time()
        EVENT_ACTIVE[game] = {'host': tidy(name, 32) or 'Someone', 'at': time.time()}   # Popular tab pins live events
        try: EVENT_FILE.write_text(json.dumps(EVENT_ACTIVE), encoding='utf8')
        except OSError: pass
    return out, code


EVENT_FILE = Path(__file__).with_name('events-active.json')   # survives a serve restart (bot cards outlive it)
try:
    EVENT_ACTIVE = json.loads(EVENT_FILE.read_text(encoding='utf8'))
except (OSError, ValueError):
    EVENT_ACTIVE = {}   # game file -> {host, at}; the bot closes a card after EVENT_HOURS (2)


def active_events():
    now = time.time()
    for g in [g for g, e in EVENT_ACTIVE.items() if now - e['at'] > 2 * 3600]:
        del EVENT_ACTIVE[g]
    return [{'game': g, 'host': e['host'], 'at': int(e['at'])} for g, e in EVENT_ACTIVE.items()]


def game_post(path, b, ip, secret):
    """POST /game/{play,vote,claim,edit,fav} -> (reply, status)."""
    uid, game = b.get('uid'), b.get('game') if isinstance(b.get('game'), str) else ''
    if not isinstance(uid, str) or not UID.match(uid):
        return {'error': 'bad uid'}, 400
    if uid_banned(uid):
        return {'error': 'forbidden'}, 403
    cap, window = {'/game/play': (60, 600), '/game/vote': (20, 60), '/game/claim': (120, 3600), '/game/edit': (20, 600), '/game/fav': (30, 60), '/game/event': (5, 600)}.get(path, (0, 1))
    if not cap:
        return {'error': 'not found'}, 404
    if ip_upload_limited(path + ' ' + ip, cap, window):
        return {'error': 'too many requests; try again later'}, 429
    # The uid is a 64-bit random value only its own browser was ever given, so it enrols the account once; from then on
    # everything that spends or changes the account needs the owner secret. The page makes the secret and stores it before
    # sending (a lost reply cannot lock the player out); only its hash is kept here.
    if path == '/game/claim':
        new = b.get('secret')
        if not (isinstance(new, str) and re.fullmatch('[a-f0-9]{64}', new)):
            new = secrets.token_hex(32)   # pages cached from before this change
        with ECON_LOCK:
            d = econ_load()
            u = user(d, uid)
            if not u.get('ownerHash'):
                u['ownerHash'] = sha(new)
                econ_save(d)
            elif not secrets.compare_digest(u['ownerHash'], sha(new)):
                return {'error': 'already claimed'}, 409
        return {'secret': new}, 200
    if path == '/game/edit':
        title, desc = b.get('title'), b.get('description')
        if not isinstance(title, str) or not isinstance(desc, str):
            return {'error': 'bad request'}, 400
        title = re.sub(r'[\x00-\x1f\x7f<>"\'&\\/]', ' ', title)
        title = clean(re.sub(r'\s+', ' ', title).strip()[:TITLE_MAX])
        desc = clean(re.sub(r'[\x00-\x09\x0b-\x1f\x7f\ud800-\udfff]', '', desc.replace('\r\n', '\n')).strip()[:DESC_MAX])
        if not title or is_tc({'file': '', 'title': title}):
            return {'error': 'that name is not allowed'}, 400
        with ECON_LOCK:
            d = econ_load()
            up = next((x for x in d['uploads'] if x['file'] == game and x['uid'] == uid and not is_tc(x)), None)
            # editing always needs the secret, so an unclaimed (possibly leaked) uid cannot edit
            if not up or not (d['users'].get(uid) or {}).get('ownerHash') or not owner_ok(uid, secret, d):
                return {'error': 'not the owner of this game'}, 403
            up['title'], up['description'] = title, desc
            econ_save(d)
            return upload_entry(up, d, uid), 200
    if game not in known_games():
        return {'error': 'unknown game'}, 404
    if path == '/game/fav':   # {uid, game, kind: 'fav'|'follow', on}: one per uid; a uid with an owner secret needs it
        kind, on = b.get('kind'), b.get('on')
        if kind not in ('fav', 'follow') or type(on) is not bool:
            return {'error': 'bad request'}, 400
        with ECON_LOCK:
            if not owner_ok(uid, secret):
                return {'error': 'this browser does not hold the owner key'}, 403
        with SOCIAL_LOCK:
            d = social_load()
            rows = d.setdefault(kind, {}).setdefault(game, {})
            who = sha(d['salt'] + ip)[:16]
            if on and uid not in rows and sum(1 for v in rows.values() if v == who) >= VOTES_PER_IP:
                return {'error': 'too many from this address for this game'}, 429
            if on:
                rows[uid] = who
            else:
                rows.pop(uid, None)
            social_save(d)
        return game_social(game, uid, secret), 200
    if path == '/game/event':   # {uid, game, token, name, avatar}: only someone who has played the game
        if not owner_ok(uid, secret):
            return {'error': 'this browser does not hold the owner key'}, 403
        with PRESENCE_LOCK:
            who = (PRESENCE.get(uid) or {}).get('name') or ''
        who = who or (b.get('name') if isinstance(b.get('name'), str) else '')
        if not who or re.match(r'guest\b', who, re.I):
            return {'error': "guests can't host events; pick a username first"}, 403
        tok = b.get('token') if isinstance(b.get('token'), str) else ''
        with SOCIAL_LOCK:
            pl = social_load()['plays'].get(uid + '|' + game)
        if not pl or not secrets.compare_digest(pl['h'], sha(tok)):
            return {'error': 'play this game before hosting an event'}, 403
        return event_post(uid, game, who, b.get('avatar'))
    if not owner_ok(uid, secret):
        return {'error': 'this browser does not hold the owner key'}, 403
    token = b.get('token') if isinstance(b.get('token'), str) else ''
    key = uid + '|' + game
    with SOCIAL_LOCK:
        d = social_load()
        play = d['plays'].get(key)
        if path == '/game/play':
            if play:   # only the browser that got the token keeps it: a known uid is not enough to vote as that player
                return ({'token': token}, 200) if secrets.compare_digest(play['h'], sha(token)) else ({'error': 'already recorded'}, 409)
            token = secrets.token_hex(16)
            d['plays'][key] = {'h': sha(token), 't': now_ms()}
            social_save(d)
            return {'token': token}, 200
        vote = b.get('vote')
        if type(vote) is not int or vote not in (-1, 0, 1):
            return {'error': 'bad vote'}, 400
        if not play or not secrets.compare_digest(play['h'], sha(token)):
            return {'error': 'play this game before voting'}, 403
        wait = play['t'] + MIN_PLAY_MS - now_ms()
        if wait > 0:
            return {'error': 'play a little longer before voting (%d s)' % (wait // 1000 + 1)}, 403
        votes = d['votes'].setdefault(game, {})
        who = sha(d['salt'] + ip)[:16]
        if vote and uid not in votes and sum(1 for v in votes.values() if v['ip'] == who) >= VOTES_PER_IP:
            return {'error': 'too many votes from this address for this game'}, 429
        if vote:
            votes[uid] = {'v': vote, 'ip': who}
        else:
            votes.pop(uid, None)
        social_save(d)
        up, down = vote_counts(votes)
        return {'up': up, 'down': down, 'mine': vote}, 200


# ---- Games tab: creator avatar (GET /game/creator?game=<file>). Uploads: the avatar the player's page saved (POST /name).
# Library places: the creator's public Roblox avatar. Only the three fixed Roblox API hosts are called; the sole variable
# parts are numeric ids and, in a JSON body, an owner name taken from games.json (never from the request).
CREATOR_CACHE = DATA / 'creator-cache.json'
CREATOR_LOCK = threading.Lock()
CREATOR_TTL, CREATOR_MISS_TTL = 7 * 86400_000, 3600_000
ROBLOX_NAME = re.compile(r'^[A-Za-z0-9_ .]{3,20}$')
LOOK_URL = re.compile(r'^[A-Za-z0-9_.:/-]{0,200}$')
BODY_KEYS = ('headColorId', 'leftArmColorId', 'rightArmColorId', 'torsoColorId', 'leftLegColorId', 'rightLegColorId')


def clean_look(a):
    """A page-supplied avatar reduced to brick color numbers and catalog urls; None when malformed."""
    if not isinstance(a, dict):
        return None
    colors, hats = a.get('colors'), a.get('hats')
    if not (isinstance(colors, list) and len(colors) == 6 and all(type(c) is int and 0 <= c < 2000 for c in colors)):
        return None
    ok = lambda v: isinstance(v, str) and bool(LOOK_URL.match(v))
    look = {'colors': colors, 'hats': [h for h in hats[:5] if ok(h) and h] if isinstance(hats, list) else []}
    for k in ('shirt', 'pants', 'tshirt', 'face'):
        look[k] = a[k] if ok(a.get(k)) else ''
    return look


def roblox_json(url, body=None):
    req = urllib.request.Request(url, data=None if body is None else json.dumps(body).encode(),
                                 headers={'Content-Type': 'application/json', 'User-Agent': 'avatar-cache/1'})
    with urllib.request.urlopen(req, timeout=6) as r:
        return json.loads(r.read(1 << 20))


def roblox_look(name):
    """The public avatar of the Roblox user with this name, mapped onto our catalog; None when there is no such user."""
    found = roblox_json('https://users.roblox.com/v1/usernames/users', {'usernames': [name], 'excludeBannedUsers': False})['data']
    if not found:
        return None
    av = roblox_json('https://avatar.roblox.com/v1/users/%d/avatar' % int(found[0]['id']))
    look = {'colors': [int(av['bodyColors'][k]) for k in BODY_KEYS], 'hats': [], 'shirt': '', 'pants': '', 'tshirt': '', 'face': ''}
    try:
        cat = json.loads((DIST / 'avatar_catalog.json').read_text(encoding='utf-8'))
    except (OSError, ValueError):
        cat = {}
    by_name = {k: {str(i.get('name', '')).casefold(): i.get('url', '') for i in cat.get(k, [])}
               for k in ('hats', 'shirts', 'pants', 'tshirts', 'faces')}
    kinds = {2: 'tshirts', 8: 'hats', 11: 'shirts', 12: 'pants', 18: 'faces', **{n: 'hats' for n in range(41, 48)}}
    for a in av.get('assets', []):
        kind = kinds.get((a.get('assetType') or {}).get('id'))
        if not kind:
            continue
        url = by_name[kind].get(str(a.get('name', '')).casefold())
        if kind == 'hats':
            if url and len(look['hats']) < 5:
                look['hats'].append(url)
        elif url:
            look[kind.rstrip('s') if kind != 'pants' else 'pants'] = url
        elif kind == 'tshirts':   # a t-shirt's thumbnail is its graphic (clothing templates are not public)
            try:
                img = roblox_json('https://thumbnails.roblox.com/v1/assets?assetIds=%d&size=420x420&format=Png' % int(a['id']))['data'][0]
                u = urllib.parse.urlparse(img.get('imageUrl') or '')
                if img.get('state') == 'Completed' and u.scheme == 'https' and (u.hostname or '').endswith('.rbxcdn.com'):
                    look['tshirtImage'] = u.geturl()
            except (OSError, ValueError, KeyError, IndexError):
                pass
    return look


def creator_look(game, ip):
    """-> {source: 'banland'|'roblox'|'default', look?, extra?}"""
    with ECON_LOCK:
        d = econ_load()
    up = next((u for u in d['uploads'] if u['file'] == game), None)
    if up:
        look = (d['users'].get(up['uid']) or {}).get('avatar')
        if not look:
            return {'source': 'default'}
        extra = {}   # the player's own uploaded shirt/pants are not in the shared catalog
        for it in avatar_uploads_for(up['uid']):
            k = str(it.get('kind', '')).rstrip('s')
            if k in ('shirt', 'pant') and it.get('url') in (look['shirt'], look['pants']):
                extra.setdefault('shirts' if k == 'shirt' else 'pants', []).append(it)
        return {'source': 'banland', 'look': look, 'extra': extra}
    try:
        g = next(g for g in json.loads((DIST / 'games.json').read_text(encoding='utf-8')) if g.get('file') == game)
    except (OSError, ValueError, StopIteration):
        return {'source': 'default'}
    name = str(g.get('owner') or '')
    if not ROBLOX_NAME.match(name):
        return {'source': 'default'}
    key = name.casefold()
    with CREATOR_LOCK:
        try:
            cache = json.loads(CREATOR_CACHE.read_text(encoding='utf-8'))
        except (OSError, ValueError):
            cache = {}
    hit = cache.get(key)
    if not hit or now_ms() - hit['t'] > (CREATOR_TTL if hit['look'] else CREATOR_MISS_TTL):
        if ip_upload_limited('creator ' + ip, 60, 600):
            return {'source': 'default'}
        try:
            look, t = roblox_look(name), now_ms()
        except (OSError, ValueError, KeyError, TypeError):   # API down: keep the stale look, retry after the miss TTL
            look, t = (hit or {}).get('look'), now_ms() - (CREATOR_TTL - CREATOR_MISS_TTL if (hit or {}).get('look') else 0)
        hit = {'t': t, 'look': look}
        with CREATOR_LOCK:
            try:
                cache = json.loads(CREATOR_CACHE.read_text(encoding='utf-8'))
            except (OSError, ValueError):
                cache = {}
            cache[key] = hit
            CREATOR_CACHE.parent.mkdir(parents=True, exist_ok=True)
            tmp = CREATOR_CACHE.with_suffix('.tmp')
            tmp.write_text(json.dumps(cache), encoding='utf-8')
            os.replace(tmp, CREATOR_CACHE)
    return {'source': 'roblox', 'look': hit['look']} if hit['look'] else {'source': 'default'}


# ---- People tab: in-memory presence (page heartbeat POST /presence, ~25 s) + GET /people. Replies carry names and looks only:
# never a uid, address, owner secret or hash. A profile page later needs a random public id per user (users[uid]['pid']).
PRESENCE = {}   # uid -> {t, ip, name, look, game, mode}
PRESENCE_LOCK = threading.Lock()
PRESENCE_TTL, PRESENCE_MAX, PRESENCE_PER_IP, PEOPLE_OFFLINE_MAX = 90, 500, 8, 200
PRESENCE_MODES = ('menu', 'play', 'solo', 'studio')


def presence_prune(now):
    for k in [k for k, p in PRESENCE.items() if now - p['t'] > PRESENCE_TTL]:
        del PRESENCE[k]


def presence_post(b, ip):
    """POST /presence {uid, name, avatar, game, mode} or {uid, bye:true} -> (reply, status)."""
    uid = b.get('uid')
    if not isinstance(uid, str) or not UID.match(uid):
        return {'error': 'bad uid'}, 400
    if uid_banned(uid):
        return {'error': 'forbidden'}, 403
    if ip_upload_limited('presence ' + ip, 300, 600):
        return {'error': 'too many requests; try again later'}, 429
    if b.get('bye'):
        with PRESENCE_LOCK:
            if (PRESENCE.get(uid) or {}).get('ip') == ip:
                del PRESENCE[uid]
        return {'ok': True}, 200
    name = b.get('name')
    name = name.strip() if isinstance(name, str) else ''
    if not NAME.match(name) or name_banned(name):
        return {'error': 'bad name'}, 400
    game, mode = b.get('game'), b.get('mode')
    now = time.time()
    with PRESENCE_LOCK:
        presence_prune(now)
        if uid not in PRESENCE and (len(PRESENCE) >= PRESENCE_MAX or
                                    sum(1 for p in PRESENCE.values() if p['ip'] == ip) >= PRESENCE_PER_IP):
            return {'error': 'too many players'}, 429
        PRESENCE[uid] = {'t': now, 'ip': ip, 'name': clean(name), 'look': clean_look(b.get('avatar')),
                         'game': game[:200] if isinstance(game, str) else '', 'mode': mode if mode in PRESENCE_MODES else 'menu'}
    return {'ok': True}, 200


def public_titles():
    """file -> title of the games anyone may see (library + published uploads; never Team Create working copies)."""
    out = {}
    try:
        out = {g['file']: str(g.get('title', '')) for g in json.loads((DIST / 'games.json').read_text(encoding='utf-8'))
               if g.get('supported')}
    except (OSError, ValueError, KeyError, TypeError, AttributeError):
        pass
    with ECON_LOCK:
        d = econ_load()
    out.update({u['file']: u['title'] for u in d['uploads'] if not is_tc(u)})
    return out, d


def people():
    """GET /people -> [{name, online, mode, game, title, look}], online first."""
    titles, d = public_titles()
    with PRESENCE_LOCK:
        presence_prune(time.time())
        live = {k: dict(v) for k, v in PRESENCE.items()}
    with BANS_LOCK:
        bans = ban_load()
    bad_uids = {norm_uid(x) for x in bans['uids'] + bans['shadow_uids']}
    bad_names = {norm_name(x) for x in bans['names'] + bans['shadow_names']}
    on, off = [], []
    for uid in set(live) | {k for k, u in d['users'].items() if u.get('name')}:
        u, p = d['users'].get(uid) or {}, live.get(uid)
        # a uid with an owner secret keeps its saved name and look: a heartbeat (uid only) cannot rename it
        saved = u if u.get('ownerHash') else {}
        name = str(saved.get('name') or (p or {}).get('name') or u.get('name') or '')[:20]
        if not name or uid in bad_uids or norm_name(name) in bad_names:
            continue
        look = saved.get('avatar') or (p or {}).get('look') or u.get('avatar')
        if look:   # custom shirt/pants file names embed part of the owner's uid (avatar_upload): never send them
            look = {k: '' if isinstance(v, str) and '/custom_' in v else v for k, v in look.items()}
        e = {'name': clean(name), 'online': bool(p), 'mode': '', 'game': '', 'title': '', 'look': look}
        if p:
            e['mode'] = p['mode']
            if p['game'] in titles:
                e['game'], e['title'] = p['game'], clean(titles[p['game']])[:60]
        if re.match(r'guest\b', e['name'], re.I) and not (e['game'] and e['mode'] != 'menu'):
            continue   # guests are listed only while they play
        (on if p else off).append(e)
    key = lambda e: e['name'].casefold()
    on.sort(key=lambda e: (e['mode'] != 'play', key(e)))
    off.sort(key=key)   # ponytail: no last-seen (would rewrite the ledger per heartbeat); by name, first 200
    return on + off[:PEOPLE_OFFLINE_MAX]


SERVERS_LOCK = threading.Lock()
START_LOCK = threading.Lock()   # ponytail: one start at a time (<= 60 s each); per-game locks if starts get contended


def relay_players(port, timeout=0.7):
    try:
        with urllib.request.urlopen(f'http://127.0.0.1:{port}/players', timeout=timeout) as r:
            return json.loads(r.read()).get('players', 0)
    except (OSError, ValueError):
        return None


def known_games():
    files = set()
    try:
        files |= {g['file'] for g in json.loads((DIST / 'games.json').read_text(encoding='utf-8')) if g.get('supported')}
    except (OSError, ValueError, KeyError, TypeError):
        pass
    with ECON_LOCK:
        files |= {u['file'] for u in econ_load()['uploads']}
    return files


def port_free(p):
    with socket.socket() as s:
        try:
            s.bind(('0.0.0.0', p))
            return True
        except OSError:
            return False


def tc_save_bytes(s):
    """The edit server's place (mp_server.cjs GET /save, DataModel::save) or None."""
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{s['port']}/save?key={s['tc']['key']}", timeout=60) as r:
            data = r.read()
    except OSError:
        return None
    return data if XML_PLACE.match(data[:200]) else None


def tc_autosave(s):
    """Write the shared place over the host's upload (the session's file), so the work survives the session."""
    data = tc_save_bytes(s)
    if data is None:
        return False
    path = DIST / s['tc']['file']
    changed = not path.is_file() or path.read_bytes() != data   # thumbnail only re-renders after real edits
    tmp = path.with_suffix('.tmp')
    tmp.write_bytes(data)
    os.replace(tmp, path)
    with ECON_LOCK:
        d = econ_load()
        for u in d['uploads']:
            if u['file'] == s['tc']['file']:
                u['bytes'] = len(data)
        econ_save(d)
    s['tc']['saved'] = time.time()
    print('TEAMCREATE autosave', s['tc']['file'], len(data), flush=True)
    if changed:
        queue_thumb(s['tc']['file'], every=9000)   # owner: at most every 2.5 h, and only when the place changed
    return True


def stop_server(game):
    s = SERVERS.pop(game, None)
    if s:
        if 'tc' in s and s['proc'].poll() is None:
            tc_autosave(s)   # last save before the session's process (and its key) goes away
        s['proc'].terminate()
        print('SERVER stop', game, s['port'], flush=True)


def reaper():
    while True:
        time.sleep(15)
        with SERVERS_LOCK:
            for game, s in list(SERVERS.items()):
                if 'self' in s:   # browser-hosted: selfhost_watch
                    continue
                if s['proc'].poll() is not None:
                    SERVERS.pop(game, None)
                    continue
                n = relay_players(s['port'])
                if n:
                    s['idle'] = None
                elif n == 0:
                    s['idle'] = s['idle'] or time.time()
                    if time.time() - s['idle'] > (TC_IDLE_S if 'tc' in s else IDLE_S):
                        stop_server(game)
                        continue
                if 'tc' in s and time.time() - s['tc']['saved'] > TC_SAVE_S:
                    tc_autosave(s)


def start_server(game, slot=None, extra=(), tc=None, ready_mark=b'Started network server', selfhost=None):
    """-> (status, body). Reuses a running server for the game; 503 when the pool/cap is full.
    Team Create: slot 'tc:<key>', extra = mp_server.cjs --mode edit --key, tc = session record."""
    slot = slot or game
    with START_LOCK:
        with SERVERS_LOCK:
            s = SERVERS.get(slot)
            if s and s['proc'].poll() is None:
                return 200, {'port': s['port'], 'game': game, 'self': 'self' in s}
            SERVERS.pop(slot, None)
            if len(SERVERS) >= MAX_SERVERS:
                return 503, {'error': 'server limit reached, try again later'}
            used = {x['port'] for x in SERVERS.values()}
            port = next((p for p in POOL if p not in used and port_free(p)), None)
            node = shutil.which('node')
            if port is None or not node:
                return 503, {'error': 'no free server port' if node else 'node not found'}
            LOGS.mkdir(parents=True, exist_ok=True)
            logp = LOGS / f'mp-{port}.log'
            logp.write_bytes(b'')
            log = open(logp, 'ab')
            proc = subprocess.Popen([node, str(HERE / 'mp_server.cjs'), '--map', game, '--port', str(port), *extra],
                                    env={**os.environ, 'MP_BUILD': str(DIST)}, stdout=log, stderr=log, stdin=subprocess.DEVNULL,
                                    creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            SERVERS[slot] = {'proc': proc, 'port': port, 'idle': time.time()}
            if tc:
                SERVERS[slot]['tc'] = tc
            if selfhost:
                SERVERS[slot]['self'] = selfhost
            print('SERVER start', game, port, 'self-hosted' if selfhost else '', flush=True)
        ready = lambda: ready_mark in logp.read_bytes()   # the relay answers before the headless game has loaded
        for _ in range(240):   # wasm load + place parse: up to 60 s
            if proc.poll() is not None or ready():
                break
            time.sleep(0.25)
        if proc.poll() is not None or not ready():
            with SERVERS_LOCK:
                if SERVERS.get(slot, {}).get('proc') is proc:
                    SERVERS.pop(slot)['proc'].terminate()
            return 503, {'error': 'server failed to start'}
        return 200, {'port': port, 'game': game, 'self': bool(selfhost)}


# ---- browser self-hosting: a relay-only mp_server.cjs per hosted game; the host tab's Worker is the game server
SELF_SLOW_SPS, SELF_GRACE_S, SELF_BEAT_S = 25, 10, 20   # slow for 10 s, or no heartbeat for 20 s (a loading page can stall its timers)
FELL_BACK = {}   # game -> time a browser host was replaced: claims within 60 s join the Node server instead of hosting again


def selfhost_claim(game):
    with SERVERS_LOCK:
        busy = game in SERVERS or time.time() - FELL_BACK.get(game, 0) < 60
    if busy:   # someone hosts it (Node or a tab), or a tab host just left: join that / the Node fallback
        return start_server(game)
    token = secrets.token_hex(16)
    code, out = start_server(game, extra=['--relay-only', '--host-token', token], ready_mark=b'relay-only',
                             selfhost={'token': token, 'beat': time.time(), 'slow': None, 'players': 0})
    if code == 200 and out.get('self'):
        with SERVERS_LOCK:
            mine = SERVERS.get(game, {}).get('self', {}).get('token') == token
        if mine:   # a racing claim that reused this relay gets no token: it joins
            out['token'] = token
    return code, out


def selfhost_get(game, token):
    """The live self-hosted record of game when token is its host token (call under SERVERS_LOCK), else None."""
    s = SERVERS.get(game) if isinstance(game, str) else None
    ok = s and 'self' in s and isinstance(token, str) and secrets.compare_digest(token, s['self']['token'])
    return s if ok else None


def selfhost_fallback(game, s, why):
    """Stop the tab-hosted relay (its players' sockets close and their pages reload) and start the Node server instead."""
    with SERVERS_LOCK:
        if SERVERS.get(game) is not s:
            return
        SERVERS.pop(game)
        FELL_BACK[game] = time.time()
    s['proc'].terminate()
    print('SELFHOST fallback', game, why, 'players', s['self']['players'], flush=True)
    if s['self']['players'] > 1 or why == 'slow':   # someone besides the host's own client is (or may be) playing
        threading.Thread(target=start_server, args=(game,), daemon=True).start()


def selfhost_watch():
    while True:
        time.sleep(2)
        with SERVERS_LOCK:
            items = [(g, s) for g, s in SERVERS.items() if 'self' in s]
        for g, s in items:
            h, now, gone = s['self'], time.time(), s['proc'].poll() is not None   # the relay exits when the host's socket closes
            n = None if gone else relay_players(s['port'])
            if n is not None:
                h['players'] = n
            why = 'host left' if gone else 'no heartbeat' if now - h['beat'] > SELF_BEAT_S else \
                'slow' if h['slow'] and now - h['slow'] > SELF_GRACE_S else None
            if why:
                selfhost_fallback(g, s, why)


TC_KEYS = DATA / 'tc-keys.json'   # {key: {uid, name, file}}: invite links outlive serve.py restarts and idle stops
TC_KEYS_LOCK = threading.Lock()


def tc_keys(update=None):
    """Read the saved invite keys; update(d) edits them in place and saves."""
    with TC_KEYS_LOCK:
        d = json.loads(TC_KEYS.read_text('utf-8')) if TC_KEYS.is_file() else {}
        if update:
            update(d)
            TC_KEYS.write_text(json.dumps(d, indent=1), encoding='utf-8')
        return d


def tc_revive(key):
    """A saved invite key whose server is gone (restart, idle stop): start its edit server again on the autosaved place."""
    rec = tc_keys().get(key) if isinstance(key, str) and KEY.match(key) else None
    if not rec or not (DIST / rec['file']).is_file():
        return None
    tc = {'key': key, 'uid': rec['uid'], 'name': rec['name'], 'file': rec['file'], 'saved': time.time()}
    code, _ = start_server(rec['file'], 'tc:' + key, ['--mode', 'edit', '--key', key], tc)
    print('TEAMCREATE revive', rec['file'], code, flush=True)
    with SERVERS_LOCK:
        return tc_session(key)


def tc_session(key):
    """Live Team Create server record for an invite key (call under SERVERS_LOCK), or None."""
    s = SERVERS.get('tc:' + key) if isinstance(key, str) and KEY.match(key) else None
    return s if s and s['proc'].poll() is None else None


def tc_start(uid, game, name):
    """POST /teamcreate/start: an edit server (mp_server.cjs --mode edit) on the host's own upload of the game, with a new
    random invite key. A game that is not already the host's upload is copied into their uploads first (the autosave target)."""
    with SERVERS_LOCK:
        mine = [(k, s) for k, s in SERVERS.items() if 'tc' in s and s['tc']['uid'] == uid and s['proc'].poll() is None]
    for k, s in mine:
        if s['tc']['file'] == game:
            return 200, {'key': s['tc']['key'], 'port': s['port'], 'game': game}
    for k, s in mine:   # one shared place per host: sharing another ends the old session (saved first) and its link
        with SERVERS_LOCK:
            stop_server(k)
        tc_keys(lambda d: d.pop(s['tc']['key'], None))
        print('TEAMCREATE replaced', s['tc']['file'], flush=True)
    with ECON_LOCK:
        d = econ_load()
        if not any(u['file'] == game and u['uid'] == uid for u in d['uploads']):
            if sum(1 for x in d['uploads'] if x['uid'] == uid) >= MAX_UPLOADS_PER_UID:
                return 429, {'error': 'upload limit reached (20 per user); Team Create saves into your uploads'}
            src = DIST / game
            title = re.sub(r'[^A-Za-z0-9 _-]+', ' ', Path(game).stem)[:40].strip() or 'Place'
            rel = f'games/uploads/{owner_dir(uid)}/{re.sub(r"[^a-z0-9]+", "-", title.lower()).strip("-")[:40] or "place"}-tc-{secrets.token_hex(3)}.rbxl'
            (DIST / rel).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, DIST / rel)
            d['uploads'].append({'uid': uid, 'title': title + ' (Team Create)', 'file': rel, 'bytes': src.stat().st_size,
                                 'format': 'xml', 'time': now_ms(), 'tc': True})
            econ_save(d)
            game = rel
    for k, rec in tc_keys().items():   # this host already has a link for this place: the same link comes back
        if rec['uid'] == uid and rec['file'] == game:
            r = tc_revive(k)
            if r:
                return 200, {'key': k, 'port': r['port'], 'game': game}
    key = secrets.token_hex(16)
    tc = {'key': key, 'uid': uid, 'name': name, 'file': game, 'saved': time.time()}
    code, out = start_server(game, 'tc:' + key, ['--mode', 'edit', '--key', key], tc)
    if code == 200:
        out['key'] = key
        tc_keys(lambda d: d.update({key: {'uid': uid, 'name': name, 'file': game}}))
        print('TEAMCREATE start', game, out['port'], flush=True)
    return code, out


def stop_all():
    for s in list(SERVERS.values()):
        s['proc'].terminate()


atexit.register(stop_all)   # ponytail: children outlive a hard kill of serve.py on Windows; job object if that bites


# ---- gzip: places are XML (60 MB -> 1.4 MB) and the engine compresses ~3x; browsers decompress Content-Encoding themselves.
GZ_CACHE = ROOT / 'work/wasm-client/gz-cache'
GZ_EXT = {'.wasm', '.data', '.js', '.json', '.html', '.rbxl', '.rbxlx', '.rbxm', '.rbxmx', '.xml', '.lua', '.mesh', '.css'}


try:
    import brotli   # optional: ~25% smaller than gzip on the engine .wasm
except ImportError:
    brotli = None
BR_BUSY, BR_LOCK = set(), threading.Lock()


def br_file(src, st):
    """-> brotli-11 copy of src, or None while it is built in the background (q11 takes seconds to a minute on the .wasm)."""
    import hashlib
    out = GZ_CACHE / (hashlib.sha1(f'{src}|{st.st_size}|{st.st_mtime_ns}'.encode()).hexdigest() + '.br')
    if out.is_file():
        return out

    def build():
        with BR_LOCK:   # one at a time: q11 is heavy
            GZ_CACHE.mkdir(parents=True, exist_ok=True)
            tmp = out.with_suffix('.br.tmp')
            tmp.write_bytes(brotli.compress(Path(src).read_bytes(), quality=11))
            os.replace(tmp, out)
        BR_BUSY.discard(out)
    if out not in BR_BUSY:
        BR_BUSY.add(out)
        threading.Thread(target=build, daemon=True).start()
    return None


def gz_file(src, st):
    """-> path of a gzip copy of src, made once per (path, size, mtime); kept in GZ_CACHE (the served dir stays untouched)."""
    import hashlib
    key = hashlib.sha1(f'{src}|{st.st_size}|{st.st_mtime_ns}'.encode()).hexdigest()
    out = GZ_CACHE / (key + '.gz')
    if not out.is_file():
        import gzip
        GZ_CACHE.mkdir(parents=True, exist_ok=True)
        tmp = out.with_suffix(f'.{threading.get_ident()}.tmp')
        with open(src, 'rb') as fi, gzip.open(tmp, 'wb', compresslevel=6) as fo:
            shutil.copyfileobj(fi, fo, 1 << 20)
        os.replace(tmp, out)
    return out


# ---- /mp/<port>/...: game servers (mp_server.cjs relay 8796 and the POOL ports) through this one origin, so an https site
# (Cloudflare tunnel) reaches them as wss://host/mp/<port>/mp and https://host/mp/<port>/players. Only those ports.
mimetypes.add_type('image/webp', '.webp')
mimetypes.add_type('application/wasm', '.wasm')
MP_PATH = re.compile(r'^/mp/(\d+)(/.*)?$')
# Page URLs (the page reads its own route): /solo/<game>, /play/<game>, /play, /studio/<game>, /studio, /team/<key>
ROUTE = re.compile(r'^/(?:(?:solo|play|studio)(?:/[A-Za-z0-9_%.-]+)?/?|team/[a-f0-9]{32})(?:\?.*)?$')


DEFAULT_OG_THUMB = 'games/thumbs/2006/2006M_-_Crossroads.rbxl.lg.webp'


def _slug_part(t):
    import unicodedata
    s = unicodedata.normalize('NFKD', str(t or '')).lower()
    return re.sub(r'^_+|_+$', '', re.sub(r'[^a-z0-9]+', '_', s))


def _resolve_game_for_og(arg):
    """Resolve a URL slug or games/<key> to a game metadata dict (same slug order as index.html)."""
    if not arg:
        return None
    arg = urllib.parse.unquote(arg).strip().lower()
    try:
        games = list(json.loads((DIST / 'games.json').read_text(encoding='utf-8')))
    except Exception:
        games = []
    with ECON_LOCK:
        d = econ_load()
        for u in d.get('uploads', []):
            if not is_tc(u):
                games.append(upload_entry(u, d))
    taken = set()
    for g in games:
        base = _slug_part(g.get('title')) or 'place'
        own = _slug_part(g.get('owner'))
        cands = [base]
        if own:
            cands.append(base + '_' + own)
        yr = _slug_part(g.get('year'))
        cands.append(base + ('_' + own if own else '') + ('_' + yr if yr else ''))
        slug = next((c for c in cands if c and c not in taken), None)
        n = 2
        while not slug:
            if f'{base}_{n}' not in taken:
                slug = f'{base}_{n}'
            n += 1
        taken.add(slug)
        key = str(g.get('file', '')).removeprefix('games/').removesuffix('.rbxl').lower()
        if slug == arg or key == arg:
            return g
    return None


def _og_thumb_url(origin, file_rel):
    """Return absolute https URL of the large .lg.webp (or .webp) thumb for file_rel, else Crossroads."""
    if file_rel and file_rel.startswith('games/'):
        sub = file_rel[6:]
        for suf in ('.lg.webp', '.webp'):
            rel = 'games/thumbs/' + sub + suf
            if (DIST / rel).is_file():
                return origin + '/' + urllib.parse.quote(rel)
    return origin + '/' + urllib.parse.quote(DEFAULT_OG_THUMB)


def _og_desc(g, fallback):
    desc = (g.get('description') or '').strip() if g else ''
    if not desc and g:
        try:
            gi = json.loads((DATA / 'gameinfo' / 'gameinfo.json').read_text(encoding='utf-8')).get(g.get('file', ''))
            if gi and gi.get('description'):
                desc = str(gi['description']).strip()
        except Exception:
            pass
    desc = re.sub(r'\s+', ' ', desc or fallback).strip()
    return desc[:240]


def build_og_tags(raw_path, host):
    """Open Graph + Twitter card meta tags for Discord embeds across /, /play, /solo, /studio, /team."""
    import html as _html
    proto = 'http' if host.startswith(('127.0.0.1', 'localhost')) else 'https'
    origin = f'{proto}://{host}'
    path = urllib.parse.urlparse(raw_path).path.rstrip('/') or '/'
    m = re.match(r'^/(solo|play|studio|team)(?:/([^/]+))?$', path)
    title = 'Banland — Classic 2008 ROBLOX'
    desc = 'Play classic 2008 ROBLOX places in your browser — Crossroads and hundreds more.'
    img = origin + '/' + urllib.parse.quote(DEFAULT_OG_THUMB)
    if m:
        kind, arg = m.group(1), m.group(2) or ''
        if kind == 'team':
            title = 'Team Create — Banland Studio'
            desc = 'Join a live collaborative 2008 ROBLOX Studio session on Banland.'
            with SERVERS_LOCK:
                s = tc_session(arg)
            if s and s.get('tc'):
                f = s['tc'].get('file', '')
                img = _og_thumb_url(origin, f)
                host_name = s['tc'].get('host') or ''
                if host_name:
                    desc = f'Join {host_name}\'s live 2008 ROBLOX Studio Team Create session on Banland.'
        elif kind == 'studio' and not arg:
            title = 'Banland Studio'
            desc = 'Build and script classic 2008 ROBLOX places right in your browser.'
        elif kind == 'play' and not arg:
            title = 'Crossroads — Banland'
            desc = 'Join the live Crossroads multiplayer server on Banland.'
        else:
            g = _resolve_game_for_og(arg)
            if g:
                gtitle = g.get('title') or 'Place'
                owner = g.get('owner') or ''
                by = f' by {owner}' if owner else ''
                if kind == 'studio':
                    title = f'{gtitle} — Banland Studio'
                    desc = _og_desc(g, f'Edit {gtitle}{by} in 2008 ROBLOX Studio on Banland.')
                elif kind == 'solo':
                    title = f'{gtitle} (Play Solo) — Banland'
                    desc = _og_desc(g, f'Play {gtitle}{by} solo on Banland.')
                else:
                    title = f'{gtitle} — Banland'
                    desc = _og_desc(g, f'Play {gtitle}{by} on Banland.')
                img = _og_thumb_url(origin, g.get('file', ''))
    esc = lambda v: _html.escape(str(v), quote=True)
    url = origin + (path if path != '/' else '/')
    return (
        f'\n<meta property="og:site_name" content="Banland">'
        f'\n<meta property="og:type" content="website">'
        f'\n<meta property="og:url" content="{esc(url)}">'
        f'\n<meta property="og:title" content="{esc(title)}">'
        f'\n<meta property="og:description" content="{esc(desc)}">'
        f'\n<meta property="og:image" content="{esc(img)}">'
        f'\n<meta name="twitter:card" content="summary_large_image">'
        f'\n<meta name="twitter:title" content="{esc(title)}">'
        f'\n<meta name="twitter:description" content="{esc(desc)}">'
        f'\n<meta name="twitter:image" content="{esc(img)}">'
        f'\n<meta name="theme-color" content="#cc2222">'
    )


UI_FILES = ('studio/studio.js', 'studio/studio.css', 'studio/menu.json', 'studio/meta.json', 'script_compat.js', 'avatar3d.js', 'postfx.js', 'host_worker.js', 'index.html')


_HASH16 = {}


def file_hash16(p):
    """sha256[:16] of file p (engine.json hash), cached per (path, size, mtime); '' when missing."""
    import hashlib
    try:
        st = os.stat(p)
    except OSError:
        return ''
    k = (p, st.st_size, st.st_mtime_ns)
    if k not in _HASH16:
        h = hashlib.sha256()
        with open(p, 'rb') as f:
            for blk in iter(lambda: f.read(1 << 20), b''):
                h.update(blk)
        _HASH16[k] = h.hexdigest()[:16]
    return _HASH16[k]


def read_stamp():
    try:
        return (DIST / 'build.txt').read_text(encoding='ascii').strip()
    except OSError:
        return None


def ui_stamp():
    # Newest page-script mtime: the suffix of the served build stamp, so page scripts reload when they change.
    return max((int((DIST / f).stat().st_mtime) for f in UI_FILES if (DIST / f).is_file()), default=0)


class Handler(http.server.SimpleHTTPRequestHandler):
    def setup(self):
        super().setup()
        self.connection.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)   # headers+body go out as separate sends: Nagle + delayed ACK = ~200 ms per request

    def send_json(self, obj, code=200):
        data = json.dumps(obj).encode()
        self.send_response(code)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Content-Length', str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def read_body(self, limit):
        """Request body (Content-Length or chunked: cloudflared forwards browser HTTP/2 bodies chunked); None when over limit.
        Unread body bytes would make Windows reset the connection (the tunnel then answers 502)."""
        if 'chunked' in (self.headers.get('Transfer-Encoding') or '').lower():
            out = bytearray()
            while True:
                size = int(self.rfile.readline().split(b';')[0].strip() or b'0', 16)
                if size == 0:
                    while self.rfile.readline().strip():   # trailers, then the blank line
                        pass
                    return bytes(out) if len(out) <= limit else None
                out += self.rfile.read(size)
                self.rfile.readline()
                if len(out) > limit:
                    self.close_connection = True
                    return None
        n = int(self.headers.get('Content-Length') or 0)
        if n > limit:
            self.close_connection = True
            return None
        return self.rfile.read(n) if n > 0 else b''

    def body_json(self):
        try:
            d = json.loads(self.read_body(65536) or b'{}')
        except ValueError:
            return {}
        return d if isinstance(d, dict) else {}

    def proxy_mp(self):
        if ip_banned(request_ip(self)):
            return send_banned(self)
        m = MP_PATH.match(self.path)
        port = int(m.group(1))
        if port != 8796 and port not in POOL:
            return self.send_error(404)
        try:
            up = socket.create_connection(('127.0.0.1', port), timeout=5)
        except OSError:
            return self.send_error(502, 'game server not running')
        up.settimeout(None)
        for sk in (up, self.connection): sk.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)   # Nagle + delayed ACK added tens of ms per relayed game packet
        head = f'{self.command} {m.group(2) or "/"} HTTP/1.1\r\n'
        ws = 'upgrade' in (self.headers.get('Connection') or '').lower()
        for k, v in self.headers.items():
            if k.lower() not in ('host', 'x-forwarded-for', 'cf-connecting-ip', 'x-real-ip') and (ws or k.lower() not in ('connection', 'keep-alive')):
                head += f'{k}: {v}\r\n'
        # Preserve the real client IP for relay-level checks; never trust an incoming spoofed X-Forwarded-For.
        head += 'X-Forwarded-For: ' + request_ip(self) + '\r\n'
        # Plain HTTP: the game server must answer 'Connection: close', which the tunnel sees too. A keep-alive answer let
        # cloudflared reuse this socket after we closed it: its next request (e.g. POST /servers/start) got a reset -> 502.
        head += ('' if ws else 'Connection: close\r\n') + f'Host: 127.0.0.1:{port}\r\n\r\n'
        up.sendall(head.encode('latin1'))
        n = int(self.headers.get('Content-Length') or 0)
        if n:
            up.sendall(self.rfile.read(n))
        self.close_connection = True

        def back():   # server -> browser
            try:
                while (b := up.recv(65536)):
                    self.wfile.write(b)
                    self.wfile.flush()
            except OSError:
                pass
            finally:
                try:
                    self.connection.shutdown(socket.SHUT_RDWR)
                except OSError:
                    pass
        t = threading.Thread(target=back, daemon=True)
        t.start()
        if 'upgrade' in (self.headers.get('Connection') or '').lower():   # WebSocket: browser -> server until either closes
            try:
                while (b := self.connection.recv(65536)):
                    up.sendall(b)
            except OSError:
                pass
        t.join()
        up.close()

    def send_gzip(self):
        """Serve a static file gzip-encoded when the browser accepts it. -> False to fall back to the plain handler."""
        self.br_pending = False
        accept = self.headers.get('Accept-Encoding') or ''
        if 'gzip' not in accept or self.headers.get('Range'):
            return False
        path = self.translate_path(urllib.parse.urlparse(self.path).path)
        if os.path.splitext(path)[1].lower() not in GZ_EXT or not os.path.isfile(path):
            return False
        st = os.stat(path)
        if st.st_size < 2048:
            return False
        lm = self.date_time_string(int(st.st_mtime))
        if self.headers.get('If-Modified-Since') == lm:
            self.send_response(304)
            self.end_headers()
            return True
        gz, enc = None, 'br'
        if brotli and st.st_size < 32 << 20 and path.endswith(('.wasm', '.data', '.js', '.json', '.html', '.css')) and re.search(r'\bbr\b', accept):   # not places: q11 would hog a core
            gz = br_file(path, st)
            self.br_pending = gz is None   # end_headers: the gzip stand-in must not be pinned as immutable
        if gz is None:
            gz, enc = gz_file(path, st), 'gzip'
        self.send_response(200)
        self.send_header('Content-Type', self.guess_type(path))
        self.send_header('Content-Encoding', enc)
        self.send_header('Vary', 'Accept-Encoding')
        self.send_header('Content-Length', str(gz.stat().st_size))
        self.send_header('Last-Modified', lm)
        self.end_headers()
        if self.command != 'HEAD':
            with open(gz, 'rb') as f:
                shutil.copyfileobj(f, self.wfile, 1 << 20)
        return True

    def do_GET(self):
        if ip_banned(request_ip(self)):
            return send_banned(self)
        if MP_PATH.match(self.path):
            return self.proxy_mp()
        if self.hidden_file():
            return self.send_error(404)
        url = urllib.parse.urlparse(self.path)
        q = urllib.parse.parse_qs(url.query)
        if url.path.startswith('/novetus-shared/'):
            relative = urllib.parse.unquote(url.path[len('/novetus-shared/'):])
            asset = novetus_shared_path(relative)
            if asset is None:
                return self.send_error(404)
            try:
                with asset.open('rb') as src:
                    self.send_response(200)
                    self.send_header('Content-Type', mimetypes.guess_type(asset.name)[0] or 'application/octet-stream')
                    self.send_header('Content-Length', str(asset.stat().st_size))
                    self.end_headers()
                    shutil.copyfileobj(src, self.wfile)
            except OSError:
                self.close_connection = True
            return
        if url.path.startswith('/ac/shot/'):
            if not is_local_direct(self):
                return self.send_error(404)
            name = url.path[len('/ac/shot/'):]
            if not AC_SHOT_RE.match(name):
                return self.send_error(404)
            fp = AC_SHOTS / name
            if not fp.is_file():
                return self.send_error(404)
            body = fp.read_bytes()
            self.send_response(200)
            self.send_header('Content-Type', 'image/jpeg')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            return self.wfile.write(body)
        if url.path in ('/ac', '/ac/events'):
            if not is_local_direct(self):
                return self.send_error(404)
            if url.path == '/ac/events':
                out = []
                if AC_LOG.exists():
                    for line in AC_LOG.read_text(encoding='utf-8', errors='replace').splitlines()[-200:]:
                        try:
                            out.append(json.loads(line))
                        except ValueError:
                            pass
                return self.send_json(out)
            body = AC_HTML.encode('utf-8')
            self.send_response(200)
            self.send_header('Content-Type', 'text/html; charset=utf-8')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            return self.wfile.write(body)
        if url.path == '/build.txt':   # '<engine stamp>_<newest page-script mtime>': page scripts reload when they change, the engine only on rebuilds
            body = f'{read_stamp() or "dev"}_{ui_stamp()}'.encode()
            self.send_response(200)
            self.send_header('Content-Type', 'text/plain')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            return self.wfile.write(body)
        if url.path == '/badges':   # earned badges (mp_server.cjs appends badge-awards.jsonl)
            uid = q.get('uid', [''])[0]
            return self.send_json(gameinfo.earned(DATA, uid) if UID.match(uid) else {})
        if url.path == '/visits':
            with VISITS_LOCK:
                return self.send_json(read_visits())
        if url.path == '/sb/scripts':
            with SB_LOCK:
                arch = sb_read_list(SB_ARCHIVE_JSON)
                pub = sb_read_list(SB_PUBLIC_JSON)
            meta = lambda arr, src: [{'id': s.get('id',''), 'name': s.get('name',''), 'cat': s.get('cat','Other'), 'year': s.get('year',''), 'author': s.get('author',''), 'tip': s.get('tip',''), 'size': len(s.get('code','')), 'src': src} for s in arr]
            return self.send_json({'archive': meta(arch, 'archive'), 'public': meta(pub, 'public')})
        if url.path == '/sb/script':
            sid = q.get('id', [''])[0]
            with SB_LOCK:
                for src_name, path in (('archive', SB_ARCHIVE_JSON), ('public', SB_PUBLIC_JSON)):
                    for s in sb_read_list(path):
                        if s.get('id') == sid:
                            return self.send_json({**s, 'src': src_name})
            return self.send_json({'error': 'not found'}, 404)
        if url.path in ('/mcp/poll', '/mcp/status', '/mcp/heartbeat'):
            code = q.get('code', [''])[0]
            if not MCP_CODE_RE.match(code):
                return self.send_json({'error': 'bad code'}, 400)
            if url.path == '/mcp/heartbeat':   # bridge.cjs process ping (separate from the page's poll)
                with MCP_COND:
                    s = mcp_session(code)
                    s['bridgeAt'] = time.time()
                    s['updated'] = time.time()
                return self.send_json({'ok': True})
            if url.path == '/mcp/status':
                with MCP_COND:
                    s = mcp_session(code)
                    now = time.time()
                    return self.send_json({'connected': now - s['bridgeAt'] < 35, 'pageConnected': now - s['lastPoll'] < 35, 'pending': len(s['calls']), 'lastPoll': s['lastPoll'], 'bridgeAt': s['bridgeAt']})
            with MCP_COND:   # long-poll: the page drains queued tool calls (one request held <=25s)
                s = mcp_session(code)
                s['lastPoll'] = time.time()
                s['updated'] = time.time()
                deadline = time.time() + 25
                while not s['calls'] and time.time() < deadline:
                    MCP_COND.wait(timeout=max(0.1, deadline - time.time()))
                    s['lastPoll'] = time.time()
                calls, s['calls'] = s['calls'], []
                s['updated'] = time.time()
            return self.send_json({'calls': calls})
        if url.path == '/uploads':
            with ECON_LOCK:
                d = econ_load()
                me = self.headers.get('X-Uid')
                return self.send_json([upload_entry(u, d, me) for u in d['uploads'] if not is_tc(u)])
        if url.path == '/comments':
            return game_comments.handle_get(sys.modules[__name__], self, url)
        if url.path == '/events/active':
            return self.send_json(active_events())
        if url.path == '/people':
            if ip_upload_limited('people ' + request_ip(self), 600, 600):
                return self.send_json({'error': 'too many requests; try again later'}, 429)
            return self.send_json(people())
        if url.path == '/game/social':
            if ip_upload_limited('social ' + request_ip(self), 300, 600):
                return self.send_json({'error': 'too many requests; try again later'}, 429)
            return self.send_json(game_social(q.get('game', [''])[0], self.headers.get('X-Uid'), self.headers.get('X-Owner')))
        if url.path == '/game/info':
            return self.send_json(gameinfo.info(DATA, q.get('game', [''])[0]))
        if url.path.startswith('/badge-icon/'):
            png = gameinfo.icon(DATA, url.path)
            if png is None:
                return self.send_error(404)
            self.send_response(200)
            self.send_header('Content-Type', 'image/png')
            self.send_header('Content-Length', str(len(png)))
            self.end_headers()
            return self.wfile.write(png)
        if url.path == '/game/creator':
            return self.send_json(creator_look(q.get('game', [''])[0], request_ip(self)))
        if url.path == '/game/votes':   # {votes: {file: [likes, dislikes]}, mine: {file: 1|-1}}
            with SOCIAL_LOCK:
                votes = social_load()['votes']
            me = self.headers.get('X-Uid')
            return self.send_json({'votes': {g: vote_counts(v) for g, v in votes.items() if v},
                                   'mine': {g: v[me]['v'] for g, v in votes.items() if me in v}})
        if url.path == '/teamcreate/list':   # public Team Create places (host chose Public): the Games > Team Create tab
            with ECON_LOCK:
                ups = {u['file']: u for u in econ_load()['uploads']}
            out = []
            for key, rec in tc_keys().items():
                if not rec.get('public') or rec['file'] not in ups:
                    continue
                with SERVERS_LOCK:
                    live = tc_session(key)
                n = live and relay_players(live['port'])
                up = ups[rec['file']]
                title = up['title'].replace(' (Team Create)', '')
                host = clean(rec['name']) if rec.get('name') and rec['name'] != 'Player' else owner_name(rec['uid'])
                out.append({'key': key, 'title': f"{host}'s place" if title == 'Team Create' else clean(title), 'host': host, 'file': rec['file'], 'thumb': upload_thumb(rec['file']),
                            'bytes': up['bytes'], 'editors': n or 0})
            return self.send_json(out)
        if url.path == '/tix':
            uid = q.get('uid', [''])[0]
            if not UID.match(uid):
                return self.send_json({'error': 'bad uid'}, 400)
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            with ECON_LOCK:
                u = econ_load()['users'].get(uid) or {'tix': START_TIX, 'lastClaim': 0}
                return self.send_json({'tix': u['tix'], 'nextClaimMs': next_claim_ms(u), 'owned': u.get('owned')})
        if url.path == '/avatar/uploads':
            uid = q.get('uid', [''])[0]
            if not UID.match(uid):
                return self.send_json({'error': 'bad uid'}, 400)
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            return self.send_json(avatar_uploads_for(uid))
        if url.path == '/ban/status':
            uid = q.get('uid', [''])[0]
            name = q.get('name', [''])[0]
            hard = name_banned(name.strip()) or uid_banned(uid)
            shadowed = shadow_name_banned(name.strip()) or shadow_uid_banned(uid)
            return self.send_json({'shadowed': shadowed, 'blocked': hard, 'playSolo': shadowed or hard})
        if url.path == '/servers':
            with SERVERS_LOCK:
                items = [(g, s['port'], 'self' in s) for g, s in SERVERS.items() if s['proc'].poll() is None and 'tc' not in s]
            out = []
            for g, p, me in items:
                n = relay_players(p)
                if n is not None:
                    out.append({'game': g, 'port': p, 'players': n, 'self': me})
            return self.send_json(out)
        if url.path == '/teamcreate/resolve':
            key = q.get('key', [''])[0]
            with SERVERS_LOCK:
                s = tc_session(key)
            s = s or tc_revive(key)
            out = s and {'port': s['port'], 'game': s['tc']['file'], 'host': s['tc']['name'],
                         'public': bool(tc_keys().get(key, {}).get('public'))}
            if out and self.headers.get('X-Uid') == s['tc']['uid']:
                out['uid'] = s['tc']['uid']
            return self.send_json(out) if out else self.send_json({'error': 'no such session'}, 404)
        if url.path == '/teamcreate/save':
            with SERVERS_LOCK:
                s = tc_session(q.get('key', [''])[0])
            data = s and tc_save_bytes(s)
            if not data:
                return self.send_json({'error': 'no such session'}, 404)
            self.send_response(200)
            self.send_header('Content-Type', 'application/xml')
            self.send_header('Content-Disposition', 'attachment; filename="%s"' % Path(s['tc']['file']).name)
            self.send_header('Content-Length', str(len(data)))
            self.end_headers()
            self.wfile.write(data)
            return
        m = ASSET.match(self.path)
        sm = SCRIPT_LUA.match(url.path)
        if sm and not m:
            # Linked gear scripts the engine fetches at run time (shareddata/scripts/N.lua): serve the cached/staged
            # Lua for any id a place links, not only the ones baked into scripts/ at build time. Non-Lua bodies
            # (a gear model XML, a sound) are not scripts: fall through to the static file / 404.
            lua = asset_2008(sm.group(1))
            if lua is None:   # Novetus shareddata/scripts/<id>.lua (index_sources skips the scripts folder, so roblox_asset never sees it)
                try:
                    lua = (NOVETUS_SHARED / 'scripts' / (sm.group(1) + '.lua')).read_bytes()
                except OSError:
                    lua = None
            if lua is not None and b'\x00' not in lua[:4096] and not lua.lstrip()[:7] == b'<roblox' and not lua.lstrip()[:1] in (b'{', b'\x1f'):
                body = lua.encode('utf-8', 'replace') if isinstance(lua, str) else lua
                self.send_response(200)
                self.send_header('Content-Type', 'text/plain; charset=utf-8')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)
                return
        orig_path = self.path
        is_route_page = not m and (url.path in ('/', '/index.html') or (ROUTE.match(self.path) and not (DIST / url.path.lstrip('/')).is_file()))
        if is_route_page:
            raw = (DIST / 'index.html').read_bytes()
            host = self.headers.get('Host') or 'banland.dev'
            og = build_og_tags(orig_path, host).encode('utf-8')
            body = raw.replace(b'<base href="/">', b'<base href="/">' + og, 1)
            use_gz = 'gzip' in (self.headers.get('Accept-Encoding') or '')
            if use_gz:
                import gzip
                body = gzip.compress(body, compresslevel=5)
            self.send_response(200)
            self.send_header('Content-Type', 'text/html; charset=utf-8')
            if use_gz:
                self.send_header('Content-Encoding', 'gzip')
                self.send_header('Vary', 'Accept-Encoding')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)
            return
        if not m:
            return None if self.send_gzip() else super().do_GET()
        data = asset_2008(m.group(2), staged=m.group(1) == 'assets')
        if data is None:
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type', 'application/octet-stream')
        self.send_header('Content-Length', str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_HEAD(self):
        if ip_banned(request_ip(self)):
            return send_banned(self)
        if self.hidden_file():
            return self.send_error(404)
        return super().do_HEAD()

    def list_directory(self, path):
        self.send_error(404)   # no folder listings: they would expose every upload, private ones included

    def hidden_file(self):
        """Private uploads are served only to this PC (thumbnail renderer), never through the tunnel or LAN."""
        try:
            local = ipaddress.ip_address(request_ip(self)).is_loopback
        except ValueError:
            local = False
        return not local and private_upload(DIST, self.translate_path(self.path))

    def end_headers(self):
        # .js/.wasm/.data/html/json must change together after a rebuild: always revalidate. Images, places, meshes and asset ids
        # rarely change (avatar thumbs carry ?v=mtime): browsers and the Cloudflare edge may keep them, so repeat loads skip this PC.
        path = urllib.parse.urlparse(self.path).path
        cacheable = re.search(r'\.(png|webp|jpe?g|gif|rbxl|rbxlx|rbxm|rbxmx|mesh|ogg|mp3|wav)$', path) or path.startswith('/assets/')
        v = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query).get('v', [''])[0]
        stamp, ui = read_stamp(), ui_stamp()
        last = path.rsplit('/', 1)[-1]
        is_page = path in ('/', '/index.html') or ('.' not in last and not path.startswith('/assets/') and not path.startswith('/mp/'))
        if getattr(self, 'br_pending', False):
            self.send_header('Cache-Control', 'no-store' if is_page or last == 'engine.json' else 'no-cache')
        elif is_page or last == 'engine.json':   # engine.json: index.html's engine loader decides cache freshness from it
            # The HTML shell and clean-URL pages: never reused from cache, so a deploy shows up on the next load
            # without a hard refresh (the stamped scripts below do the caching).
            self.send_header('Cache-Control', 'no-store')
        elif re.search(r'roconstruct2008(_webgpu)?\.(js|wasm|data)$', path) and v and stamp and (v == stamp or v.startswith(stamp + '_')):   # build-stamped (index.html): WebGL uses the bare stamp, WebGPU the stamp_ui form; both immutable only under the current stamp (which hashes both wasms)
            # Immutable only under the stamp of the files on disk now: during a deploy (files copied before build.txt is
            # rewritten) an old stamp would otherwise pin new files under it in browsers/the edge (Import #0 "a" crashes).
            self.send_header('Cache-Control', 'public, max-age=31536000, immutable')
        elif re.search(r'roconstruct2008(_webgpu)?\.(js|wasm|data)$', path) and v and v == file_hash16(self.translate_path(path)):
            # ?v=<sha256[:16]> (engine.json loader): immutable only when v is the hash of the bytes on disk now.
            self.send_header('Cache-Control', 'public, max-age=31536000, immutable')
        elif v and stamp and ui and v == f'{stamp}_{ui}' and path.lstrip('/') in UI_FILES:
            # Page scripts under the exact current stamp (engine stamp + newest UI mtime): the mtime suffix changes
            # whenever one of UI_FILES changes, so a cached copy can never be stale after a deploy.
            self.send_header('Cache-Control', 'public, max-age=31536000, immutable')
        else:
            # Uploaded places are mutable (POST /upload/replace overwrites the same URL in place),
            # so they must revalidate instead of sitting in browser/edge cache for a day.
            self.send_header('Cache-Control', 'public, max-age=86400' if cacheable and not path.startswith('/mp/') and not path.startswith('/retro/') and not path.startswith('/games/uploads/') else 'no-cache')
        # Cross-origin isolation: SharedArrayBuffer for the threaded engine. The site loads nothing from other origins.
        self.send_header('Cross-Origin-Opener-Policy', 'same-origin')
        self.send_header('Cross-Origin-Embedder-Policy', 'require-corp')
        super().end_headers()

    def upload(self, q):
        uid = q.get('uid', [''])[0]
        if not UID.match(uid):
            return self.send_json({'error': 'bad uid'}, 400)
        if uid_banned(uid):
            return self.send_json({'error': 'forbidden'}, 403)
        if not owner_ok(uid, self.headers.get('X-Owner')):
            self.close_connection = True
            return self.send_json({'error': 'this browser does not hold the owner key for these uploads'}, 403)
        n = int(self.headers.get('Content-Length') or 0)
        chunked = 'chunked' in (self.headers.get('Transfer-Encoding') or '').lower()
        if n <= 0 and not chunked:
            return self.send_json({'error': 'empty body'}, 400)
        if n > MAX_UPLOAD:
            self.close_connection = True
            return self.send_json({'error': 'file too large (max 25 MB)'}, 413)
        title = re.sub(r'[\x00-\x1f\x7f<>"\'&\\/]', ' ', q.get('title', [''])[0])
        title = clean(re.sub(r'\s+', ' ', title).strip()[:60]) or 'Untitled'
        if ip_upload_limited(request_ip(self)):
            self.close_connection = True
            return self.send_json({'error': 'too many uploads from this address; try later'}, 429)
        if not owner_ok(uid, self.headers.get('X-Owner')):
            self.close_connection = True
            return self.send_json({'error': 'this browser does not hold the owner key'}, 403)
        with ECON_LOCK:   # cheap checks first, before reading the body
            d = econ_load()
            u = user(d, uid)
            if sum(1 for x in d['uploads'] if x['uid'] == uid) >= MAX_UPLOADS_PER_UID:
                return self.send_json({'error': 'upload limit reached (20 per user)'}, 429)
            wait = u.get('lastUpload', 0) + UPLOAD_GAP_MS - now_ms()
            if wait > 0:
                return self.send_json({'error': 'slow down', 'retryMs': wait}, 429)
            u['lastUpload'] = now_ms()
            econ_save(d)
        body = self.read_body(MAX_UPLOAD)
        if not body:
            return self.send_json({'error': 'file too large (max 25 MB)' if body is None else 'empty body'}, 413 if body is None else 400)
        if body[:8] == b'<roblox!':
            fmt = 'binary-converted'
            body = convert_binary(body)
            if body is None:
                return self.send_json({'error': 'binary place could not be converted; save it as an XML place (.rbxlx)'}, 422)
        elif XML_PLACE.match(body[:200]):
            fmt = 'xml'
        else:
            return self.send_json({'error': 'not a Roblox place file'}, 415)
        slug = (re.sub(r'[^a-z0-9]+', '-', title.lower()).strip('-')[:40] or 'place') + '-' + secrets.token_hex(3)
        rel = f'games/uploads/{owner_dir(uid)}/{slug}.rbxl'
        path = DIST / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(body)
        rec = {'uid': uid, 'title': title, 'file': rel, 'bytes': len(body), 'format': 'xml', 'time': now_ms()}
        rec['created'] = rec['time']
        if q.get('tc', [''])[0] == '1':   # Studio's Share This Place: a Team Create working copy, not a published game
            rec['tc'] = True
        with ECON_LOCK:
            d = econ_load()
            d['uploads'].append(rec)
            econ_save(d)
        print('UPLOAD', rel, len(body), fmt, flush=True)
        queue_thumb(rel)
        return self.send_json(upload_entry(rec, viewer=uid))

    def replace_upload(self, q):
        """POST /upload/replace?uid=..&game=games/uploads/<uid>/<slug>.rbxl with a place body:
        overwrite the owner's own existing upload in place (same slug/title, so its /solo and
        /play links keep working). The Games dialog's Reupload button uses this."""
        uid = q.get('uid', [''])[0]
        game = q.get('game', [''])[0]
        if not UID.match(uid):
            return self.send_json({'error': 'bad uid'}, 400)
        if uid_banned(uid):
            return self.send_json({'error': 'forbidden'}, 403)
        if not owner_ok(uid, self.headers.get('X-Owner')):
            self.close_connection = True
            return self.send_json({'error': 'this browser does not hold the owner key for these uploads'}, 403)
        with ECON_LOCK:
            rec = next((u for u in econ_load()['uploads'] if u['uid'] == uid and u['file'] == game and not is_tc(u)), None)
        if not rec:
            return self.send_json({'error': 'not found'}, 404)
        if ip_upload_limited(request_ip(self)):
            self.close_connection = True
            return self.send_json({'error': 'too many uploads from this address; try later'}, 429)
        n = int(self.headers.get('Content-Length') or 0)
        chunked = 'chunked' in (self.headers.get('Transfer-Encoding') or '').lower()
        if n <= 0 and not chunked:
            return self.send_json({'error': 'empty body'}, 400)
        if n > MAX_UPLOAD:
            self.close_connection = True
            return self.send_json({'error': 'file too large (max 25 MB)'}, 413)
        body = self.read_body(MAX_UPLOAD)
        if not body:
            return self.send_json({'error': 'file too large (max 25 MB)' if body is None else 'empty body'}, 413 if body is None else 400)
        if body[:8] == b'<roblox!':
            fmt = 'binary-converted'
            body = convert_binary(body)
            if body is None:
                return self.send_json({'error': 'binary place could not be converted; save it as an XML place (.rbxlx)'}, 422)
        elif XML_PLACE.match(body[:200]):
            fmt = 'xml'
        else:
            return self.send_json({'error': 'not a Roblox place file'}, 415)
        with SERVERS_LOCK:
            stop_server(game)   # a running server keeps the old bytes; next join loads the new file
        path = DIST / rec['file']
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(body)
        with ECON_LOCK:
            d = econ_load()
            for u in d['uploads']:
                if u['file'] == game:
                    u['bytes'] = len(body)
                    u['format'] = fmt
                    u.setdefault('created', u['time'])
                    u['time'] = now_ms()
            econ_save(d)
            rec = next(u for u in d['uploads'] if u['file'] == game)
        queue_thumb(game)
        return self.send_json(upload_entry(rec, viewer=uid))

    def do_POST(self):
        if ip_banned(request_ip(self)):
            return send_banned(self)
        if MP_PATH.match(self.path):
            return self.proxy_mp()
        url = urllib.parse.urlparse(self.path)
        if url.path == '/sb/publish':
            ip = request_ip(self)
            now = time.time()
            hist = [t for t in SB_RL.get(ip, []) if now - t < 60]
            if len(hist) >= 10:
                return self.send_json({'ok': False, 'error': 'Rate limited (10/min)'}, 429)
            try:
                b = json.loads(self.read_body(280 << 10) or b'{}')
            except ValueError:
                return self.send_json({'ok': False, 'error': 'Bad JSON'}, 400)
            name = str(b.get('name') or '').strip()[:64]
            author = str(b.get('author') or 'Guest').strip()[:32]
            tip = str(b.get('tip') or '').strip()[:240]
            cat = str(b.get('cat') or 'Community').strip()[:24]
            code = str(b.get('code') or '')
            if not name or not code.strip():
                return self.send_json({'ok': False, 'error': 'Name and code required'}, 400)
            if len(code) > 250000:
                return self.send_json({'ok': False, 'error': 'Script too large (max 250 KB)'}, 400)
            hist.append(now)
            SB_RL[ip] = hist
            rec = {
                'id': 'pub_' + secrets.token_hex(4),
                'name': name,
                'author': author or 'Guest',
                'cat': cat or 'Community',
                'year': time.strftime('%Y', time.gmtime(now)),
                'tip': tip,
                'code': code,
                'ts': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime(now)),
            }
            with SB_LOCK:
                pub = sb_read_list(SB_PUBLIC_JSON)
                pub.insert(0, rec)
                pub = pub[:200]
                SB_PUBLIC_JSON.parent.mkdir(parents=True, exist_ok=True)
                SB_PUBLIC_JSON.write_text(json.dumps(pub, ensure_ascii=False), encoding='utf-8')
            return self.send_json({'ok': True, 'script': {k: v for k, v in rec.items() if k != 'code'}})
        if url.path == '/ac/report':
            ip = request_ip(self)
            now = time.time()
            hist = [t for t in AC_RL.get(ip, []) if now - t < 60]
            if len(hist) >= 24:
                return self.send_json({'ok': False}, 429)
            hist.append(now)
            AC_RL[ip] = hist
            try:
                b = json.loads(self.read_body(220 << 10) or b'{}')
            except ValueError:
                return self.send_json({'ok': False}, 400)
            if not isinstance(b, dict):
                return self.send_json({'ok': False}, 400)
            shot_name = ''
            shot = b.get('shot')
            if isinstance(shot, str) and shot.startswith('data:image/jpeg;base64,'):
                try:
                    raw = base64.b64decode(shot.split(',', 1)[1], validate=True)
                    if 100 < len(raw) <= 150000 and raw[:2] == b'\xff\xd8':
                        AC_SHOTS.mkdir(parents=True, exist_ok=True)
                        shot_name = f'{int(now)}_{secrets.token_hex(4)}.jpg'
                        (AC_SHOTS / shot_name).write_bytes(raw)
                        files = sorted(AC_SHOTS.glob('*.jpg'), key=lambda p: p.stat().st_mtime)
                        for old in files[:-200]:
                            try:
                                old.unlink()
                            except OSError:
                                pass
                except Exception:
                    shot_name = ''
            entry = {
                'ts': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime(now)),
                'action': 'logged',
                'kind': str(b.get('kind') or 'client')[:24],
                'player': str(b.get('player') or '')[:40],
                'detail': str(b.get('detail') or '')[:500],
                'map': str(b.get('map') or '')[:120],
                'ip': ip,
                'uid': str(b.get('uid') or '')[:40],
                'ua': str(self.headers.get('User-Agent') or '')[:160],
                'screen': str(b.get('screen') or '')[:32],
                'tz': str(b.get('tz') or '')[:48],
                'shot': shot_name,
            }
            try:
                AC_LOG.parent.mkdir(parents=True, exist_ok=True)
                with AC_LOG.open('a', encoding='utf-8') as f:
                    f.write(json.dumps(entry) + '\n')
            except OSError:
                pass
            return self.send_json({'ok': True})
        if url.path in ('/ac/clear', '/ac/ban'):
            if not is_local_direct(self):
                return self.send_error(404)
            if url.path == '/ac/clear':
                try:
                    AC_LOG.write_text('', encoding='utf-8')
                    if AC_SHOTS.exists():
                        for fp in AC_SHOTS.glob('*.jpg'):
                            try:
                                fp.unlink()
                            except OSError:
                                pass
                except OSError:
                    pass
                return self.send_json({'ok': True})
            b = self.body_json()
            ip = norm_ip(b.get('ip') or '')
            uid = str(b.get('uid') or '').strip().lower()
            name = str(b.get('name') or '').strip()
            with BANS_LOCK:
                d = ban_load()
                if ip:
                    try:
                        if not ipaddress.ip_address(ip).is_loopback and ip not in d['ips']:
                            d['ips'].append(ip)
                    except ValueError:
                        pass
                if uid and uid not in [str(x).lower() for x in d['uids']]:
                    d['uids'].append(uid)
                if name and norm_name(name) not in [norm_name(x) for x in d['names']]:
                    d['names'].append(name)
                ban_save(d)
            return self.send_json({'ok': True, 'ip': ip, 'uid': uid, 'name': name})
        if url.path == '/upload':
            return self.upload(urllib.parse.parse_qs(url.query))
        if url.path == '/upload/replace':
            return self.replace_upload(urllib.parse.parse_qs(url.query))
        if url.path in ('/mcp/call', '/mcp/result'):
            # calls can carry a whole place (place_open contentBase64, up to ~25MB decoded);
            # results can be large too (script sources, screenshots): body_json's 64KB cap would truncate both
            try:
                b = json.loads(self.read_body(40 << 20) or b'{}')
            except ValueError:
                b = {}
            if not isinstance(b, dict):
                b = {}
            code = b.get('code') if isinstance(b.get('code'), str) else ''
            if not MCP_CODE_RE.match(code):
                return self.send_json({'error': 'bad code'}, 400)
            if url.path == '/mcp/result':
                with MCP_COND:
                    s = mcp_session(code)
                    s['results'][b.get('id')] = b.get('result')
                    s['updated'] = time.time()
                    MCP_COND.notify_all()
                return self.send_json({'ok': True})
            tool, args = b.get('tool'), b.get('args') or {}
            if not isinstance(tool, str):
                return self.send_json({'error': 'bad tool'}, 400)
            with MCP_COND:
                s = mcp_session(code)
                cid = secrets.token_hex(8)
                s['calls'].append({'id': cid, 'tool': tool, 'args': args})
                s['bridgeAt'] = time.time()
                s['updated'] = time.time()
                MCP_COND.notify_all()
                deadline = time.time() + 90   # below Cloudflare's idle limit for the POST itself
                while cid not in s['results'] and time.time() < deadline:
                    MCP_COND.wait(timeout=max(0.1, deadline - time.time()))
                result = s['results'].pop(cid, None)
            if result is None:
                return self.send_json({'error': 'timeout: no Banland tab answered (open banland.dev, show the MCP panel, keep that tab in Studio/Play Solo)'}, 504)
            return self.send_json(result)
        if url.path == '/avatar/upload':
            q = urllib.parse.parse_qs(url.query)
            uid = q.get('uid', [''])[0]
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            body = self.read_body(MAX_AVATAR_UPLOAD)   # read first: an unread body resets the connection
            if not owner_ok(uid, self.headers.get('X-Owner')):
                return self.send_json({'error': 'this browser does not hold the owner key'}, 403)
            if body is None:
                return self.send_json({'error': 'file too large (max 10 MB)'}, 413)
            code, out = avatar_upload(uid, q.get('kind', [''])[0], q.get('name', [''])[0], body)
            return self.send_json(out, code)
        if url.path == '/convert':   # file opened in the page: binary place -> 2008 XML (nothing stored)
            body = self.read_body(MAX_UPLOAD)
            if not body:
                return self.send_json({'error': f'place must be 1..{MAX_UPLOAD >> 20} MB'}, 413)
            if not body.startswith(b'<roblox!'):
                return self.send_json({'error': 'not a binary place'}, 400)
            with CONVERT_SEM:
                out = convert_binary(body)
            if not out:
                return self.send_json({'error': 'conversion failed'}, 422)
            self.send_response(200)
            self.send_header('Content-Type', 'application/xml')
            self.send_header('Content-Length', str(len(out)))
            self.end_headers()
            self.wfile.write(out)
            return
        if url.path == '/teamcreate/public':   # host only: list (or unlist) the place in Games > Team Create; default private
            b = self.body_json()
            key, uid = b.get('key'), b.get('uid')
            rec = tc_keys().get(key) if isinstance(key, str) else None
            if not rec or not isinstance(uid, str) or rec['uid'] != uid or not owner_ok(uid, self.headers.get('X-Owner')):
                return self.send_json({'error': 'not your session'}, 403)
            tc_keys(lambda d: d[key].update({'public': bool(b.get('public'))}))
            return self.send_json({'public': bool(b.get('public'))})
        if url.path in ('/teamcreate/start', '/teamcreate/stop'):
            b = self.body_json()
            uid, game, name, key = b.get('uid'), b.get('game'), b.get('name'), b.get('key')
            if not isinstance(uid, str) or not UID.match(uid):
                return self.send_json({'error': 'bad uid'}, 400)
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            if not owner_ok(uid, self.headers.get('X-Owner')):   # a session autosaves over the host's upload: that is an edit
                return self.send_json({'error': 'this browser does not hold the owner key for these uploads'}, 403)
            if url.path == '/teamcreate/stop':
                rec = tc_keys().get(key) if isinstance(key, str) else None   # saved link: stoppable while its server is down too
                with SERVERS_LOCK:
                    s = tc_session(key)
                    if (s and s['tc']['uid'] != uid) or (not s and (not rec or rec['uid'] != uid)):
                        return self.send_json({'error': 'not your session'}, 403)
                    if s:
                        stop_server('tc:' + key)
                tc_keys(lambda d: d.pop(key, None))   # host stopped sharing: the link stops working
                print('TEAMCREATE stop', (s['tc'] if s else rec)['file'], flush=True)
                return self.send_json({'stopped': True})
            if not isinstance(game, str) or game not in known_games():
                return self.send_json({'error': 'unknown game'}, 404)
            name = clean(name.strip()) if isinstance(name, str) and NAME.match(name.strip() or '-') else 'Player'
            code, out = tc_start(uid, game, name)
            return self.send_json(out, code)
        if url.path in ('/selfhost/claim', '/selfhost/beat', '/selfhost/release'):
            b = self.body_json()
            game, token = b.get('game'), b.get('token')
            if url.path == '/selfhost/claim':
                if not isinstance(game, str) or game not in known_games():
                    return self.send_json({'error': 'unknown game'}, 404)
                code, out = selfhost_claim(game)
                return self.send_json(out, code)
            with SERVERS_LOCK:
                s = selfhost_get(game, token)
                if s and url.path == '/selfhost/beat':
                    sps = b.get('sps')
                    s['self']['beat'] = time.time()
                    if isinstance(sps, (int, float)) and sps < SELF_SLOW_SPS:
                        s['self']['slow'] = s['self']['slow'] or time.time()
                    else:
                        s['self']['slow'] = None
            if not s:
                return self.send_json({'error': 'not hosting'}, 404)
            if url.path == '/selfhost/release':
                selfhost_fallback(game, s, 'released')
            return self.send_json({'ok': True})
        if url.path in ('/shop/buy', '/shop/keep'):
            # Credits shop. /shop/buy {uid, item: 'kind/id'}: pay the catalog price once, then the item is owned.
            # /shop/keep {uid, items}: the items worn when the shop opened stay owned (only before the first purchase record exists).
            b = self.body_json()
            uid = b.get('uid')
            if not isinstance(uid, str) or not UID.match(uid):
                return self.send_json({'error': 'bad uid'}, 400)
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            with ECON_LOCK:
                d = econ_load()
                if not owner_ok(uid, self.headers.get('X-Owner'), d):
                    return self.send_json({'error': 'this browser does not hold the owner key'}, 403)
                u = user(d, uid)
                if url.path == '/shop/keep':
                    if 'owned' not in u:
                        items = b.get('items') if isinstance(b.get('items'), list) else []
                        u['owned'] = sorted({i for i in items[:12] if isinstance(i, str) and item_price(i) is not None})
                        econ_save(d)
                    return self.send_json({'tix': u['tix'], 'owned': u['owned']})
                item = b.get('item') if isinstance(b.get('item'), str) else ''
                price = item_price(item)
                if price is None:
                    return self.send_json({'error': 'not in the catalog'}, 404)
                owned = u.setdefault('owned', [])
                if item not in owned and price > 0:
                    if u['tix'] < price:
                        return self.send_json({'error': 'not enough Credits', 'tix': u['tix'], 'price': price}, 402)
                    u['tix'] -= price
                if item not in owned:
                    owned.append(item)
                econ_save(d)
                return self.send_json({'tix': u['tix'], 'owned': owned})
        if url.path.startswith('/comments/'):
            return game_comments.handle_post(sys.modules[__name__], self, url)
        if url.path == '/presence':
            return self.send_json(*presence_post(self.body_json(), request_ip(self)))
        if url.path.startswith('/game/'):
            return self.send_json(*game_post(url.path, self.body_json(), request_ip(self), self.headers.get('X-Owner')))
        if url.path == '/name':
            b = self.body_json()
            uid, name = b.get('uid'), b.get('name')
            if not isinstance(uid, str) or not UID.match(uid) or not isinstance(name, str) or not NAME.match(name.strip() or '-'):
                return self.send_json({'error': 'bad name'}, 400)
            if uid_banned(uid) or name_banned(name.strip()):
                return self.send_json({'error': 'forbidden'}, 403)
            with ECON_LOCK:
                d = econ_load()
                u = d['users'].get(uid)
                if u is None:   # only players the ledger already knows (they claimed or checked Credits)
                    return self.send_json({'error': 'unknown uid'}, 404)
                if not owner_ok(uid, self.headers.get('X-Owner'), d):
                    return self.send_json({'error': 'forbidden'}, 403)
                u['name'] = clean(name.strip())
                look = clean_look(b.get('avatar'))
                if look:
                    u['avatar'] = look
                econ_save(d)
            return self.send_json({'name': u['name']})
        if url.path in ('/upload/delete', '/tix/claim', '/tix/join', '/servers/start'):
            b = self.body_json()
            uid = b.get('uid')
            game = b.get('game') if isinstance(b.get('game'), str) else ''
            if url.path == '/servers/start':
                if isinstance(uid, str) and UID.match(uid) and uid_banned(uid):
                    return self.send_json({'error': 'forbidden'}, 403)
                if game not in known_games():
                    return self.send_json({'error': 'unknown game'}, 404)
                code, out = start_server(game)
                return self.send_json(out, code)
            if not isinstance(uid, str) or not UID.match(uid):
                return self.send_json({'error': 'bad uid'}, 400)
            if uid_banned(uid):
                return self.send_json({'error': 'forbidden'}, 403)
            with ECON_LOCK:
                d = econ_load()
                if url.path == '/tix/claim':
                    if not owner_ok(uid, self.headers.get('X-Owner'), d):
                        return self.send_json({'error': 'this browser does not hold the owner key'}, 403)
                    u = user(d, uid)
                    wait = next_claim_ms(u)
                    if wait:
                        return self.send_json({'tix': u['tix'], 'nextClaimMs': wait}, 429)
                    u['tix'] += CLAIM_TIX
                    u['lastClaim'] = now_ms()
                    econ_save(d)
                    return self.send_json({'tix': u['tix'], 'nextClaimMs': CLAIM_MS})
                if url.path == '/tix/join':
                    up = next((x for x in d['uploads'] if x['file'] == game), None)
                    with SERVERS_LOCK:
                        running = game in SERVERS
                    if not up or not running:
                        return self.send_json({'error': 'not an uploaded game with a running server'}, 404)
                    key = uid + '|' + game
                    if up['uid'] == uid or now_ms() - d['joins'].get(key, 0) < JOIN_MS:
                        return self.send_json({'credited': False})
                    d['joins'] = {k: t for k, t in d['joins'].items() if now_ms() - t < JOIN_MS}
                    d['joins'][key] = now_ms()
                    user(d, up['uid'])['tix'] += JOIN_TIX
                    econ_save(d)
                    return self.send_json({'credited': True})
                # /upload/delete: only the owner's own recorded upload
                up = next((x for x in d['uploads'] if x['uid'] == uid and x['file'] == game), None)
                if not up:
                    return self.send_json({'error': 'not found'}, 404)
                if not owner_ok(uid, self.headers.get('X-Owner'), d):
                    return self.send_json({'error': 'forbidden'}, 403)
                d['uploads'].remove(up)
                econ_save(d)
            with SERVERS_LOCK:
                stop_server(game)
                for k in [k for k, s in SERVERS.items() if s.get('tc', {}).get('file') == game]:
                    SERVERS.pop(k)['proc'].terminate()   # Team Create on the deleted upload: no final save
            (DIST / up['file']).unlink(missing_ok=True)
            return self.send_json({'deleted': True})
        if url.path == '/visit':
            game = urllib.parse.parse_qs(url.query).get('game', [''])[0][:300]
            if not game:
                return self.send_error(400)
            with VISITS_LOCK:
                visits = read_visits()
                visits[game] = visits.get(game, 0) + 1
                VISITS.write_text(json.dumps(visits), encoding='utf-8')
            return self.send_json({game: visits[game]})
        if self.path != '/crash':
            return self.send_error(404)
        body = self.read_body(4 << 20) or b
        try:
            data = json.loads(body)
        except ValueError:
            return self.send_error(400)
        LOGS.mkdir(parents=True, exist_ok=True)
        path = LOGS / time.strftime('%Y%m%d-%H%M%S.json')
        path.write_text(json.dumps(data, indent=1), encoding='utf-8')
        print('CRASH', path.name, str(data.get('msg', ''))[:200], flush=True)
        self.send_response(204)
        self.end_headers()


if __name__ == '__main__':
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8795
    root = sys.argv[2] if len(sys.argv) > 2 else str(ROOT / 'work/wasm-client/stable-build')
    DIST = Path(root).resolve()
    SERVE_PORT = port
    threading.Thread(target=thumb_worker, daemon=True).start()
    for _u in econ_load()['uploads']:   # backfill missing or stale thumbnails for uploaded/updated games
        _src = DIST / _u['file']
        _th = DIST / thumb_rel(_u['file'])
        if _src.is_file() and (not _th.is_file() or _src.stat().st_mtime > _th.stat().st_mtime + 2):
            queue_thumb(_u['file'])
    threading.Thread(target=reaper, daemon=True).start()
    threading.Thread(target=selfhost_watch, daemon=True).start()
    class Server(http.server.ThreadingHTTPServer):
        request_queue_size = 128   # default 5 refuses connections when a page opens many parallel requests
        daemon_threads = True
        allow_reuse_address = os.name != 'nt'   # Windows SO_REUSEADDR lets a 2nd copy bind the same port (requests then hit either)
    try:
        Server(('', port), partial(Handler, directory=root)).serve_forever()
    finally:
        stop_all()
