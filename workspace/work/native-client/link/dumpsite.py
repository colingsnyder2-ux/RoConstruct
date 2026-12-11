"""dumpsite.py DUMP [MAP]: one-line crash site from a WER minidump: eip, faulting instr, map function+offset, regs.
MAP defaults to out/one-build/run/<exe>.map (exe name from the dump filename). Replaces manual cdb + map scans."""
import sys, subprocess, re, os, bisect
CDB = r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x86\cdb.exe"
d = sys.argv[1]; exe = os.path.basename(d).split('.exe')[0]
m = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(__file__), '..', '..', '..', 'out', 'one-build', 'run', exe + '.map')
o = subprocess.run([CDB, '-z', d, '-c', '.ecxr;r;u @eip L1;kb 8;q'], capture_output=True, text=True, errors='replace').stdout
regs = re.search(r'eax=.*?\n.*?eip=(\w+).*', o)
eip = int(re.search(r'eip=(\w+)', o.split('.ecxr')[-1]).group(1), 16)
ins = [l for l in o.splitlines() if re.match(r'^[0-9a-f]{8} [0-9a-f]+\s+\w', l)]
A = []
for l in open(m, errors='ignore'):
    t = l.split()
    if len(t) >= 3 and t[0].startswith('0001:') and re.fullmatch('[0-9a-f]{8}', t[2]): A.append((int(t[2], 16), t[1], t[-1]))
A.sort(); i = bisect.bisect_right(A, (eip, '\xff')) - 1
fn = '%s+0x%x [%s]' % (A[i][1], eip - A[i][0], A[i][2]) if i >= 0 and eip - A[i][0] < 0x10000 else 'outside exe (module fault)'
print('eip=%08x %s' % (eip, fn)); print('instr:', ins[0] if ins else '?')
print(' '.join(re.findall(r'\b(e[a-ds][xip]|e[sd]i|ebp|esp)=(\w+)', o.split('.ecxr')[-1])[0:0]) or regs.group(0).replace('\n', ' ') if regs else '')
