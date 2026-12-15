#!/usr/bin/env python3
"""Game card comments: GET /comments?game=<file>&before=<id>, POST /comments/{add,like,report,delete}.
Hooked from serve.py, which passes itself in as S. Store: <data>/comments.json (atomic writes, hourly backups).
Replies never carry uids or addresses (addresses are kept only as salted hashes).
Moderation:  python game_comments.py reports [data_dir]   |   python game_comments.py delete <id> [data_dir]"""
import json
import os
import re
import secrets
import shutil
import sys
import threading
import time
import unicodedata
import urllib.parse
from pathlib import Path

LOCK = threading.Lock()   # ponytail: whole-file rewrite per post/like; sqlite if comments.json passes a few MB
TEXT_MAX, PAGE, REPLIES_MAX, PER_GAME, TOTAL_MAX, LIKES_PER_IP = 500, 10, 50, 1000, 20000, 3


def path(data):
    return Path(data) / 'comments.json'


def load(data):
    # a damaged or locked file raises: never turn it into an empty one that the next save writes back
    for attempt in range(20):
        try:
            d = json.loads(path(data).read_text(encoding='utf-8'))
            break
        except FileNotFoundError:
            d = {}
            break
        except (OSError, ValueError):
            if attempt == 19:
                raise
            time.sleep(0.05)
    d.setdefault('salt', secrets.token_hex(16))
    d.setdefault('next', 1)
    d.setdefault('items', {})   # str(id) -> {game, parent, uid, ip, name, text, t, likes: {uid: ip}, reports: {uid: ip}}
    return d


def save(data, d):
    p = path(data)
    p.parent.mkdir(parents=True, exist_ok=True)
    bak = p.with_name(time.strftime('comments.bak-%Y%m%d-%H.json'))
    if p.is_file() and not bak.exists():   # hourly snapshot, last 72 kept
        shutil.copyfile(p, bak)
        for old in sorted(p.parent.glob('comments.bak-*.json'))[:-72]:
            old.unlink(missing_ok=True)
    tmp = p.with_suffix('.tmp')
    tmp.write_text(json.dumps(d), encoding='utf-8')
    os.replace(tmp, p)


def tidy(text):
    """Strip control / invisible / direction-override characters, cap blank lines."""
    text = ''.join(c for c in text.replace('\r\n', '\n') if c == '\n' or unicodedata.category(c)[0] != 'C')
    return re.sub(r'\n{3,}', '\n\n', re.sub(r'[^\S\n]+', ' ', text)).strip()


def creator_uid(S, game, d_econ):
    return next((u['uid'] for u in d_econ['uploads'] if u['file'] == game and not S.is_tc(u)), None)


def is_creator(S, uid, secret, creator, d_econ):
    """The upload's owner holding the owner secret (a bare uid is never enough)."""
    return bool(uid and uid == creator and (d_econ['users'].get(uid) or {}).get('ownerHash') and S.owner_ok(uid, secret, d_econ))


def listing(S, game, before, viewer, secret):
    with S.ECON_LOCK:
        e = S.econ_load()
    creator = creator_uid(S, game, e)
    viewer = viewer if viewer and S.UID.match(viewer) and S.owner_ok(viewer, secret, e) else None
    with S.BANS_LOCK:
        bans = S.ban_load()
    hidden_uids = {S.norm_uid(x) for x in bans['uids']}
    shadow_uids = {S.norm_uid(x) for x in bans['shadow_uids']}
    hidden_names = {S.norm_name(x) for x in bans['names']}
    shadow_names = {S.norm_name(x) for x in bans['shadow_names']}
    with LOCK:
        items = load(S.DATA)['items']
    tops, replies = [], {}
    for k, c in items.items():
        name = S.norm_name(c['name'])
        if c['game'] != game or c.get('deleted') or c['uid'] in hidden_uids or name in hidden_names:
            continue
        if c['uid'] != viewer and (c['uid'] in shadow_uids or name in shadow_names):   # shadow ban: only its author sees it
            continue
        out = {'id': int(k), 'name': c['name'], 'text': c['text'], 't': c['t'], 'likes': len(c['likes']),
               'liked': viewer in c['likes'], 'creator': c['uid'] == creator and c.get('owner', False)}
        (replies.setdefault(c['parent'], []) if c['parent'] else tops).append(out)
    total = len(tops) + sum(len(replies.get(t['id'], [])) for t in tops)
    tops.sort(key=lambda c: -c['id'])   # newest first; ids only grow, so `before` pages never repeat
    if before:
        tops = [c for c in tops if c['id'] < before]
    for t in tops[:PAGE]:
        t['replies'] = sorted(replies.get(t['id'], []), key=lambda c: c['id'])
    return {'comments': tops[:PAGE], 'more': len(tops) > PAGE, 'total': total,
            'mod': is_creator(S, viewer, secret, creator, e)}


