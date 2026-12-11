"""Convert the binary ('<roblox!') places of the games library to 2008 XML with place_to_2008.py (Lune deserialize ->
2008 down-conversion). Output cache: work/wasm-client/games-converted/<games/...rbxl>; report:
work/wasm-client/games-convert-report.json {file: {"ok": bool, "bytes": n, "reason": str, "s": secs}}. Only missing outputs run.
usage: python convert_binary_games.py [substring]"""
import json, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import stage_games as sg

OUT = sg.ROOT / 'work/wasm-client/games-converted'
REPORT = sg.ROOT / 'work/wasm-client/games-convert-report.json'
HERE = Path(__file__).resolve().parent


def binary_sources(only=''):
    """-> [(rel, source path)] for every binary place, with the same names stage_games uses."""
    return [(rel, f) for _t, _c, _o, _ti, rel, f in sg.entries() if only in rel and f.read_bytes()[:8] == b'<roblox!']


def convert(item):
    rel, src = item
    dst = OUT / rel
    t0 = time.time()
    if dst.is_file():
        return rel, {'ok': True, 'bytes': dst.stat().st_size, 'reason': '', 's': 0}
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_suffix('.tmp')
    shutil.copyfile(src, tmp)
    try:
        r = subprocess.run([sys.executable, '-I', str(HERE / 'place_to_2008.py'), str(tmp)], capture_output=True, text=True, timeout=900)
        via = 'lune'
        if r.returncode:   # Lune (rbx-dom) rejects newer property types: fall back to our own parser, which skips them
            shutil.copyfile(src, tmp)
            r = subprocess.run([sys.executable, '-I', str(HERE / 'convert_binary_place.py'), str(src), str(tmp)], capture_output=True, text=True, timeout=900)
            via = 'own parser'
            if r.returncode:
                raise RuntimeError((r.stderr.strip().splitlines() or ['failed'])[-1][:200])
        tmp.replace(dst)
        return rel, {'ok': True, 'bytes': dst.stat().st_size, 'reason': '', 'via': via, 's': round(time.time() - t0, 1)}
    except Exception as e:
        tmp.unlink(missing_ok=True)
        return rel, {'ok': False, 'bytes': 0, 'reason': 'conversion: ' + str(e)[:200], 's': round(time.time() - t0, 1)}


if __name__ == '__main__':
    rep = json.loads(REPORT.read_text()) if REPORT.is_file() else {}
    with ThreadPoolExecutor(4) as ex:
        for rel, r in ex.map(convert, binary_sources(sys.argv[1] if len(sys.argv) > 1 else '')):
            rep[rel] = r
            REPORT.write_text(json.dumps(rep, indent=1))
    print(sum(r['ok'] for r in rep.values()), 'converted,', sum(not r['ok'] for r in rep.values()), 'failed')
