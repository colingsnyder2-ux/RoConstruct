#!/usr/bin/env python3
"""T2 gate probes: analytic GL-equation expectations (float64, independent of
the WGSL generator) vs sampled WebGPU pixels, plus per-region diff stats
against the WebGL1 oracle (oracle.png). Prints expected vs sampled per probe.
Usage: python probe_t2.py [--write-json]
Inputs: out2/canvas_t2.png (element capture 962x643), out2/oracle.png (960x640).
"""
import json, math, sys
import numpy as np
from PIL import Image

HERE = __file__.rsplit('/',1)[0].rsplit('\\',1)[0]
import os
BASE = os.path.dirname(os.path.abspath(__file__))
im = Image.open(os.path.join(BASE,'out2','canvas_t2.png')).convert('RGB')
# element capture is 962x643 (CSS border box); content 960x640 maps linearly.
web_img = im
WEBW, WEBH = im.size
try:
    ora = np.array(Image.open(os.path.join(BASE,'out2','oracle.png')).convert('RGB')).astype(int)
    have_oracle = ora.shape[:2]==(640,960)
except Exception as e:
    ora = None; have_oracle=False; print('oracle missing:', e)

RE = {'a':(40,30,300,150),'b':(330,30,590,150),'c':(620,30,920,150),
      'd':(40,190,300,310),'e':(330,190,590,310),'f':(620,190,920,310),
      'g':(40,350,300,470),'h':(330,350,590,470),'i':(620,350,920,470),
      'j':(40,510,300,630),'k':(330,510,590,630),'l':(620,510,920,630)}
def sample(x,y):
    # x,y in 960x640 canvas coords -> element-capture coords (962x643)
    X=max(0,min(WEBW-1,int(round((x+0.5)*WEBW/960-0.5))))
    Y=max(0,min(WEBH-1,int(round((y+0.5)*WEBH/640-0.5))))
    return tuple(int(v) for v in web_img.getpixel((X,Y)))
def q(v): return int(max(0,min(255,round(v*255))))
def q4(v): return tuple(q(c) for c in v[:3])

