"""dis.py ADDR [N]: shipped code with known call names"""
import sys,struct; sys.path[:0]=['work/native-client/layout']; import exact
o=int(sys.argv[1],16); N=int(sys.argv[2]) if len(sys.argv)>2 else 60
data=open('clients/2008-06/Roblox.exe','rb').read(); pe=struct.unpack_from('<I',data,60)[0]; n=struct.unpack_from('<H',data,pe+6)[0]; so=pe+24+struct.unpack_from('<H',data,pe+20)[0]
for i in range(n):
    vs,v,rs,r=struct.unpack_from('<IIII',data,so+40*i+8)
    if v<=o-0x400000<v+rs: d=data[o-0x400000-v+r:][:N*8]
inv={}
for k,v in exact.ADDR.items(): inv.setdefault(v,[]).append(k)
for i,x in enumerate(exact.CS.disasm(d,o)):
    if i>=N: break
    print('%x %s %s'%(x.address,x.mnemonic,x.op_str),'  '.join(inv.get('%08x'%int(x.op_str,16),[])[:3])[:200] if x.op_str.startswith('0x') else '')
