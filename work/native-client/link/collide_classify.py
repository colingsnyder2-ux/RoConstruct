"""collide_classify.py [RSP]: classify alias-collide.tsv UNKNOWN rows RIGHT/WRONG by original-exe proof.
For FROM: find linked objs with a REL32 reloc to FROM; caller function addr = registry name / ADDR in sym name;
decode E8/E9 rel32 at orig exe caller+off => FROM's original target address. TO's used-body addr from def obj
name/registry. Disagreeing callers -> stays UNKNOWN ('conflict'). Writes alias-collide.tsv (adds cols to/proof)."""
import re, sys, os, json, struct, csv, collections, pefile
HERE = os.path.dirname(os.path.abspath(__file__)); R = os.path.join(HERE, '..', '..', '..')
RSP = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, 'canonical.rsp')
reg = json.load(open(os.path.join(HERE, '..', '..', '2008-06', 'identity-registry.json')))
byname = collections.defaultdict(set)
for a, v in reg.items(): byname[v.get('name')].add(a)
pe = pefile.PE(os.path.join(R, 'clients/2008-06/Roblox.exe'), fast_load=True); base = pe.OPTIONAL_HEADER.ImageBase
def ob(va, n):
    try: return pe.get_data(va - base, n)
    except Exception: return None
AD = re.compile(r'(?:^|[^0-9a-fA-F])([0-9a-f]{8})(?![0-9a-fA-F])', re.I)
def addr_of(s):
    m = AD.search(s); return m.group(1).lower() if m else None
def parse(p):
    d = open(p, 'rb').read()
    if len(d) < 20 or struct.unpack_from('<H', d, 0)[0] != 0x14c: return None
    ns = struct.unpack_from('<H', d, 2)[0]
    ptr, nsym = struct.unpack_from('<II', d, 8); st = ptr + 18 * nsym; opt = struct.unpack_from('<H', d, 16)[0]
    syms = []; i = 0
    while i < nsym:
        o = ptr + 18 * i; nm, val, sec, typ, cls, aux = struct.unpack_from('<8sIhHBB', d, o)
        name = d[st+struct.unpack_from('<I', nm, 4)[0]:].split(b'\0', 1)[0].decode('latin1') if nm[:4] == b'\0\0\0\0' else nm.rstrip(b'\0').decode('latin1')
        syms.append((name, val, sec, typ, cls)); 
        for _ in range(aux): syms.append(None)
        i += 1 + aux
    secs = []
    for k in range(ns):
        o = 20 + opt + 40 * k; secs.append(struct.unpack_from('<II', d, o + 16) + (struct.unpack_from('<I', d, o + 24)[0], struct.unpack_from('<H', d, o + 32)[0], 0))
    return d, syms, secs  # secs: (rawsize, rawptr, relocptr, nreloc, nlinenum)
def run():
    rows = list(csv.reader(open(os.path.join(HERE, 'alias-collide.tsv'), encoding='utf-8'), delimiter='\t'))
    hdr, rows = rows[0], rows[1:]
    global CLS; CLS = {(r[1], r[2]): r[9] for r in csv.reader(open(os.path.join(HERE, 'alias-collide.pre.tsv'), encoding='utf-8'), delimiter='	') if len(r) > 9}
    need = {r[1] for r in rows if r[0] == 'UNKNOWN' or r[0] == 'WRONG'}
    sites = collections.defaultdict(set)  # FROM -> {target addr or None}
    files = list(dict.fromkeys(l.strip().strip('"') for l in open(RSP, encoding='utf-8', errors='replace') if l.strip().strip('"').lower().endswith('.obj')))
    for p in files:
        if not os.path.isfile(p): continue
        raw = open(p, 'rb').read()
        if not any(n.encode('latin1') in raw for n in need if len(n) > 4): continue
        try: r = parse(p)
        except Exception: continue
        if not r: continue
        d, syms, secs = r
        fn = [(v, s, n) for x in syms if x for (n, v, s, t, c) in [x] if t == 0x20 and s > 0]
        for si, (rs, rp, relp, nrel, _) in enumerate(secs, 1):
            for k in range(nrel):
                va, sx, ty = struct.unpack_from('<IIH', d, relp + 10 * k)
                if ty != 0x14 or sx >= len(syms) or not syms[sx]: continue
                nm = syms[sx][0]
                if nm not in need: continue
                cand = [(v, n) for v, s, n in fn if s == si and v <= va]
                if not cand: sites[nm].add(None); continue
                v, fname = max(cand)
                ad = None
                if fname in byname and len(byname[fname]) == 1: ad = next(iter(byname[fname]))
                else: ad = addr_of(fname) or (addr_of(os.path.basename(p)) if len(cand) == 1 else None)
                if not ad: sites[nm].add(None); continue
                off = va - v; code = ob(int(ad, 16) + off - 1, 5)
                if not code or code[0] not in (0xE8, 0xE9): sites[nm].add(None); continue
                t = (int(ad, 16) + off + 4 + struct.unpack('<i', code[1:])[0]) & 0xffffffff
                sites[nm].add('%08x' % t)
    return hdr, rows, sites
def objaddr(o): return addr_of(o)
def main():
    hdr, rows, sites = run()
    out = []; cnt = collections.Counter()
    for r in rows:
        v, f, t, fa, uo, nd, dobjs, src = r[:8]
        proof = ''
        if v in ('UNKNOWN', 'WRONG'):
            s = {x for x in sites.get(f, ()) if x}
            if fa == '?' and len(s) == 1 and None not in sites.get(f, ()): fa = next(iter(s)); proof = 'callsite'
            elif fa == '?' and len(s) >= 1: proof = 'conflict:' + ','.join(sorted(s)) if len(s) > 1 else 'partial'
            elif fa != '?' and s and fa not in s: proof = 'callsite!=name:' + ','.join(sorted(s))
            else: proof = 'name' if fa != '?' else 'nocallsite'
            ua = {objaddr(o) for o in dobjs.split(',')} - {None}
            uao = objaddr(uo)
            if v == 'UNKNOWN' and fa != '?' and uao: v = 'RIGHT' if fa == uao else 'WRONG'
            elif v == 'UNKNOWN' and fa != '?' and len(ua) == 1 and len(dobjs.split(',')) == 1: v = 'RIGHT' if fa in ua else 'WRONG'
        cl = CLS.get((f, t), '')
        if v == 'UNKNOWN' and cl == 'dead': v = 'DEAD'  # FROM never referenced by any linked obj: harmless
        cnt[v] += 1; out.append([v, f, t, fa, uo, nd, dobjs, src, proof, cl])
    with open(os.path.join(HERE, 'alias-collide.tsv'), 'w', encoding='utf-8') as o:
        o.write('\t'.join(hdr[:8] + ['proof', 'class']) + '\n')
        for r in out: o.write('\t'.join(r) + '\n')
    print(dict(cnt), collections.Counter(r[8].split(':')[0] for r in out if r[0] != 'RIGHT'))
if __name__ == '__main__': main()
