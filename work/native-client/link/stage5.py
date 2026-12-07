"""stage5.py [GATE] : Stage 5 byte-exact baseline, one line per axis (default gate = canonical.gate).
imports: (dll, name/ordinal) set diff original vs ours; sections: name/characteristics/raw-size diffs.
Function and data axes come from bodydiff_check.py / missing_check.py / dataref_check.py (counts appended if their outputs exist)."""
import sys, os, pefile, collections
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.abspath(os.path.join(H, '../../..'))
g = sys.argv[1] if len(sys.argv) > 1 else open(os.path.join(H, 'canonical.gate')).read().split()[1]
o = pefile.PE(os.path.join(R, 'clients/2008-06/Roblox.exe')); u = pefile.PE(os.path.join(R, 'out/one-build/run/%s.exe' % g))
def imps(p):
    s = set()
    for e in getattr(p, 'DIRECTORY_ENTRY_IMPORT', []):
        for i in e.imports: s.add((e.dll.decode().lower(), i.name.decode() if i.name else '#%d' % i.ordinal))
    return s
io, iu = imps(o), imps(u)
with open(os.path.join(H, 'rounds/imports-diff.tsv'), 'w') as f:  # input of import_callers.py (both directions)
    for k, s in (('missing', io - iu), ('extra', iu - io)):
        for d, n in sorted(s): f.write('%s\t%s\t%s\n' % (k, d, n))
print('imports: orig %d ours %d | missing %d extra %d' % (len(io), len(iu), len(io - iu), len(iu - io)))
for k, s in (('missing', io - iu), ('extra', iu - io)):
    c = collections.Counter(d for d, _ in s); print('  %s by dll:' % k, ' '.join('%s=%d' % x for x in c.most_common(8)))
def secs(p): return {s.Name.rstrip(b'\0').decode(): (s.Characteristics, s.Misc_VirtualSize, s.SizeOfRawData) for s in p.sections}
so, su = secs(o), secs(u)
print('sections: orig', ' '.join('%s:%x' % (n, v[1]) for n, v in so.items()))
print('          ours', ' '.join('%s:%x' % (n, v[1]) for n, v in su.items()))
