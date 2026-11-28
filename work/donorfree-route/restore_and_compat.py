import os, subprocess, sys
from pathlib import Path
h=Path(__file__).parent
env=os.environ.copy()
env.pop("QT_TAG", None)
subprocess.run([sys.executable,"restore_baseline.py","0"],cwd=h,env=env,check=True)
env["QT_TAG"]="Compat"
subprocess.run([sys.executable,"compat_variant.py","0","--results", "../2008-06/native-check-runs/20261128-085050-97d575e5/results.json"],cwd=h,env=env,check=True)
