"""Classify STOPGAP reasons. Usage: python stopgap_triage.py -> stopgap-triage.tsv + counts."""
import re, os, collections
R = 'C:/Users/colin/RoConstruct/'
D = R + 'rebuild/2008-06/native-classes/'
OUT = R + 'work/native-client/link/'
RULES = [
 ('functorinst-vc9', r'^FunctorInst_'),
 ('vc9-limit', r'VC9|C2770|C3190|SFINAE'),
 ('local-class-name', r'local-class-name|renamed from|class renamed|unit-local|local struct|unit-local stub|local stubs|stub classes'),
 ('data-stand-in', r'stand-in|fallback IAT|static initializer|global'),
 ('toy-analog', r'analog|draft|not exact|NOT BYTE-EXACT|functional|toy|reproduce|argument order'),
 ('missing-callee', r'missing|callee|undeclared|decl'),
 ('no-original-helper', r'not in the 2008 binary|helper|no original'),
 ('server-mined-unit', r'mined|server-exact|unit copy|server unit|variant'),
]
rows = []
for name in open(OUT + 'stopgap-list.txt').read().split():
    p = D + name
    txt = open(p, encoding='utf-8', errors='replace').read()
    ctx = ' '.join(l for l in txt.splitlines() if 'stopgap' in l.lower())[:300]
    cls = 'other'
    for c, rx in RULES:
        if re.search(rx, name if c == 'functorinst-vc9' else ctx, re.I):
            cls = c; break
    addrs = sorted(set(a.lower() for a in re.findall(r'(?<![0-9A-Fa-f])(00[4-9][0-9a-fA-F]{5})(?![0-9A-Fa-f])', ctx + ' ' + name)))
    ex = [a for a in addrs if os.path.exists(R + 'src/2008-06/%s.cpp' % a)]
    rows.append((name, cls, ','.join(addrs), ','.join(ex), ctx[:120].replace('\t', ' ')))
with open(OUT + 'stopgap-triage.tsv', 'w', encoding='utf-8') as f:
    f.write('file\tclass\taddrs\tserver_exact_src\tcomment\n')
    for r in rows: f.write('\t'.join(r) + '\n')
c = collections.Counter(r[1] for r in rows)
ce = collections.Counter(r[1] for r in rows if r[3])
for k, v in c.most_common(): print(k, v, 'with-server-exact', ce[k])
