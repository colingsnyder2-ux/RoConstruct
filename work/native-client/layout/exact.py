"""exact.py: one compiled function against the shipped client, line by line (used by scoreall.py and precheck.py)"""
import re, json, difflib, capstone, trysrc; from addrmap import load, R
EXE = load(R / 'clients/2008-06/Roblox.exe'); CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
LINKED = json.loads((R / 'out/one-build/addr.json').read_text())
# pairs.json: addresses found by pairfind.py (weakest evidence, so the other two win)
ADDR = {**json.loads((R / 'work/native-client/layout/pairs.json').read_text()), **json.loads((R / 'out/one-build/addr2.json').read_text()), **{k: v[0] for k, v in LINKED.items()}, **json.loads((R / 'work/native-client/layout/pairs_fixed.json').read_text())}      # pairs_fixed.json: read by hand from the client, beats the linked map


def _mask(i):
    if i.mnemonic[0] in 'jc' and i.mnemonic != 'cmp': return i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^[0-9]$', 'A', i.op_str)
    return i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])', 'A', i.op_str)


def diff(m, f, a):
    b, rl = trysrc.body(m, f); b = bytearray(b); k, v = m.defs[f]
    if len(m.bysec[k]) > 1: lo, hi = m.slice(k, v); b = b[lo:hi]; rl = [(r[0] - lo, r[1]) for r in rl if lo <= r[0] < hi]      # no /Gy: one section for the whole file
    for va, _ in rl: b[va:va + 4] = b'\0\0\x80\0'
    x = [' '.join(_mask(i)) for i in CS.disasm(bytes(b), 0)]; y = [' '.join(_mask(i)) for i in CS.disasm(bytes(EXE[0][a - EXE[1]:a - EXE[1] + len(b) + 200]), a)]
    if '*4 + A]' in ' '.join(x) and 'jmp dword ptr [' in ' '.join(x): x = x[:max(i for i, l in enumerate(x) if l.startswith(('ret', 'jmp'))) + 1]      # the jump table itself is not compared
    return [l for l in difflib.unified_diff(y[:len(x)], x, lineterm='', n=0) if l[:2] != '@@'][2:]
