import pefile,capstone
from pathlib import Path
p=Path(__file__).parent
pe=pefile.PE(str(p/'drag-test.exe'),fast_load=True)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def ins(a,n):return list(md.disasm(pe.get_data(a-pe.OPTIONAL_HEADER.ImageBase,n),a))
branch=ins(0x66d85a,7)[0]
assert branch.mnemonic=='jmp' and branch.op_str=='0x455c10'
code=ins(0x455c10,15)
assert [(x.mnemonic,x.op_str) for x in code]==[('mov','eax, dword ptr [eax + 0x84]'),('push','ecx'),('fstp','dword ptr [esp]'),('jmp','0x66d861')]
print('Drag path uses original World+0x84 and returns correctly')
