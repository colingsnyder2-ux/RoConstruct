import json, subprocess, sys, shutil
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

# A: inner scope guard (ctor=derived, dtor=base), delete after
variants['A'] = HDR + '''
struct G { void* s; __forceinline G(void* p):s(p){*(void**)p=g_0826fec;} __forceinline ~G(){*(void**)s=g_0826e94;} };
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  { G g(self); fn_004f0840(self); }
  if (flags&1) ::operator delete(self);
  return self;
}
'''

# C: __try/__finally with explicit stores, empty finally
variants['C'] = HDR + '''
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  __try {
    *(void**)self=g_0826fec;
    fn_004f0840(self);
    *(void**)self=g_0826e94;
    if (flags&1) ::operator delete(self);
    return self;
  } __finally { }
}
'''

# D: __try/__except(1) with explicit stores
variants['D'] = HDR + '''
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  __try {
    *(void**)self=g_0826fec;
    fn_004f0840(self);
    *(void**)self=g_0826e94;
    if (flags&1) ::operator delete(self);
    return self;
  } __except(1) { return 0; }
}
'''

# E: whole-function guard whose dtor stores base, but delete happens inside a nested earlier scope
variants['E'] = HDR + '''
struct G { void* s; __forceinline G(void* p):s(p){*(void**)p=g_0826fec;} __forceinline ~G(){*(void**)s=g_0826e94;} };
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  G g(self);
  fn_004f0840(self);
  if (flags&1) { ::operator delete(self); }
  return self;
}
'''

# F: two guards - outer dtor stores base, inner guard forces call; delete between
variants['F'] = HDR + '''
struct Outer { void* s; __forceinline Outer(void* p):s(p){*(void**)p=g_0826fec;} __forceinline ~Outer(){*(void**)s=g_0826e94;} };
struct Inner { void* s; __forceinline Inner(void* p):s(p){} __forceinline ~Inner(){ fn_004f0840(s); } };
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  Outer o(self);
  { Inner in(self); }
  if (flags&1) ::operator delete(self);
  return self;
}
'''

pathlist = []
for k, v in variants.items():
    p = G / ('vf_%s.cpp' % k)
    p.write_text(v)
    pathlist.append(str(p))

man = G / 'vf_manifest.json'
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
    key = Path(r['source']).stem.replace('vf_','')
    if r['status']!='complete':
        print(key,'FAIL',open(r['object'].replace('candidate.obj','compile.log')).read()[-500:]); continue
    for n,c,rel in match.coff_functions(Path(r['object']).read_bytes()):
        if n.startswith('@fn_004f0b60'):
            print(key, len(c), c.hex(' '))
