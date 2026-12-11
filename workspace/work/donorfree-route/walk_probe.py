"""Frida crash probe running the walk_test script: python walk_probe.py NAME [secs]"""
import json, sys
import auto_link_triage as t, walk_test as w
t.PLAYSOLO_LUA = w.PROBE
n = sys.argv[1]
print(json.dumps(t.probe_exe(t.ROOT / f'out/one-build/run/{n}.exe', t.ROOT / f'out/one-build/run/{n}.map', int(sys.argv[2]) if len(sys.argv) > 2 else 40), indent=1))
