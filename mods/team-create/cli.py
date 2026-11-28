import argparse
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DONOR = ROOT / "work" / "donorfree-route"
EXE_DEFAULT = DONOR / "run" / "RobloxQT.exe"


def cmd_host(args):
    # start relay
    relay_proc = subprocess.Popen(
        [sys.executable, str(Path(__file__).parent / "relay.py"),
         "--host", args.bind, "--port", str(args.port), "--token", args.token])
    time.sleep(1)
    print(f"[host] relay started on {args.bind}:{args.port}")
    print(f"[host] launch Studio with: teamcreate join --host 127.0.0.1 --port {args.port} --token {args.token}")
    try:
        relay_proc.wait()
    except KeyboardInterrupt:
        relay_proc.terminate()


def cmd_join(args):
    print(f"[join] connecting to {args.host}:{args.port} as {args.name}")
    # bridge handles Frida attach + TCP client
    from bridge import Bridge
    b = Bridge(exe=args.exe, host=args.host, port=args.port,
               token=args.token, name=args.name)
    b.run()


def main():
    ap = argparse.ArgumentParser(prog="teamcreate")
    sub = ap.add_subparsers(dest="cmd", required=True)
    h = sub.add_parser("host")
    h.add_argument("--exe", default=str(EXE_DEFAULT))
    h.add_argument("--bind", default="0.0.0.0")
    h.add_argument("--port", type=int, default=7777)
    h.add_argument("--token", default="changeme")
    h.set_defaults(func=cmd_host)
    j = sub.add_parser("join")
    j.add_argument("--exe", default=str(EXE_DEFAULT))
    j.add_argument("--host", default="127.0.0.1")
    j.add_argument("--port", type=int, default=7777)
    j.add_argument("--token", default="changeme")
    j.add_argument("--name", default="Player")
    j.set_defaults(func=cmd_join)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
