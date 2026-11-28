"""Mechanically adapt an exact same-hash sibling's AutoRecover source to a non-exact target.
python manual/adapt.py [--write] ADDR...   (no ADDR: every non-init non-exact target with an exact group member)
Pairs address-like operands of the two disassemblies (same masked hash => same instruction order), renames
fn_/g_<8hex> and the E address in E's source. Writes AutoRecover_<T>.cpp only with --write and only if all E-address tokens map."""
import json,re,sys
from pathlib import Path
A=Path(__file__).resolve().parents[1]; R=A.parents[2]; NC=R/'rebuild/2008-06/native-classes'
inv={x['addr']:x for x in json.loads((A/'manual/inventory.json').read_text())}
def dis(a):
    p=(A/('packet_%s.md'%a)).read_text(encoding='utf8',errors='replace')
    i=p.find('## Annotated 2008 disassembly'); j=p.find('\n## ',i+5)
    out=[]
    for l in p[i:j].splitlines()[1:]:
        m=re.match(r'([0-9a-f]{8}) (\S+)\s*(.*)',l)
        if m: out.append((m.group(1),m.group(2),m.group(3).split(' ; ')[0]))
    return out
def consts(d):
    r=[]
    for a,mn,op in d:
        if mn.startswith('j') or mn=='loop': continue   # intra-function branch targets
        for c in re.findall(r'0x([0-9a-f]{6})\b',op): r.append(c)
    return r
def adapt(t,e):
    try: dt,de=dis(t),dis(e)
    except OSError: return None,'no packet'
    if len(dt)!=len(de) or [x[1] for x in dt]!=[x[1] for x in de]: return None,'disasm shape differs'
    ct,ce=consts(dt),consts(de)
    if len(ct)!=len(ce): return None,'const count differs'
    m={e[2:]:t[2:]}
    for x,y in zip(ce,ct):
        if m.setdefault(x,y)!=y: return None,'ambiguous %s'%x
    src=(NC/('AutoRecover_%s.cpp'%e)).read_text()
    miss=set()
    def sub2(mo):
        k=mo.group(1)[2:]
        if k in m: return mo.group(0)[:mo.start(1)-mo.start(0)]+'00'+m[k]
        miss.add(mo.group(0)); return mo.group(0)
    new=re.sub(r'(?<![0-9A-Fa-f])(00[0-9a-f]{6})(?![0-9a-f])',sub2,src)
    new=re.sub(r'\b0x00?([0-9a-f]{6,8})\b',lambda mo:mo.group(0),new)
    if miss: return None,'unmapped '+','.join(sorted(miss))
    return new,'ok'
if __name__=='__main__':
    w='--write' in sys.argv; ar=[a for a in sys.argv[1:] if not a.startswith('--')]
    if not ar: ar=[a for a,x in inv.items() if not x['init'] and not x['exact'] and not x['native'] and x['gexact']]
    for t in ar:
        x=inv[t]; done=False; last=None
        for e in x['gexact']:
            if not (NC/('AutoRecover_%s.cpp'%e)).exists(): continue
            new,why=adapt(t,e)
            if new:
                print(t,'<-',e,'ok'); done=True
                if w: (NC/('AutoRecover_%s.cpp'%t)).write_text(new)
                break
            last=(e,why)
        if not done: print(t,'FAIL',last if x['gexact'] else '')
