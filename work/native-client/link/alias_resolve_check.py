"""alias_resolve_check.py MAP LINKLOG RSP [--fix PREFIX]
Lists rsp /alternatename aliases whose TARGET is defined in MAP but FROM is still unresolved in LINKLOG
(mechanism: link.exe 9.0 resolves /alternatename non-deterministically for alias CHAINS (TO is itself a FROM, in the
rsp or in an obj .drectve) and for FROMs declared more than once (rsp + obj .drectve)). Also prints the static hazards
(chains/dups) found in the rsp + obj directives. --fix PREFIX writes PREFIX-aliases.txt (flattened aliases; replaces
hazardous rsp lines) and PREFIX-droplines.txt (the hazardous rsp lines to drop)."""
import re, sys, os
def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    fix = sys.argv[sys.argv.index('--fix') + 1] if '--fix' in sys.argv else None
    if fix: a.remove(fix)
    if '--safefix' in sys.argv: a.remove(sys.argv[sys.argv.index('--safefix') + 1])
    mp, log, rsp = a[:3]
    defined = set()
    for l in open(mp, errors='replace'):
        p = l.split()
        if len(p) >= 4 and re.match(r'[0-9a-f]{4}:[0-9a-f]{8}$', p[0]): defined.add(p[1])
    unres = set(re.findall(r'unresolved external symbol (\S+)', open(log, errors='replace').read()))
    lines = open(rsp, encoding='utf-8', errors='replace').read().splitlines()
    al = {}; src = {}; order = []
    for l in lines:
        m = re.match(r'"/alternatename:([^=]+)=(.*)"\s*$', l)
        if m:
            al.setdefault(m.group(1), []).append(m.group(2)); order.append((m.group(1), l))
    objal = {}
    for l in lines:
        p = l.strip().strip('"')
        if p.lower().endswith('.obj') and os.path.exists(p):
            for m in re.finditer(rb'/alternatename:([^ \x00]+)', open(p, 'rb').read()):
                f, _, t = m.group(1).decode('latin1').partition('=')
                objal.setdefault(f, []).append((t, os.path.basename(p)))
    bad = []
    for f, ts in al.items():
        if f in unres and any(t in defined for t in ts): bad.append(f)
    for f, ts in objal.items():
        if f not in al and f in unres and any(t in defined for t, _ in ts): bad.append(f); al.setdefault(f, [ts[0][0]])
    print('rsp aliases %d, obj-directive aliases %d' % (len(al), len(objal)))
    print('UNRESOLVED-with-target-defined: %d' % len(bad))
    for f in bad: print('  ', f[:70], '->', al[f][0][:60])
    def final(t):
        n = 0
        while t in al and al[t][0] != t and n < 9:
            t = al[t][0]; n += 1
        return t
    haz = {}; dupobj = {}
    for f, ts in al.items():
        why = []
        if any(t in al and t != f and al[t][0] != t for t in ts): why.append('chain')
        if f in objal: dupobj[f] = 1  # reported only: obj+rsp dup of same FROM, not rewritten
        if len(ts) > 1: why.append('dup-in-rsp')
        if why: haz[f] = why
    print('FROMs also in an obj .drectve: %d' % len(dupobj)); print('static hazards (rsp chain/dup): %d, of which in unresolved: %d' % (len(haz), len([f for f in haz if f in unres])))
    for f in list(haz)[:15]: print('  ', f[:60], haz[f])
    if '--safefix' in sys.argv:  # flatten only chains whose middle links no obj defines and whose final target an obj defines
        sf = sys.argv[sys.argv.index('--safefix') + 1]
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import objdefs
        od = objdefs.defined(rsp); ok = {}; skip = 0
        cand = set(haz) | set(bad)
        for f in cand:
            if f in od: skip += 1; continue
            t = al[f][0]; mids = []
            while t in al and al[t][0] != t and len(mids) < 9: mids.append(t); t = al[t][0]
            if mids and t in od and not any(m in od for m in mids) and not any(x in od for x in al[f][1:]): ok[f] = t
            else: skip += 1
        rspf = {f for f, _ in order}
        open(sf + '-droplines.txt', 'w').write(chr(10).join(l for f, l in order if f in ok) + chr(10))
        open(sf + '-aliases.txt', 'w').write(chr(10).join(sorted('"/alternatename:%s=%s"' % (f, t) for f, t in ok.items())) + chr(10))
        print('safefix', sf, 'flattened', len(ok), 'skipped', skip, '(rsp-owned', len([f for f in ok if f in rspf]), ')')
    if fix:
        drop = [l for f, l in order if f in haz]
        new = sorted({'"/alternatename:%s=%s"' % (f, final(al[f][0])) for f in haz})
        open(fix + '-droplines.txt', 'w').write('\n'.join(drop) + '\n')
        open(fix + '-aliases.txt', 'w').write('\n'.join(new) + '\n')
        print('wrote', fix + '-droplines.txt', len(drop), fix + '-aliases.txt', len(new))
main()
