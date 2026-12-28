"""refresh_headers.py: the layout's header copies follow native-headers (the include root the build really uses).
Stale copies take the current text, forwarders to *2008.h stay, and every banner becomes the short three-line one."""
import re, sys; from pathlib import Path
R = Path(__file__).resolve().parents[3] / 'rebuild/2008-06'; L, H = R / 'layout/client', R / 'native-headers'
BAN = re.compile(r'\A// =+\n// [^\n]*\n// =+\n(?://[^\n]*\n)*?// =+\n\n*'); NOTE = '// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)'
rd = lambda p: p.read_bytes().decode('latin-1').replace('\r\n', '\n')
norm = lambda t: re.sub(r'\s+', '', re.sub(r'//[^\n]*|/\*.*?\*/', '', t, flags=re.S))


def main():
    fresh = ban = 0
    for p in sorted(L.rglob('*.h*')):
        r = p.as_posix()
        if 'ABSORB' in p.name: continue
        old = rd(p); body = BAN.sub('', old); had = body != old
        twin = H / r.split('/include/')[1] if '/include/' in r else None
        if twin and twin.is_file() and len(re.sub(r'#pragma once|//[^\n]*', '', body).split()) > 2 and norm(rd(twin)) != norm(body): body, had = rd(twin), True; fresh += 1
        if not had: continue
        names = list(dict.fromkeys(re.findall(r'(?m)^\s*(?:class|struct|enum|namespace)\s+(\w+)[^;\n]*$', body))); names = [n for n in names if n not in ('RBX', 'Network', 'Reflection', 'Name', 'G3D', 'std', 'boost')] or names
        what = 'Declares ' + ', '.join(names[:3]) + (' and related types' if len(names) > 3 else '') + '.' if names else 'Shared declarations.'
        p.write_bytes(('// %s\n// %s\n%s\n\n%s' % (p.name, what, NOTE, body.lstrip('\n'))).encode('latin-1')); ban += 1
    print(ban, 'headers written,', fresh, 'refreshed from native-headers')


main()
