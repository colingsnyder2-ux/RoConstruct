"""Serial post-audit for exact AutoRecover candidates (owner use).

Usage: python auto/manual/gemini/postaudit.py ADDR [ADDR...]
Checks source hygiene and prints the facts needed before appending to llm_candidates.txt:
  fake_names, own_class, forbidden tokens/hardcoded addresses, and external DEF from the
  newest native-check-runs results.json that mentions the draft.
"""
import json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[5]
H = ROOT / 'work/donorfree-route'
M = H / 'auto/manual'
NC = ROOT / 'rebuild/2008-06/native-classes'
sys.path.insert(0, str(M))
sys.path.insert(0, str(ROOT))
import lib
from roc.rebuild import coff_externals

RUNS = ROOT / 'work/2008-06/native-check-runs'


def strip_comments(src):
    src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    return re.sub(r'//[^\n]*', '', src)


def newest_result(addr):
    srcname = 'AutoRecover_%s.cpp' % addr
    hits = []
    for p in RUNS.glob('*/results.json'):
        try:
            txt = p.read_text(errors='replace')
        except OSError:
            continue
        if srcname in txt and addr in txt:
            hits.append((p.stat().st_mtime, p))
    hits.sort(reverse=True)
    return hits[0][1] if hits else None


def main():
    for addr in sys.argv[1:]:
        f = NC / ('AutoRecover_%s.cpp' % addr)
        src = f.read_text(errors='replace')
        code = strip_comments(src)
        rp = newest_result(addr)
        obj, target = None, None
        if rp:
            rows = json.loads(rp.read_text(errors='replace'))
            rows = rows if isinstance(rows, list) else rows.get('results', [])
            for r in rows:
                if ('AutoRecover_%s.cpp' % addr) in json.dumps(r):
                    obj = r.get('object')
                    for c in r.get('checks', []):
                        if c.get('addr') == addr:
                            target = (c.get('symbol'), c.get('status'), c.get('score'))
        exts = coff_externals(Path(obj).read_bytes()) if obj and Path(obj).exists() else {}
        defs = {n: d for n, d in exts.items() if d and (not target or n == target[0])}
        bad = [t for t in ('__emit', '__asm', '_asm') if re.search(r'\b%s\b' % re.escape(t), code)]
        hard = re.findall(r'0x00[4-9a-f][0-9a-f]{5}', code)
        print('%s fake_names=%s own_class=%s forbidden=%s hardcoded=%s' %
              (addr, lib.fake_names(src), lib.own_class(src), bad, hard[:4]))
        print('   target=%s object=%s' % (target, obj))
        print('   DEF=%s' % (defs if defs else 'NONE'))
        print('   results=%s' % rp)


if __name__ == '__main__':
    main()
