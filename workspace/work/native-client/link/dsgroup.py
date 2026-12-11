"""dsgroup.py [GATE] : group rounds/datascan.tsv reloc-differ rows by (our pointer target name | original target name). 12-07: was an ad-hoc scratch script.
Columns of datascan.tsv: our symbol, our obj, ORIGINAL va, size, status, OUR va."""
import sys,pefile,re,json,collections
G = sys.argv[1] if len(sys.argv) > 1 else open('C:/Users/colin/RoConstruct/work/native-client/link/canonical.gate').read().split()[1]
R="C:/Users/colin/RoConstruct/"
o=pefile.PE(R+'clients/2008-06/Roblox.exe',fast_load=True); g=pefile.PE(R+'out/one-build/run/'+G+'.exe',fast_load=True)
reg=json.load(open(R+'work/2008-06/identity-registry.json'))
mp={}
for l in open(R+'out/one-build/run/'+G+'.map',errors='ignore'):
    m=re.match(r'\s*000[1-4]:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})',l)
    if m: mp.setdefault(int(m[2],16),m[1])
d=lambda pe,va:pe.get_dword_at_rva(va-pe.OPTIONAL_HEADER.ImageBase)
c=collections.Counter(); ex={}
for l in open(R+'work/native-client/link/rounds/datascan.tsv',encoding='utf-8'):
    f=l.rstrip('\n').split('\t')
    if not f[4].startswith('reloc-differ'): continue
    off=int(f[4].split('+')[1],16); a=d(g,int(f[5],16)+off); b=d(o,int(f[2],16)+off)
    k=(mp.get(a,hex(a))[:60],(reg.get('%08x'%b,{}).get('name') or hex(b))[:60]); c[k]+=1; ex.setdefault(k,f[0][:50])
for k,n in c.most_common(25): print(n,k[0],'|',k[1],'|',ex[k])
