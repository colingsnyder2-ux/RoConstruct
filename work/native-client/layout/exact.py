"""exact.py: one compiled function against the shipped client, line by line (used by scoreall.py and precheck.py)"""
import re, json, difflib, capstone, trysrc; from addrmap import load, R
EXE = load(R / 'clients/2008-06/Roblox.exe'); CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
LINKED = json.loads((R / 'out/one-build/addr.json').read_text())
ADDR = {**json.loads((R / 'out/one-build/addr2.json').read_text()), **{k: v[0] for k, v in LINKED.items()}}


def _mask(i):
    if i.mnemonic[0] in 'jc' and i.mnemonic != 'cmp': return i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|\[0\]|^0x[0-9a-f]+$|^[0-9]$', 'A', i.op_str)
    return i.mnemonic, re.sub(r'0x[0-9a-f]{6,}|(?<=\[)0(?=\])', 'A', i.op_str)


def diff(m, f, a):
    b, rl = trysrc.body(m, f); b = bytearray(b)
    for va, _ in rl: b[va:va + 4] = b'\0\0\x80\0'
    x = [' '.join(_mask(i)) for i in CS.disasm(bytes(b), 0)]; y = [' '.join(_mask(i)) for i in CS.disasm(bytes(EXE[0][a - EXE[1]:a - EXE[1] + len(b) + 200]), a)]
    if '*4 + A]' in ' '.join(x) and 'jmp dword ptr [' in ' '.join(x): x = x[:max(i for i, l in enumerate(x) if l.startswith(('ret', 'jmp'))) + 1]      # the jump table itself is not compared
    return [l for l in difflib.unified_diff(y[:len(x)], x, lineterm='', n=0) if l[:2] != '@@'][2:]
