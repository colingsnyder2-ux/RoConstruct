"""relat.py GATE SYM_SUBSTR OFF : for a datascan row (rounds/datascan-GATE.tsv) print the pointer at +OFF in the original
and in ours, with the map/registry names of both targets. 12-07: reloc-differ rows were inspected by hand."""
import sys, os, struct, bisect
gate, sub, off = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
os.environ['DS_GATE'] = gate
H = os.path.dirname(os.path.abspath(__file__)); g = {'__file__': os.path.join(H, 'datascan.py')}
exec(open(g['__file__']).read().split('def orig_addr')[0], g)
ob, obase, gb, gbase = g['ob'], g['obase'], g['gb'], g['gbase']
row = next(l.rstrip('\n').split('\t') for l in open(os.path.join(H, 'rounds', 'datascan-%s.tsv' % gate)) if sub in l.split('\t')[0])
ov, mv = int(row[2], 16), int(row[5], 16)
po = struct.unpack('<I', gb[ov + off - gbase:ov + off - gbase + 4])[0]; pm = struct.unpack('<I', ob[mv + off - obase:mv + off - obase + 4])[0]
mp = {}
for l in open(os.path.join(g['R'], 'out/one-build/run', gate + '.map'), errors='replace'):
    p = l.split()
    if len(p) >= 3 and len(p[2]) == 8:
        try: mp.setdefault(int(p[2], 16), p[1])
        except ValueError: pass
reg = g['reg']; rn = {}
for k, v in (reg.items() if isinstance(reg, dict) else []):
    try: rn[int(k, 16)] = v if isinstance(v, str) else (v.get('name') or v.get('symbol') or str(v))[:120]
    except (ValueError, AttributeError): pass
print(row[0][:90]); print('orig +%x -> %08x %s' % (off, po, str(rn.get(po, '?'))[:110])); print('ours +%x -> %08x %s' % (off, pm, mp.get(pm, '?')[:110]))
