"""All first-chance exceptions until crash reporter: python exc_probe.py NAME [secs] -> last N with symbols"""
import auto_link_triage as t, walk_test as w, frida, time, bisect, re, sys
n = sys.argv[1]; secs = int(sys.argv[2]) if len(sys.argv) > 2 else 25
exe = t.ROOT / f'out/one-build/run/{n}.exe'
rows = []
for l in open(t.ROOT / f'out/one-build/run/{n}.map', errors='replace'):
    p = l.split()
    if len(p) >= 4 and re.match(r'000\d:', p[0]) and re.match(r'^[0-9a-f]{8}$', p[2]): rows.append((int(p[2], 16), p[1], p[-1]))
rows.sort(); ad = [r[0] for r in rows]
def sym(a):
    if not 0x401000 <= a < 0xa00000: return hex(a)
    i = bisect.bisect(ad, a) - 1; return '%s+0x%x [%s]' % (rows[i][1][:110], a - rows[i][0], rows[i][2])
js = r'''Process.setExceptionHandler(function(d){var bt=Thread.backtrace(d.context,Backtracer.FUZZY).slice(0,16).map(a=>a.toString());
send({type:d.type,addr:d.address.toString(),bt:bt});return false;});
var p=Module.findExportByName('user32.dll','MessageBoxA');if(p)Interceptor.attach(p,{onEnter:function(a){send({type:'msgbox',addr:'0',bt:[]});}});'''
pid = frida.spawn([str(exe), str(t.RBXL), '-script', w.PROBE], cwd=str(exe.parent))
s = frida.attach(pid).create_script(js); hits = []
s.on('message', lambda m, d: hits.append(m.get('payload', m)))
s.load(); frida.resume(pid); t0 = time.time()
while time.time() - t0 < secs and not any(h.get('type') == 'msgbox' for h in hits): time.sleep(0.1)
try: frida.kill(pid)
except Exception: pass
print('total', len(hits))
for h in hits[-4:]:
    print(h.get('type'), h.get('addr'))
    for a in h.get('bt', []):
        v = int(a, 16)
        if 0x401000 <= v < 0xa00000: print('  ', sym(v))
