"""Snapshot-specific drag diagnostic; writes isolated test image only."""
import hashlib,json,struct
from pathlib import Path
import pefile
root=Path(__file__).resolve().parents[2]
here=Path(__file__).resolve().parent
raw=(root/'run'/'RobloxQT.exe').read_bytes()
expected=json.loads((root/'auto'/'linked-audit-20261128'/'inputs.json').read_text())['rebuilt']['sha256']
assert hashlib.sha256(raw).hexdigest()==expected,'client changed; re-audit before patching'
pe=pefile.PE(data=raw,fast_load=True);data=bytearray(raw);base=pe.OPTIONAL_HEADER.ImageBase
site=0x66d85a;cave=0x455c10;ret=0x66d861
off=pe.get_offset_from_rva(site-base);coff=pe.get_offset_from_rva(cave-base)
assert data[off:off+7]==bytes.fromhex('8b 40 40 51 d9 1c 24')
assert data[coff:coff+16]==b'\xcc'*16
branch=b'\xe9'+struct.pack('<i',cave-(site+5))+b'\x90\x90'
trampoline=bytes.fromhex('8b 80 84 00 00 00 51 d9 1c 24')+b'\xe9'+struct.pack('<i',ret-(cave+15))
assert len(trampoline)==15
data[off:off+7]=branch;data[coff:coff+15]=trampoline
(here/'drag-test.exe').write_bytes(data)
(here/'manifest.json').write_text(json.dumps({'source_sha256':expected,'output_sha256':hashlib.sha256(data).hexdigest(),'site':hex(site),'trampoline':hex(cave),'basis':'original 0066d14a loads World+0x84; native dragger used +0x40','scope':'experimental; full World ABI and actual drag behavior unverified'},indent=2))
print('Built isolated drag test image')