# --- texture pattern functions (texel coords, row 0 = v=0 bottom) ---
def baseTex(tx,ty):
    cell=8; even=((tx//cell)+(ty//cell))%2==0
    return (245,240,225,255) if even else (200,90,40,255)
def detailTex(tx,ty): return (255,255,255,255) if tx<16 else (153,153,153,255)
def decalTex(tx,ty): return (255,217,51,64) if tx<16 else (51,255,102,191)
def blendTex(tx,ty): return (255,255,255,77 if tx<16 else 204)
def nvTex(tx,ty):
    cell=8; even=((tx//cell)+(ty//cell))%2==0
    return (230,230,230,255) if even else (40,40,40,255)
def checkerTex(tx,ty):
    cell=8; even=((tx//cell)+(ty//cell))%2==0
    return (230,230,230,255) if even else (40,40,40,255)

def uv_of_pixel(px,py,r):
    x0,y0,x1,y1=r
    return ((px+0.5)-x0)/(x1-x0), 1-((py+0.5)-y0)/(y1-y0)
def pixel_for_uv(u,v,r):
    x0,y0,x1,y1=r
    return x0+u*(x1-x0)-0.5, y0+(1-v)*(y1-y0)-0.5

results=[]
def probe(region, label, px, py, expected):
    got = sample(px,py)
    d = max(abs(got[i]-expected[i]) for i in range(3))
    results.append(dict(region=region,label=label,pixel=(int(round(px)),int(round(py))),
                        expected=expected,sampled=got,maxdiff=d))
    print(f"{region} {label:22s} px=({px:6.1f},{py:6.1f}) exp={expected} got={got} maxdiff={d}")

def texel_probe(region,label,r,texW,texH,tx,ty,fn,prev255,mode,env255=None,extra=None):
    u=(tx+0.5)/texW; v=(ty+0.5)/texH
    px,py = pixel_for_uv(u,v,r)
    tex = fn(tx,ty)
    if mode=='modulate':
        # fn returns final texel already combined by caller via extra
        exp = extra(tex)
    elif mode=='decal':
        a=tex[3]/255; exp=tuple(q((prev255[i]/255)*(1-a)+(tex[i]/255)*a) for i in range(3))
    elif mode=='blend':
        a=tex[3]/255; exp=tuple(q((prev255[i]/255)*(1-a)+(env255[i]/255)*a) for i in range(3))
    elif mode=='combine_x2':
        exp=tuple(q(min(1,2*(prev255[i]/255)*(tex[i]/255))) for i in range(3))
    elif mode=='nv':
        exp=tuple(q((prev255[i]/255)*(tex[i]/255)) for i in range(3))
    elif mode=='add':
        exp=tuple(q(min(1,prev255[i]/255+tex[i]/255)) for i in range(3))
    elif mode=='interp':
        a=env255[3]/25500*255/255  # env alpha fraction passed separately below
        exp=tuple(q((prev255[i]/255)*(1-extra)+(tex[i]/255)*extra) for i in range(3))
    elif mode=='dot3':
        d=4*sum((tex[i]/255-0.5)*((env255[i]/255)-0.5) for i in range(3))
        exp=(q(min(1,max(0,d))),)*3
    probe(region,label,px,py,exp)
    return exp

# a: 2-unit MODULATE (detail uv x2 via texture matrix, repeat)
for (tx,ty) in [(8,8),(20,20),(44,10)]:
    u=(tx+0.5)/64; v=(ty+0.5)/64
    du=(2*u)%1.0; dv=(2*v)%1.0
    dtx=min(31,int(du*32)); dty=min(31,int(dv*32))
    b=baseTex(tx,ty); d=detailTex(dtx,dty)
    px,py=pixel_for_uv(u,v,RE['a'])
    probe('a',f'2unitMOD tex({tx},{ty})',px,py,tuple(q((b[i]/255)*(d[i]/255)) for i in range(3)))
# b DECAL
texel_probe('b','DECAL left',RE['b'],32,16,8,8,decalTex,(51,102,230,255),'decal')
texel_probe('b','DECAL right',RE['b'],32,16,24,8,decalTex,(51,102,230,255),'decal')
# c BLEND env prev (0.85,0.35,0.3)*255, env (0.15,0.85,0.25,0.6)*255
texel_probe('c','BLEND left a=.3',RE['c'],32,16,8,8,blendTex,(217,89,77,255),'blend',(38,217,64,153))
texel_probe('c','BLEND right a=.8',RE['c'],32,16,24,8,blendTex,(217,89,77,255),'blend',(38,217,64,153))
# f COMBINE MODULATE x2 prev (0.5,0.6,0.7)
texel_probe('f','COMBINE_X2 cream',RE['f'],64,64,8,8,baseTex,(128,153,179,255),'combine_x2')
texel_probe('f','COMBINE_X2 orange',RE['f'],64,64,16,8,baseTex,(128,153,179,255),'combine_x2')
# i NV tex*primary
texel_probe('i','NV cream',RE['i'],64,64,8,8,nvTex,(217,179,128,255),'nv')
texel_probe('i','NV dark',RE['i'],64,64,16,8,nvTex,(217,179,128,255),'nv')
# j ADD prev (0.5,0.6,0.7,0.5) tex solid300
texel_probe('j','ADD solid',RE['j'],16,16,8,8,lambda x,y:(77,51,26,102),(128,153,179,128),'add')
# k INTERPOLATE factor env.a=0.25
probe('k','INTERPOLATE', *pixel_for_uv(0.5,0.5,RE['k']),
      tuple(q((p/255)*0.75+(t/255)*0.25) for p,t in zip((51,77,204),(191,140,89))))
# l DOT3 tex solid750 vs const (0.6,0.5,0.4)
texel_probe('l','DOT3',RE['l'],16,16,8,8,lambda x,y:(191,140,89,255),(255,255,255,255),'dot3',(153,128,102,255))

# --- matrix helpers (col-major lists, GL post-multiply semantics) ---
def I4(): return [1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1]
def mm(A,B):
    r=[0]*16
    for c in range(4):
        for rw in range(4):
            r[c*4+rw]=sum(A[k*4+rw]*B[c*4+k] for k in range(4))
    return r
def xf(M,v):
    return [sum(M[c*4+r_]*v[c] for c in range(4)) for r_ in range(4)]
def T(x,y,z):
    M=I4(); M[12]=x;M[13]=y;M[14]=z; return M
def S(x,y,z):
    M=I4(); M[0]=x;M[5]=y;M[10]=z; return M
def Rx(d):
    a=math.radians(d); c,s=math.cos(a),math.sin(a)
    M=I4(); M[5]=c;M[6]=s;M[9]=-s;M[10]=c; return M
def Ry(d):
    a=math.radians(d); c,s=math.cos(a),math.sin(a)
    M=I4(); M[0]=c;M[2]=-s;M[8]=s;M[10]=c; return M
TAN25=0.4663076581537696; NEAR=0.1; FAR=100.0; ASP=1.5
def proj():
    tn=TAN25*NEAR; l=-ASP*tn; r=ASP*tn; b=-tn; t=tn; n=NEAR; f=FAR
    M=[0]*16
    M[0]=2*n/(r-l); M[5]=2*n/(t-b); M[8]=(r+l)/(r-l); M[9]=(t+b)/(t-b)
    M[10]=-(f+n)/(f-n); M[11]=-1; M[14]=-2*f*n/(f-n)
    return M
P=proj()
def to_pixel(eye):
    cl=xf(P,eye); ndc=[cl[i]/cl[3] for i in range(3)]
    return ((ndc[0]+1)/2*960, (1-ndc[1])/2*640)
def rect_world(r):
    halfH=TAN25*6; halfW=halfH*1.5
    nx0=2*r[0]/960-1; nx1=2*r[2]/960-1; nyT=1-2*r[1]/640; nyB=1-2*r[3]/640
    return ((nx0+nx1)/2*halfW,(nyT+nyB)/2*halfH,(nx1-nx0)*halfW,(nyT-nyB)*halfH)

# e: fog LINEAR on rotated quad
cx,cy,w,h = rect_world(RE['e'])
MVe = mm(mm(T(0,0,-6),T(cx,cy,0)), mm(S(w,h,1),Rx(-50)))
prev=(0.75,0.45,0.25); fogc=(0.92,0.88,0.72)
for lv in (-0.3,0.0,0.3):
    eye=xf(MVe,[0,lv,0,1]); depth=-eye[2]
    amt=max(0,min(1,(depth-5.2)/(7.5-5.2)))
    exp=tuple(q(prev[i]*(1-amt)+fogc[i]*amt) for i in range(3))
    px,py=to_pixel(eye)
    probe('e',f'FOG lv={lv} d={depth:.2f} amt={amt:.2f}',px,py,exp)

# g: spot pool at chosen grid nodes (per-vertex lighting evaluated at nodes)
cx,cy,w,h = rect_world(RE['g'])
MVg = mm(mm(T(0,0,-6),T(cx,cy,0)),S(w,h,1))
light_eye=(cx,cy,-3.0)
for (ni,nj) in [(1,1),(5,5),(10,10),(10,1)]:
    lx=-0.5+ni/11; ly=-0.5+nj/11
    eye=xf(MVg,[lx,ly,0,1])
    toL=[light_eye[k]-eye[k] for k in range(3)]; dist=math.sqrt(sum(v*v for v in toL))
    L=[v/dist for v in toL]; ndl=max(0,L[2])
    cosA=sum(((eye[k]-light_eye[k])/dist)*(0,0,-1)[k] for k in range(3))
    spot=0.0 if cosA<math.cos(math.radians(35)) else max(cosA,0)**2
    att=1/(0.5+0.15*dist+0.05*dist*dist)
    v=0.9*att*spot*ndl
    px,py=to_pixel(eye)
    probe('g',f'SPOT node({ni},{nj}) d={dist:.2f}',px,py,(q(v),q(v),q(v)))

# h: COLOR_MATERIAL faces (front +z, top +y, right +x object faces)
cx,cy,w,h = rect_world(RE['h'])
rot = mm(Ry(24),Rx(16))
MVh = mm(mm(mm(T(0,0,-6),T(cx,cy,0)),mm(S(w,h,1),rot)),S(0.62,0.62,0.62))
# light dir eye: MV at set time incl rotations, direction (0.4,0.6,0.7,0) transformed, normalized in shader
MVset = mm(MVh, I4())  # MVh already includes S(.62) at set time? set-time MV = T*S(w,h)*Ry*Rx*S(.62) same as MVh
ldir = xf(MVset,[0.4,0.6,0.7,0]); ln=math.sqrt(sum(v*v for v in ldir[:3])); ldir=[v/ln for v in ldir[:3]]
tracked=(0.92,0.38,0.12)
for name,nobj,ctr in [('front',(0,0,1),(0,0,0.5)),('top',(0,1,0),(0,0.5,0)),('left',( -1,0,0),(-0.5,0,0))]:
    nn=[rot[i*4+0]*nobj[0]+rot[i*4+1]*nobj[1]+rot[i*4+2]*nobj[2] for i in range(3)] if False else None
    # normal eye = Ry*Rx * n (upper3 rotation only; scale applied to positions not normals in our shader path? normalMat is inverse-transpose of full MV incl nonuniform S(w,h): replicate via normalMatrix)
    # compute normal matrix (inverse transpose of upper3x3 of MVh) numerically:
    mv=MVh
    import copy
    A=[[mv[c*4+r] for c in range(3)] for r in range(3)]  # rows
    # inverse transpose via adjugate
    det=(A[0][0]*(A[1][1]*A[2][2]-A[1][2]*A[2][1])-A[0][1]*(A[1][0]*A[2][2]-A[1][2]*A[2][0])+A[0][2]*(A[1][0]*A[2][1]-A[1][1]*A[2][0]))
    cof=[[0]*3 for _ in range(3)]
    for i in range(3):
        for j in range(3):
            rows=[r for r in range(3) if r!=i]; cols=[c for c in range(3) if c!=j]
            cof[i][j]=((-1)**(i+j))*(A[rows[0]][cols[0]]*A[rows[1]][cols[1]]-A[rows[0]][cols[1]]*A[rows[1]][cols[0]])
    inv=[[cof[j][i]/det for j in range(3)] for i in range(3)]
    it=[[inv[j][i] for j in range(3)] for i in range(3)]
    nn=[sum(it[r][c]*nobj[c] for c in range(3)) for r in range(3)]
    nl=math.sqrt(sum(v*v for v in nn)); nn=[v/nl for v in nn]  # shader normalize only if NORMALIZE on; here off -> use raw it*n
    nn_raw=[sum(it[r][c]*nobj[c] for c in range(3)) for r in range(3)]
    ndl=max(0,sum(nn_raw[i]*ldir[i] for i in range(3)))
    amb=0.5*0.3+0.5*0.25
    expv=[amb+tracked[i]*0.95*ndl for i in range(3)]
    eye=xf(MVh,[ctr[0],ctr[1],ctr[2],1])
    px,py=to_pixel(eye)
    probe('h',f'CM {name} ndl={ndl:.3f} (rawN)',px,py,tuple(q(v) for v in expv))

# oracle diff stats (eroded rects)
web = np.array(im.resize((960,640), Image.NEAREST)).astype(int)  # for oracle diff only (<=1px shift; eroded)
print('\n--- oracle WebGL1 vs WebGPU diff (erode 8px) ---')
oracle_stats={}
if have_oracle:
    for reg in ['a','b','c','f','i','j','k','l']:
        x0,y0,x1,y1=RE[reg]; e=8
        d=np.abs(web[y0+e:y1-e, x0+e:x1-e].astype(int)-ora[y0+e:y1-e, x0+e:x1-e].astype(int))
        mx=d.max(axis=2)
        stats=dict(max=int(mx.max()), pct_gt1=float((mx>1).mean()*100), pct_gt4=float((mx>4).mean()*100),
                   mean=float(d.mean()))
        oracle_stats[reg]=stats
        ys,xs=np.where(mx>4)
        coords=[(int(x+x0+e),int(y+y0+e),int(mx[y,x])) for y,x in list(zip(ys,xs))[:6]]
        print(f"{reg}: max={stats['max']} mean={stats['mean']:.3f} %>1={stats['pct_gt1']:.3f} %>4={stats['pct_gt4']:.3f} first>4={coords}")
        if reg in ('a','f','i'):
            # exclude +-2px bands around checker cell boundaries (8x8 cells, full-rect coords): filtering-edge isolation
            dfull=np.abs(web[y0:y1,x0:x1].astype(int)-ora[y0:y1,x0:x1].astype(int)).max(axis=2)
            keep=np.ones(dfull.shape,bool)
            for k in range(1,8):
                bx=int(round(k*dfull.shape[1]/8)); keep[:,max(0,bx-2):bx+3]=False
                by=int(round(k*dfull.shape[0]/8)); keep[max(0,by-2):by+3,:]=False
            keep[:e,:]=False; keep[-e:,:]=False; keep[:,:e]=False; keep[:,-e:]=False
            mi=dfull[keep]
            print(f"   {reg} excl cell-boundary bands: max={int(mi.max())} mean={float(mi.mean()):.3f} %>1={float((mi>1).mean()*100):.3f}")
            stats['interiorExclBoundaryMax']=int(mi.max()); stats['interiorExclBoundaryMean']=float(mi.mean())
else:
    print('oracle unavailable')

# d facet evidence: count distinct facet-ish values in region d interior
x0,y0,x1,y1=RE['d']
sub=web[y0+10:y1-10, x0+10:x1-10]
vals={}
for v in map(tuple, sub.reshape(-1,3)): vals[v]=vals.get(v,0)+1
top=sorted(vals.items(), key=lambda kv:-kv[1])[:6]
print('\nd region top colors (facet evidence):', top)
print('distinct colors in d interior:', len(vals))

summary=dict(probes=results, oracle=oracle_stats)
for r in results: r['pass_le1']=r['maxdiff']<=1; r['pass_le2']=r['maxdiff']<=2
print('\nprobes:', len(results), 'pass<=1:', sum(r['pass_le1'] for r in results), 'pass<=2:', sum(r['pass_le2'] for r in results),
      'max probe diff:', max(r['maxdiff'] for r in results))
if '--write-json' in sys.argv:
    json.dump(summary, open(os.path.join(BASE,'out2','probe_results.json'),'w'), indent=1)
    print('wrote out2/probe_results.json')
