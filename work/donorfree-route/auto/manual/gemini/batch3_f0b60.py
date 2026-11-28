import json, subprocess, sys
from pathlib import Path
ROOT = Path(r'C:\Users\colin\RoConstruct')
G = ROOT / 'work/donorfree-route/auto/manual/gemini'
sys.path.insert(0, str(ROOT))
from roc import match

HDR = '''// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);
'''

variants = {}

# P: placement-new guard + explicit destructor call (no implicit dtor at scope end)
variants['P'] = HDR + '''
#include <new>
struct HideGuard {
    void* s;
    __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    char buf[sizeof(HideGuard)];
    HideGuard* g = new (buf) HideGuard(self);
    fn_004f0840(self);
    g->~HideGuard();
    if (flags&1) ::operator delete(self);
    return self;
}
'''

# K: guard holds pointer to flags; dtor store then conditional delete
variants['K'] = HDR + '''
struct HideGuard {
    void* s; unsigned* pf;
    __forceinline HideGuard(void* p, unsigned* f):s(p),pf(f){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94; if (*pf&1) ::operator delete(s);}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    HideGuard g(self, &flags);
    fn_004f0840(self);
    return self;
}
'''

# L: guard holds flags by value; dtor store then conditional delete (no local bool)
variants['L'] = HDR + '''
struct HideGuard {
    void* s; unsigned f;
    __forceinline HideGuard(void* p, unsigned v):s(p),f(v){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94; if (f&1) ::operator delete(s);}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    HideGuard g(self, flags);
    fn_004f0840(self);
    return self;
}
'''

pathlist = []
for k, v in variants.items():
    p = G / ('vf3_%s.cpp' % k)
    p.write_text(v)
    pathlist.append(str(p))

man = G / 'vf3_manifest.json'
man.write_text(json.dumps({'compiler_build':21022,'jobs':[{'source':str(p)} for p in pathlist]}))
out = subprocess.run([sys.executable, str(ROOT/'rebuild/2008-06/tests/native_check_runner.py'),'run',str(man),'--workers','1'],capture_output=True,text=True,cwd=str(ROOT))
try:
    d = json.loads(out.stdout.strip().splitlines()[-1])
except Exception:
    print(out.stdout[-2000:]); print(out.stderr[-2000:]); sys.exit(1)
print('state', d['state'])
if d['state']!='complete':
    print(d.get('issues')); sys.exit(1)
rows = json.load(open(d['results']))
for r in rows:
    key = Path(r['source']).stem.replace('vf3_','')
    if r['status']!='complete':
        print(key,'FAIL',open(r['object'].replace('candidate.obj','compile.log')).read()[-400:]); continue
    for n,c,rel in match.coff_functions(Path(r['object']).read_bytes()):
        if n.startswith('@fn_004f0b60'):
            print(key, len(c), c.hex(' '))
