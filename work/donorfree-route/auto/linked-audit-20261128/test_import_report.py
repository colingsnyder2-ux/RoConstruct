import json
from pathlib import Path
import pefile

root = Path(__file__).resolve().parent
pefile.MAX_IMPORT_SYMBOLS = 100000
pe = pefile.PE(str(root / 'rebuilt.exe'))
imports = {i.address: (d.dll.lower(), i.name) for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
assert imports[0xaa35a4] == (b'oleaut32.dll', b'SysFreeString')
report = json.loads((root / 'full-audit.json').read_text())
original = pefile.PE(str(root / 'original.exe'))
def names(p):
    return {(d.dll.lower(), i.name if i.name else i.ordinal) for d in p.DIRECTORY_ENTRY_IMPORT for i in d.imports}
assert report['imports']['present_in_rebuilt'] == len(names(original) & names(pe)), 'report omitted imports'
print('Import parsing and reported intersection verified')
