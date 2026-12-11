cd /c/Users/colin/RoConstruct/work/donorfree-route
while powershell -NoProfile -Command "if (Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | Where-Object { \$_.CommandLine -match 'fixloop.py' }) { exit 0 } else { exit 1 }"; do sleep 20; done
echo "== reconvert lost+failed $(date +%H:%M)"
python rename_par.py 8 --addrs renamed/redo_addrs.json 2>&1 | tail -3
echo "== done $(date +%H:%M)"
