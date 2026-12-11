"""Objs that cause LNK2001/2019 but keep no symbol in the final map (all their code was /OPT:REF-dropped).
python dead_undef_objs.py LINKLOG MAP -> prints 'undefs obj' for droppable objs (standalone objs only, not lib members)."""
import re, sys, collections
log, mp = open(sys.argv[1], errors='replace').read(), open(sys.argv[2], errors='replace').read()
cnt = collections.Counter(re.findall(r'^(\S+?) : error LNK20', log, re.M))
kept = collections.Counter(m.split(':')[-1] for m in re.findall(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+\S+\s+[0-9a-f]{8}\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$', mp, re.M))
tot = 0
for o, n in cnt.most_common():
    if '(' in o or o.endswith('.lib'):
        continue
    if kept[o] == 0:
        print(n, o); tot += n
print('droppable undefs', tot, file=sys.stderr)
