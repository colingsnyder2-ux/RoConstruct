"""drop_check.py BEFORE.rsp AFTER.rsp: static preflight - symbols referenced in AFTER (obj undefs, lib member undefs,
alias TOs from rsp and obj .drectve) that BEFORE defined (objs or lib members) but AFTER does not. Exit 1 if any.
Catches drops/swaps that would add unresolved symbols before a 5-minute link (playsolo78/78b)."""
import os, re, sys, objdefs
def model(rsp):
    objs = [l.strip().strip('"') for l in open(rsp) if l.strip().strip('"').lower().endswith('.obj') and os.path.exists(l.strip().strip('"'))]
    libs = [l.strip().strip('"') for l in open(rsp) if l.strip().strip('"').lower().endswith('.lib') and os.path.exists(l.strip().strip('"'))]
    d, u, to = set(), set(), set()
    for p in objs:
        d.update(objdefs.syms(p)); u.update(objdefs.syms(p, True))
        for n, raw in objdefs.sections(p):
            if n == '.drectve': to.update(m.decode('latin1').strip('"') for m in re.findall(rb'/alternatename:[^= ]+=([^ "\x00]+)', raw, re.I))
    for l in open(rsp):
        m = re.match(r'"?/alternatename:[^=]+=(.*?)"?$', l.strip())
        if m: to.add(m.group(1))
    for p in libs:
        for m in objdefs.lib_members(p):
            try: d.update(objdefs.syms(m))
            except Exception: pass
    u |= objdefs.lib_undefs(rsp)
    return d, u | to
if __name__ == '__main__':
    d0, _ = model(sys.argv[1]); d1, r1 = model(sys.argv[2])
    lost = sorted((r1 & d0) - d1)
    for s in lost[:20]: print('DROPCHECK lost definer:', s[:120])
    print('drop_check: %d referenced symbols lose their only definer' % len(lost)); sys.exit(1 if lost else 0)
