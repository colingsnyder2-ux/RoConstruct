import struct
from pathlib import Path
import pefile
pefile.MAX_IMPORT_SYMBOLS=100000
p=Path(__file__).resolve().parent
pe=pefile.PE(str(p/'tokenizer-fixed-test.exe'))
ins=pe.get_data(0x751aa0+213-pe.OPTIONAL_HEADER.ImageBase,6)
assert ins[:2]==b'\x8b\x1d',ins.hex()
slot=struct.unpack('<I',ins[2:])[0]
imp={i.address:(d.dll.lower(),i.name) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
assert imp[slot]==(b'msvcr90.dll',b'_mbstok_s'),imp[slot]
print('tokenizer import verified')


