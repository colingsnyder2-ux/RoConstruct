import json, subprocess, sys
from pathlib import Path
ROOT = Path(r'C:\Users\colin\RoConstruct')
NC = ROOT / 'rebuild/2008-06/native-classes'
addrs = ['0054e6b0','0054f3f0','0054b520','00543670','00544780','005500a0',
         '00540240','0053fa50','005c3ab0','0057ad70','005d8540','005e0c20',
         '0061f730','00595840','0049d480','005cdbf0','007a8290']
srcs = ['native-classes/AutoRecover_%s.cpp' % a for a in addrs if (NC/('AutoRecover_%s.cpp'%a)).exists()]
out = subprocess.run([sys.executable, str(ROOT/'work/donorfree-route/exact_check.py')] + srcs,
                     cwd=ROOT, capture_output=True, text=True)
print(out.stdout)
print(out.stderr[-500:])
