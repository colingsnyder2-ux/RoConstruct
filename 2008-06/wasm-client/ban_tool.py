#!/usr/bin/env python3
"""Manage persistent Banland name, UID, and IP bans.

Examples:
  python ban_tool.py add-name princess
  python ban_tool.py add-uid a5264de3d0e6c369
  python ban_tool.py add-ip 203.0.113.7
  python ban_tool.py add-shadow-name princess
  python ban_tool.py add-shadow-uid a5264de3d0e6c369
  python ban_tool.py list
  python ban_tool.py remove-name princess
  python ban_tool.py remove-uid a5264de3d0e6c369
  python ban_tool.py remove-ip 203.0.113.7
  python ban_tool.py remove-shadow-name princess
  python ban_tool.py remove-shadow-uid a5264de3d0e6c369
"""
import argparse
import ipaddress
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))

import serve  # noqa: E402


def valid_uid(value):
    return bool(serve.UID.match(value.strip().casefold()))


def valid_ip(value):
    try:
        ipaddress.ip_address(serve.norm_ip(value))
        return bool(serve.norm_ip(value))
    except ValueError:
        return False


def change(kind, action, value):
    value = value.strip()
    if kind in ('name', 'shadow_name'):
        value = serve.norm_name(value)
    elif kind in ('uid', 'shadow_uid'):
        value = serve.norm_uid(value)
        if not valid_uid(value):
            raise SystemExit('bad uid (expected 16 hexadecimal characters)')
    elif kind == 'ip':
        value = serve.norm_ip(value)
        if not valid_ip(value):
            raise SystemExit('bad ip address')
    field = {'name': 'names', 'uid': 'uids', 'ip': 'ips', 'shadow_name': 'shadow_names', 'shadow_uid': 'shadow_uids'}[kind]
    with serve.BANS_LOCK:
        d = serve.ban_load()
        if kind in ('name', 'shadow_name'):
            values = [x for x in d[field] if serve.norm_name(x) != value]
        elif kind in ('uid', 'shadow_uid'):
            values = [x for x in d[field] if serve.norm_uid(x) != value]
        elif kind == 'ip':
            values = [x for x in d[field] if serve.norm_ip(x) != value]
        else:
            values = list(d[field])
        if action == 'add':
            values.append(value)
        d[field] = sorted(set(values))
        serve.ban_save(d)
    print(kind, action, value)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('command', choices=['add-name', 'remove-name', 'add-uid', 'remove-uid', 'add-ip', 'remove-ip',
                                      'add-shadow-name', 'remove-shadow-name', 'add-shadow-uid', 'remove-shadow-uid', 'list'])
    p.add_argument('value', nargs='?', default='')
    a = p.parse_args()
    if a.command == 'list':
        with serve.BANS_LOCK:
            d = serve.ban_load()
        print(serve.BANS)
        print(serve.json.dumps(d, indent=1))
        return
    kind = (a.command[4:] if a.command.startswith('add-') else a.command[7:]).replace('-', '_')
    action = 'add' if a.command.startswith('add-') else 'remove'
    if not a.value:
        raise SystemExit('value required')
    change(kind, action, a.value)


if __name__ == '__main__':
    main()
