"""Estimate reachability of functions that call candidate-only gdi32 imports."""
import json
import struct
from pathlib import Path

import pefile

H = Path(__file__).resolve().parent
H / 'auto'
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(H / 'run' / 'RobloxQTSweepVT.exe'))
img = pe.get_memory_mapped_image()
base = pe.OPTIONAL_HEADER.ImageBase

# Candidate-only gdi32 slots with one call site, chosen from prior audit.
call_sites = {
    'CreateHatchBrush': 0x80a6e8,
    'CreatePalette': 0x7ef824,
    'GetPaletteEntries': 0x7ef71c,
    'GetTextAlign': 0x86eca3,
    'RealizePalette': 0x7ef8cd,
    'SetDIBColorTable': 0x8730dd,
    'SetRectRgn': 0x80607a,
}


def function_start(call_va):
    off = call_va - base
    # Walk back to the previous int3 run; function starts right after it.
    at = off
    while at > 0 and at > off - 4096:
        if img[at - 1] == 0xcc:
            break
        at -= 1
    while at < off and img[at] == 0xcc:
        at += 1
    return at + base


def function_end(start_va):
    off = start_va - base
    at = off
    run = 0
    while at < len(img) - 1:
        if img[at] == 0xcc:
            run += 1
            if run >= 16:
                return at - run + 1 + base
        else:
            run = 0
        at += 1
    return base + len(img)


out = {}
for name, call in call_sites.items():
    start = function_start(call)
    end = function_end(start)
    pat = struct.pack('<I', start)
    direct = []
    at = img.find(pat)
    while at >= 0:
        if at >= 2 and img[at - 2:at] == b'\xff\x15':
            direct.append(hex(at - 2 + base))
        at = img.find(pat, at + 1)
    anyref = []
    at = img.find(pat)
    while at >= 0:
        anyref.append(hex(at + base))
        at = img.find(pat, at + 1)
    out[name] = {
        'call': hex(call), 'start': hex(start), 'end': hex(end),
        'size': end - start, 'direct_call_refs': direct,
        'all_address_refs': anyref[:20], 'all_address_ref_count': len(anyref),
    }
    print(name, out[name])

(H / 'auto' / 'sweep-vt-20261128' / 'gdi-slot-reachability.json').write_text(
    json.dumps(out, indent=2), encoding='utf-8')
