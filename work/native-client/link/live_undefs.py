"""Unresolved symbols referenced from code that survives /OPT:REF (real call-to-0 risks).
python live_undefs.py LINKLOG MAP [-v]. LNK2001 (no function named) counts as live when the referencing obj keeps any symbol."""
import re, sys
log, mp = open(sys.argv[1], errors='replace').read(), open(sys.argv[2], errors='replace').read()
kept = {}
for sym_, obj_ in re.findall(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', mp, re.M):
    kept.setdefault(sym_, set()).add(obj_.split(':')[-1])
kept_objs = set(m.split(':')[-1] for m in re.findall(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+\S+\s+[0-9a-f]{8}\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', mp, re.M))
live = {}
for l in log.splitlines():
    if 'error LNK20' not in l:
        continue
    obj = l.split(' : ')[0]
    obj = re.sub(r'^.*\((.*)\)$', r'\1', obj)
    m = re.search(r'unresolved external symbol (?:"[^"]*" )?\(?(\S+?)\)?(?: referenced in function (?:"[^"]*" )?\(?(\S+?)\)?)?$', l)
    if not m:
        continue
    sym, fn = m.group(1), m.group(2)
    if (fn and obj in kept.get(fn, ())) or (not fn and obj in kept_objs):
        live.setdefault(sym, set()).add(fn or obj)
print('live undefs', len(live))
if '-v' in sys.argv:
    for s, r in sorted(live.items()):
        print(s[:110], '<-', ' '.join(sorted(r))[:120])
