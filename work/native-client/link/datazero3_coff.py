import struct
def symdata(p):
    raw=open(p,'rb').read()
    _,nsec,_,symptr,nsym,optsz,_=struct.unpack_from('<HHIIIHH',raw,0)
    st=raw[symptr+18*nsym:];syms={};i=0
    while i<nsym:
        o=symptr+18*i;nm=raw[o:o+8]
        if nm[:4]==bytes(4):
            off=struct.unpack_from('<I',nm,4)[0];name=st[off:st.find(b'\0',off)].decode('latin-1')
        else: name=nm.rstrip(b'\0').decode('latin-1')
        val,sect,typ,cls,naux=struct.unpack_from('<IhHBB',raw,o+8)
        syms[i]=(name,val,sect,cls);i+=1+naux
    secs=[]
    for k in range(nsec):
        o=20+optsz+40*k
        nm=raw[o:o+8].rstrip(b'\0').decode();rawsz,rawptr,relptr=struct.unpack_from('<III',raw,o+16);nrel=struct.unpack_from('<H',raw,o+32)[0];fl=struct.unpack_from('<I',raw,o+36)[0]
        secs.append((nm,rawsz,rawptr,relptr,nrel,fl))
    defs=[s for s in syms.values() if s[3]==2 and s[2]>0]
    out={}
    for s in defs:
        nm,sz,ptr,relptr,nrel,fl=secs[s[2]-1]
        nxt=min([d[1] for d in defs if d[2]==s[2] and d[1]>s[1]],default=sz)
        b=bytes(nxt-s[1]) if fl&0x80 else raw[ptr+s[1]:ptr+nxt]
        rel=sorted((va-s[1],syms[si][0],ty) for va,si,ty in (struct.unpack_from('<IIH',raw,relptr+10*j) for j in range(nrel)) if s[1]<=va<nxt)
        out[s[0]]=(nm,b,rel)
    return out
