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

# G: outer guard with real dtor (EH prologue) + explicit base store; CSE may fold
variants['G'] = HDR + '''
struct HideGuard {
    void* s;
    __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    HideGuard g(self);
    fn_004f0840(self);
    *(void**)self=g_0826e94;
    if (flags&1) ::operator delete(self);
    return self;
}
'''

# H: guard dtor stores base; whole-function scope; delete via && to alter scheduling
variants['H'] = HDR + '''
struct HideGuard {
    void* s;
    __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
};
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    HideGuard g(self);
    fn_004f0840(self);
    (void)(flags && (::operator delete(self), 0));
    return self;
}
'''

# I: inner guard dtor stores base; delete moved outside but flagged no-throw pointer
variants['I'] = HDR + '''
typedef void (__cdecl* DeleteFn)(void*);
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    struct HideGuard {
        void* s;
        __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
        __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
    } g(self);
    fn_004f0840(self);
    DeleteFn d = &operator delete;
    if (flags&1) d(self);
    return self;
}
'''

# J: two sequential guards: first dtor base store at inner scope, second trivial keeps EH alive
variants['J'] = HDR + '''
struct HideGuard {
    void* s;
    __forceinline HideGuard(void* p):s(p){*(void**)p=g_0826fec;}
    __forceinline ~HideGuard(){*(void**)s=g_0826e94;}
};
struct KeepAlive { __forceinline KeepAlive(void*){} __forceinline ~KeepAlive(){ volatile int x=0; (void)x; } };
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
    KeepAlive ka(self);
    { HideGuard g(self); fn_004f0840(self); }
    if (flags&1) ::operator delete(self);
    return self;
}
'''

pathlist = []
for k, v in variants.items():
    p = G / ('vf2_%s.cpp' % k)
    p.write_text(v)
    pathlist.append(str(p))

man = G / 'vf2_manifest.json'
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
    key = Path(r['source']).stem.replace('vf2_','')
    if r['status']!='complete':
        print(key,'FAIL',open(r['object'].replace('candidate.obj','compile.log')).read()[-400:]); continue
    for n,c,rel in match.coff_functions(Path(r['object']).read_bytes()):
        if n.startswith('@fn_004f0b60'):
            print(key, len(c), c.hex(' '))
