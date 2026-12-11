"""python chunk_check.py OUTFILE FILE... : exact_check in chunks of 100 (Windows arg limit)."""
import sys,subprocess
from pathlib import Path
R=Path(__file__).resolve().parents[4]; out=open(sys.argv[1],'w'); fs=sys.argv[2:]
if len(fs)==1 and fs[0].startswith('@'): fs=[l.strip() for l in open(fs[0][1:]) if l.strip()]
for i in range(0,len(fs),100):
    p=subprocess.run([sys.executable,str(R/'work/donorfree-route/exact_check.py')]+fs[i:i+100],cwd=R,capture_output=True,text=True)
    out.write(p.stdout+p.stderr); out.flush()
