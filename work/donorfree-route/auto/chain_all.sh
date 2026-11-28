cd /c/Users/colin/RoConstruct/work/donorfree-route
w() { while powershell -NoProfile -Command "if (Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | Where-Object { \$_.CommandLine -match '$1' }) { exit 0 } else { exit 1 }"; do sleep 20; done; }
w 'fixloop.py'
echo "== convert all exacts $(date +%H:%M)"
SE_JOBS=12 python stub_exact.py --all-exact 2>&1 | tail -3
w 'tmplinst.py'
echo "== tmplinst: $(tail -1 auto/tmplinst_run.txt)"
echo "== fixloop link-all exact-first $(date +%H:%M)"
ROC_LINK_ALL=1 ROC_EXACT_FIRST=1 python fixloop.py 2>&1
echo "== done $(date +%H:%M)"
