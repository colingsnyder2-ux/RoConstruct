"""dz6: match stand-ins whose COL differs only by const-vs-nonconst name-array mangling (3QBDB vs 3PADA). Writes datazero6-aliases.txt"""
import sys, io
src = open('vtable_auto_match.py').read().split('# existing aliases recheck')[0]
exec(src)
import re
rows = [l.rstrip('\n').split('\t') for l in open('vtable-auto-match.tsv', encoding='utf-8')]
out = []
for r in rows:
    if r[4] == 'OK' or 'no_our_vtable_with_col' not in r[4]: continue
    ova = int(r[1], 16); nm, off = col(po, bo, ova)
    alt = nm.replace('3QBDB', '3PADA')
    c = ours.get((alt, off), [])
    if len(c) != 1: print(r[0], 'cands', len(c)); continue
    v = verify(ova, byname[c[0]]); print(r[0], off, v, c[0][-60:])
    if not v[1] and v[0]: out.append('"/alternatename:%s=%s"' % (r[0], c[0]))
open('datazero6-aliases.txt', 'w').write(''.join(x + '\n' for x in out)); print(len(out))
