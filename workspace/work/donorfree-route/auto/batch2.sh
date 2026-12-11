cd /c/Users/colin/RoConstruct
while powershell -NoProfile -Command "if (Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | Where-Object { \$_.CommandLine -match 'grab_changed' }) { exit 0 } else { exit 1 }"; do sleep 15; done
python work/donorfree-route/auto/batch2.py
python rebuild/2008-06/tests/native_check_runner.py run work/donorfree-route/auto/rebuild_batch2.json --workers 6 > work/donorfree-route/auto/batch2_build.txt 2>&1
tail -1 work/donorfree-route/auto/batch2_build.txt | python -c "import json,sys;d=json.loads(sys.stdin.read());print('batch2 compiled',d['compiled_sources'],'failed',d['failed_sources']);open(r'C:\Users\colin\RoConstruct\work\donorfree-route\linkexp\qt_results.txt','a').write(d['results']+chr(10))"
