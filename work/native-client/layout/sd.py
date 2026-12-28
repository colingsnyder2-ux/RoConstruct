"""sd.statics(m): add the file-local functions of a compiled object to m.defs so exact.diff can score them"""
def statics(m):
    for nm,v,sec,sc in list(m.syms.values()):
        if sc==3 and sec>0 and nm[0]=='?' and m.secs[sec-1][0].startswith('.text') and nm not in m.defs:
            m.defs[nm]=(sec-1,v); m.bysec[sec-1].append((v,nm))
    return m
