"""coffsyms.py OLD.obj NEW.obj : defined external symbols only in OLD / only in NEW (12-07: merged layout units pulled stand-in pieces canonical never had)."""
import struct,sys
def syms(p):
    b=open(p,'rb').read()
    big=b[:4]==b'\x00\x00\xff\xff'
    if big: nsec,symoff,nsym=struct.unpack('<I',b[44:48])[0],*struct.unpack('<II',b[48:56]); sz=20
    else: nsec=struct.unpack('<H',b[2:4])[0]; symoff,nsym=struct.unpack('<II',b[8:16]); sz=18
    strt=symoff+nsym*sz; out=set(); i=0
    while i<nsym:
        e=b[symoff+i*sz:symoff+(i+1)*sz]
        n=b[strt+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0] if e[:4]==b'\0\0\0\0' else e[:8].rstrip(b'\0')
        if sz==18: sec=struct.unpack('<h',e[12:14])[0]; cls=e[16]; aux=e[17]
        else: sec=struct.unpack('<i',e[12:16])[0]; cls=e[18]; aux=e[19]
        if cls==2 and sec>0: out.add(n.decode('latin-1'))
        i+=1+aux
    return out
a,b=syms(sys.argv[1]),syms(sys.argv[2])
print('only old',len(a-b),sorted(a-b)[:15]); print('only new',len(b-a),sorted(b-a)[:25])
