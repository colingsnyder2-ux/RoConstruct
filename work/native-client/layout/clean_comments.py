"""clean_comments.py [--dry] [REL ...]: shorten the project banner to one line and drop recovery-process comments (byte matching,
tooling, "merged from") from layout .cpp files. Keeps function address tags, short notes, INFERRED evidence, pinned native-flags and
ordinary comments. Code is never touched: the text with comments and blank lines removed must be equal before and after."""
import re, sys
from pathlib import Path
L = Path(__file__).resolve().parents[3] / 'rebuild/2008-06/layout'
BANNER = '// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)'
KEEP = re.compile(r'INFERRED|native-flags|__LAYOUT|Copyright|\(c\)|@file|@author', re.I)
ADDR = re.compile(r'\b0(?:0[4-9a][0-9a-f]{5}|x00[4-9a][0-9a-f]{5})\b')
PROC = re.compile(r'\b(byte-?(?:exact|identical|proved|match\w*)|inactive|probe[sd]?|harness|registry (?:name|placeholder|proposal|currently)|identity (?:tier|registry)|'
                  r'relocs?|relocations?|tests/record|not credited|server-exact|codegen|analog(?:ue)?s?|merged from|moved from|native[- ]headers?|native-classes|hand-written|'
                  r'this unit|own unit|standalone|2008-06|2008 (?:body|binary|client|original|bodies)|recover(?:ed|y)|shipped binary|thiscall|cdecl|ret 0x[0-9a-f]+|vtable slot|ICF|COMDAT|'
                  r'placeholder|donor|canonical|unproven|/O2|/Ob\d|fp:fast|part-embedded|BLOCKED|roc-(?:cl|flags|lang)|\d+ bytes)\b', re.I)
STR = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', re.S)


def code(t):
    t = STR.sub(lambda m: ' ' if m[0].startswith('//') else m[0], t)
    return [l.strip() for l in t.split('\n') if l.strip()]


def clean(t):
    m = re.search(r'(?m)^\s*#\s*line\b', t)      # vendored G3D asserts embed __LINE__: nothing after a #line may move
    return _clean(t[:m.start()]) + t[m.start():] if m else _clean(t)


def _clean(t):
    ls = t.replace('\xef\xbb\xbf', '').split('\n'); out, i, inblk = [], 0, False
    while i < len(ls):
        l = ls[i]
        if inblk or ('/*' in STR.sub(lambda m: '' if not m[0].startswith('/*') or '*/' in m[0] else m[0], l)):
            inblk = '*/' not in l.split('/*')[-1] if '/*' in l else '*/' not in l; out.append(l); i += 1; continue
        if l == BANNER: i += 1; continue
        if l.lstrip().startswith('//') and not (out and out[-1].endswith('\\')):
            j = i
            while j < len(ls) and ls[j].lstrip().startswith('//') and not ls[j].rstrip().endswith('\\'): j += 1
            if j == i: out.append(l); i += 1; continue
            blk = ls[i:j]; i = j; pins = [x for x in blk if 'native-flags' in x]; blk = [x for x in blk if 'native-flags' not in x]
            txt = '\n'.join(blk); out += pins
            if re.search(r'// ={20,}', txt): # banner: ends at the last ruler or project line
                k = max([n for n, x in enumerate(blk) if re.search(r'// ={20,}|Names or fields marked|runtime gate', x)]); blk = blk[k + 1:]; txt = '\n'.join(blk)
            if not txt.strip(' /\t\n'): continue
            tag = re.match(r'(\s*//\s*0(?:0[4-9a][0-9a-f]{5}))\b', blk[0])
            if KEEP.search(txt) or (not PROC.search(txt) and (len(blk) <= 3 or not ADDR.search(txt))): out += blk
            elif tag: out.append(tag[1])          # function address tag only
            continue
        m = [x for x in STR.finditer(l) if x[0].startswith('//')]
        if m and '#pragma' not in l and not KEEP.search(m[0][0]) and PROC.search(m[0][0]): l = l[:m[0].start()].rstrip()
        out.append(l); i += 1
    t2 = re.sub(r'\n{3,}', '\n\n', '\n'.join(x.rstrip() if not x.endswith('\\') else x for x in out)).strip('\n') + '\n'
    t2 = re.sub(r'\{\n\n+', '{\n', t2)
    return t2 if t2.startswith(BANNER) else BANNER + '\n' + t2


def main():
    rel = [a for a in sys.argv[1:] if a != '--dry']; n = a = b = 0
    for p in ([L / r for r in rel] or sorted((L / 'client').rglob('*.cpp'))):
        if p.name.startswith('ABSORB_'): continue
        raw = p.read_bytes().decode('latin-1'); t = raw.replace('\r\n', '\n'); t = t.replace('\xef\xbb\xbf', ''); c = clean(t)
        if code(t) != code(c): print('CODE DIFF, skipped', p.relative_to(L)); continue
        a += t.count('\n'); b += c.count('\n')
        if c != raw.replace('\r\n', '\n'):
            n += 1
            if '--dry' not in sys.argv: p.write_bytes((c.replace('\n', '\r\n') if '\r\n' in raw else c).encode('latin-1'))
    print(n, 'files changed; lines', a, '->', b)


if __name__ == '__main__':
    main()