def post(S, action, b, ip, secret, xuid):
    """-> (reply, status)."""
    if action not in ('add', 'like', 'report', 'delete'):
        return {'error': 'not found'}, 404
    uid = b.get('uid')
    # the matching header cannot be sent cross-site without a CORS preflight, which this server never grants
    if not isinstance(uid, str) or not S.UID.match(uid) or uid != xuid:
        return {'error': 'bad uid'}, 400
    if S.uid_banned(uid):
        return {'error': 'forbidden'}, 403
    limits = {'add': ((5, 60), (30, 3600)), 'like': ((30, 60), (300, 3600)),
              'report': ((5, 60), (20, 3600)), 'delete': ((60, 60), (600, 3600))}[action]
    for who in ('ip ' + ip, 'uid ' + uid):
        for n, (cap, window) in enumerate(limits):
            if S.ip_upload_limited('comment %s %d %s' % (action, n, who), cap, window):
                return {'error': 'slow down; try again in a little while'}, 429
    with S.ECON_LOCK:
        e = S.econ_load()
        if not S.owner_ok(uid, secret, e):
            return {'error': 'this browser does not hold the owner key'}, 403

    if action == 'add':
        game, text, parent = b.get('game'), b.get('text'), b.get('parent') or 0
        if not isinstance(game, str) or game not in S.known_games():
            return {'error': 'unknown game'}, 404
        if not isinstance(text, str) or type(parent) is not int:
            return {'error': 'bad request'}, 400
        text = tidy(text)
        if not text or len(text) > TEXT_MAX:
            return {'error': 'write 1 to %d characters' % TEXT_MAX}, 400
        u = e['users'].get(uid) or {}
        name = b.get('name').strip() if isinstance(b.get('name'), str) else ''
        if u.get('ownerHash') and u.get('name'):   # a claimed player keeps their saved name
            name = u['name']
        if not S.NAME.match(name) or S.name_banned(name):
            return {'error': 'pick a different player name'}, 400
        with LOCK:
            d = load(S.DATA)
            items = d['items']
            top = items.get(str(parent))
            if parent and (not top or top['game'] != game or top['parent'] or top.get('deleted')):
                return {'error': 'that comment is gone'}, 404
            if len(items) >= TOTAL_MAX or sum(1 for c in items.values() if c['game'] == game) >= PER_GAME \
                    or (parent and sum(1 for c in items.values() if c['parent'] == parent) >= REPLIES_MAX):
                return {'error': 'comments are full here'}, 429
            who = S.sha(d['salt'] + ip)[:16]
            if any(c['game'] == game and c['text'] == S.clean(text) and (c['uid'] == uid or c['ip'] == who)
                   and not c.get('deleted') for c in items.values()):
                return {'error': 'you already said that'}, 409
            i = d['next']
            d['next'] = i + 1
            items[str(i)] = {'game': game, 'parent': parent, 'uid': uid, 'ip': who, 'name': S.clean(name),
                             'text': S.clean(text), 't': S.now_ms(), 'likes': {}, 'reports': {},
                             'owner': is_creator(S, uid, secret, creator_uid(S, game, e), e)}
            save(S.DATA, d)
        return {'id': i}, 200

    cid = b.get('id')
    if type(cid) is not int:
        return {'error': 'bad request'}, 400
    with LOCK:
        d = load(S.DATA)
        c = d['items'].get(str(cid))
        if not c or c.get('deleted'):
            return {'error': 'that comment is gone'}, 404
        who = S.sha(d['salt'] + ip)[:16]
        if action == 'like':
            on = b.get('on')
            if type(on) is not bool:
                return {'error': 'bad request'}, 400
            if on and uid not in c['likes'] and sum(1 for v in c['likes'].values() if v == who) >= LIKES_PER_IP:
                return {'error': 'too many likes from this address'}, 429
            if on:
                c['likes'][uid] = who
            else:
                c['likes'].pop(uid, None)
            save(S.DATA, d)
            return {'likes': len(c['likes']), 'liked': on}, 200
        if action == 'report':
            if uid not in c['reports'] and len(c['reports']) < 100:
                c['reports'][uid] = who
                save(S.DATA, d)
            return {'ok': True}, 200
        if not is_creator(S, uid, secret, creator_uid(S, c['game'], e), e):
            return {'error': 'only the creator of this game can delete comments'}, 403
        for k, other in d['items'].items():
            if k == str(cid) or other['parent'] == cid:
                other['deleted'] = True   # hidden, not erased: recoverable from the file
        save(S.DATA, d)
    return {'ok': True}, 200


def handle_get(S, h, url):
    if S.ip_upload_limited('comments ' + S.request_ip(h), 600, 600):
        return h.send_json({'error': 'too many requests; try again later'}, 429)
    q = urllib.parse.parse_qs(url.query)
    before = q.get('before', [''])[0]
    return h.send_json(listing(S, q.get('game', [''])[0], int(before) if before.isdigit() and len(before) < 12 else 0,
                               h.headers.get('X-Uid'), h.headers.get('X-Owner')))


def handle_post(S, h, url):
    return h.send_json(*post(S, url.path[len('/comments/'):], h.body_json(), S.request_ip(h),
                             h.headers.get('X-Owner'), h.headers.get('X-Uid')))


if __name__ == '__main__':
    cmd = sys.argv[1:2]
    args = sys.argv[2:]
    default = Path(os.environ.get('BANLAND_DATA') or Path(__file__).resolve().parents[3] / 'work/wasm-client')
    if cmd == ['reports']:
        for k, c in load(args[0] if args else default)['items'].items():
            if c['reports'] and not c.get('deleted'):
                print('#%s  %d report(s)  %s\n    %s: %s' % (k, len(c['reports']), c['game'], c['name'], c['text'].replace('\n', ' ')))
    elif cmd == ['delete'] and args:
        data = args[1] if len(args) > 1 else default
        d = load(data)   # ponytail: no cross-process lock; a post in the same instant could undo this, rerun then
        hit = [c for k, c in d['items'].items() if k == args[0] or str(c['parent']) == args[0]]
        for c in hit:
            c['deleted'] = True
        save(data, d)
        print('hid', len(hit))
    else:
        print(__doc__)
