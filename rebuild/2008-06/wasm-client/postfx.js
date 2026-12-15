// RCPostFx: page-level "Experimental graphics" (NOT 2008 engine code, nothing here exists in the original client).
//  * Post-process chain on a second WebGL canvas stacked over the engine canvas: resolution scale (FSR 1 EASU + RCAS below 100%, plain resample above), bloom,
//    sharpen (CAS-style), comic edge outlines (Sobel on luminance), ordered Bayer 4x4 dithering to a small palette.
//    The overlay is hidden and costs nothing while every effect is off.
//  * Nearest-neighbour textures: wraps the engine WebGL context's texParameteri/f so MIN/MAG filters become NEAREST.
//
// The EASU and RCAS passes are a WebGL1/GLSL port of AMD FidelityFX Super Resolution 1.0 (ffx_fsr1.h).
//   Copyright (c) 2021 Advanced Micro Devices, Inc. All rights reserved.
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
//   documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
//   rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
//   persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and
//   this permission notice shall be included in all copies or substantial portions of the Software.
//   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
//   WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
//   COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
//   OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
(function () {
  'use strict';
  const S = {
    cfg: { dither: 'off', sharpen: 0, bloom: 0, edges: false, filter: 'off', nearest: false, scale: 100, fsr: true },
    canvas: null, ov: null, gl: null, on: false, scale: 1, css: [0, 0], progs: {}, targets: {}, srcTex: null, quad: null,
  };

  // ---- Nearest-neighbour textures: patch the prototypes once (before the engine creates its context); only the engine canvas is touched.
  const NEAREST = 0x2600, LINEAR = 0x2601, NEAREST_MM_NEAREST = 0x2700, TEX_MIN = 0x2801, TEX_MAG = 0x2800, TEX_2D = 0x0DE1;
  const texInfo = new Map();      // WebGLTexture -> { min, mag } as the engine asked for them
  const bound = new WeakMap();    // gl -> { target -> texture }
  const engineGls = new Set();
  const isEngine = (gl) => S.canvas && gl.canvas === S.canvas;
  const mapMin = (v) => (v === LINEAR || v === NEAREST) ? NEAREST : NEAREST_MM_NEAREST;
  function patch(proto) {
    const bt = proto.bindTexture, tpi = proto.texParameteri, tpf = proto.texParameterf, dt = proto.deleteTexture;
    proto.bindTexture = function (t, tex) { if (isEngine(this)) { engineGls.add(this); let m = bound.get(this); if (!m) bound.set(this, m = {}); m[t] = tex; } return bt.call(this, t, tex); };
    proto.deleteTexture = function (tex) { texInfo.delete(tex); return dt.call(this, tex); };
    const wrap = (orig) => function (t, p, v) {
      if (isEngine(this) && t === TEX_2D && (p === TEX_MIN || p === TEX_MAG)) {
        const tex = (bound.get(this) || {})[t];
        if (tex) { let i = texInfo.get(tex); if (!i) texInfo.set(tex, i = { min: LINEAR, mag: LINEAR }); i[p === TEX_MIN ? 'min' : 'mag'] = v; }
        if (S.cfg.nearest) v = p === TEX_MIN ? mapMin(v) : NEAREST;
      }
      return orig.call(this, t, p, v);
    };
    proto.texParameteri = wrap(tpi); proto.texParameterf = wrap(tpf);
  }
  if (window.WebGLRenderingContext) patch(WebGLRenderingContext.prototype);
  if (window.WebGL2RenderingContext) patch(WebGL2RenderingContext.prototype);
  // Re-apply (or restore) the filter of every texture the engine already created.
  function reapplyFilters() {
    for (const gl of engineGls) {
      const prev = bound.get(gl)[TEX_2D] || null;
      for (const [tex, i] of texInfo) {
        gl.bindTexture(TEX_2D, tex);
        gl.texParameteri(TEX_2D, TEX_MIN, S.cfg.nearest ? mapMin(i.min) : i.min);
        gl.texParameteri(TEX_2D, TEX_MAG, S.cfg.nearest ? NEAREST : i.mag);
      }
      gl.bindTexture(TEX_2D, prev);
    }
  }

  // ---- Post-process overlay
  const VS = 'attribute vec2 p;varying vec2 uv;void main(){uv=p*.5+.5;gl_Position=vec4(p,0.,1.);}';
  const HDR = 'precision highp float;varying vec2 uv;uniform sampler2D t;';
  const FS = {
    // FSR 1 EASU (edge-adaptive spatial upsampling), scalar-tap form of FsrEasuF.
    easu: HDR + `uniform vec2 inSz,outSz;
vec3 tp(vec2 q){return texture2D(t,(q+.5)/inSz).rgb;}
float lm(vec3 c){return c.b*.5+(c.r*.5+c.g);}
void setF(inout vec2 dir,inout float len,float w,float a,float b,float c,float d,float e){
  float lenX=max(abs(d-c),abs(c-b));float dirX=d-b;dir.x+=dirX*w;
  lenX=clamp(abs(dirX)/max(lenX,1e-5),0.,1.);lenX*=lenX;len+=lenX*w;
  float lenY=max(abs(e-c),abs(c-a));float dirY=e-a;dir.y+=dirY*w;
  lenY=clamp(abs(dirY)/max(lenY,1e-5),0.,1.);lenY*=lenY;len+=lenY*w;}
void tap(inout vec3 aC,inout float aW,vec2 off,vec2 dir,vec2 len,float lob,float clp,vec3 c){
  vec2 v=vec2(off.x*dir.x+off.y*dir.y,off.x*-dir.y+off.y*dir.x);v*=len;
  float d2=min(dot(v,v),clp);
  float wB=.4*d2-1.;float wA=lob*d2-1.;wB*=wB;wA*=wA;wB=1.5625*wB-.5625;
  float w=wB*wA;aC+=c*w;aW+=w;}
void main(){
  vec2 ip=floor(gl_FragCoord.xy);vec2 pp=ip*(inSz/outSz)+(.5*inSz/outSz-.5);
  vec2 fp=floor(pp);pp-=fp;
  vec3 b=tp(fp+vec2(0,-1)),c=tp(fp+vec2(1,-1)),e=tp(fp+vec2(-1,0)),f=tp(fp),g=tp(fp+vec2(1,0)),h=tp(fp+vec2(2,0));
  vec3 i=tp(fp+vec2(-1,1)),j=tp(fp+vec2(0,1)),k=tp(fp+vec2(1,1)),l=tp(fp+vec2(2,1)),n=tp(fp+vec2(0,2)),o=tp(fp+vec2(1,2));
  float bL=lm(b),cL=lm(c),eL=lm(e),fL=lm(f),gL=lm(g),hL=lm(h),iL=lm(i),jL=lm(j),kL=lm(k),lL=lm(l),nL=lm(n),oL=lm(o);
  vec2 dir=vec2(0.);float len=0.;
  setF(dir,len,(1.-pp.x)*(1.-pp.y),bL,eL,fL,gL,jL);
  setF(dir,len,pp.x*(1.-pp.y),cL,fL,gL,hL,kL);
  setF(dir,len,(1.-pp.x)*pp.y,fL,iL,jL,kL,nL);
  setF(dir,len,pp.x*pp.y,gL,jL,kL,lL,oL);
  float dirR=dot(dir,dir);bool zro=dirR<1./32768.;
  dirR=inversesqrt(max(dirR,1e-9));dirR=zro?1.:dirR;dir.x=zro?1.:dir.x;dir*=dirR;
  len=len*.5;len*=len;
  float stretch=dot(dir,dir)/max(abs(dir.x),abs(dir.y));
  vec2 len2=vec2(1.+(stretch-1.)*len,1.-.5*len);
  float lob=.5+((.25-.04)-.5)*len;float clp=1./lob;
  vec3 min4=min(min(f,g),min(j,k)),max4=max(max(f,g),max(j,k));
  vec3 aC=vec3(0.);float aW=0.;
  tap(aC,aW,vec2(0,-1)-pp,dir,len2,lob,clp,b);tap(aC,aW,vec2(1,-1)-pp,dir,len2,lob,clp,c);
  tap(aC,aW,vec2(-1,1)-pp,dir,len2,lob,clp,i);tap(aC,aW,vec2(0,1)-pp,dir,len2,lob,clp,j);
  tap(aC,aW,vec2(0,0)-pp,dir,len2,lob,clp,f);tap(aC,aW,vec2(-1,0)-pp,dir,len2,lob,clp,e);
  tap(aC,aW,vec2(1,1)-pp,dir,len2,lob,clp,k);tap(aC,aW,vec2(2,1)-pp,dir,len2,lob,clp,l);
  tap(aC,aW,vec2(2,0)-pp,dir,len2,lob,clp,h);tap(aC,aW,vec2(1,0)-pp,dir,len2,lob,clp,g);
  tap(aC,aW,vec2(1,2)-pp,dir,len2,lob,clp,o);tap(aC,aW,vec2(0,2)-pp,dir,len2,lob,clp,n);
  gl_FragColor=vec4(min(max4,max(min4,aC/aW)),1.);}`,
    // FSR 1 RCAS (robust contrast-adaptive sharpening), FsrRcasF with denoise.
    rcas: HDR + `uniform vec2 sz;uniform float sharp;
vec3 at(vec2 o){return texture2D(t,(gl_FragCoord.xy+o)/sz).rgb;}
float lm(vec3 c){return c.b*.5+(c.r*.5+c.g);}
void main(){
  vec3 b=at(vec2(0,-1)),d=at(vec2(-1,0)),e=at(vec2(0)),f=at(vec2(1,0)),h=at(vec2(0,1));
  float bL=lm(b),dL=lm(d),eL=lm(e),fL=lm(f),hL=lm(h);
  float nz=clamp(abs(.25*(bL+dL+fL+hL)-eL)/(max(max(max(bL,dL),max(eL,fL)),hL)-min(min(min(bL,dL),min(eL,fL)),hL)+1e-5),0.,1.);
  nz=-.5*nz+1.;
  vec3 mn=min(min(b,d),min(f,h)),mx=max(max(b,d),max(f,h));
  vec3 hitMin=min(mn,e)/(4.*mx+1e-5),hitMax=(vec3(1.)-max(mx,e))/(4.*mn-vec3(4.)-1e-5);
  vec3 lobe3=max(-hitMin,hitMax);
  float lobe=max(-.1875,min(max(lobe3.r,max(lobe3.g,lobe3.b)),0.))*sharp*nz;
  gl_FragColor=vec4((lobe*(b+d+h+f)+e)/(4.*lobe+1.),1.);}`,
    bright: HDR + `uniform vec2 px;uniform float thr;
void main(){vec3 c=(texture2D(t,uv+px*vec2(-.5,-.5)).rgb+texture2D(t,uv+px*vec2(.5,-.5)).rgb+texture2D(t,uv+px*vec2(-.5,.5)).rgb+texture2D(t,uv+px*vec2(.5,.5)).rgb)*.25;
  gl_FragColor=vec4(max(c-thr,0.)/(1.-thr),1.);}`,
    blur: HDR + `uniform vec2 d;
void main(){vec3 s=texture2D(t,uv).rgb*.227027;
  s+=(texture2D(t,uv+d*1.3846).rgb+texture2D(t,uv-d*1.3846).rgb)*.3162162;
  s+=(texture2D(t,uv+d*3.2308).rgb+texture2D(t,uv-d*3.2308).rgb)*.0702703;
  gl_FragColor=vec4(s,1.);}`,
    main: HDR + `uniform sampler2D bl;uniform vec2 px;uniform float sharp,bloom,edge,dith,flt;uniform vec2 res;vec2 U;
float lm(vec3 c){return dot(c,vec3(.299,.587,.114));}
vec3 at(vec2 o){return texture2D(t,U+o*px).rgb;}
float bayer(vec2 p){p=mod(floor(p),4.);vec2 a=mod(p,2.),b=floor(p/2.);
  return (4.*mod(2.*a.x+3.*a.y,4.)+mod(2.*b.x+3.*b.y,4.)+.5)/16.;}
void main(){
  U=uv;vec2 fp=gl_FragCoord.xy;float vg=1.;
  if(flt>.5&&flt<1.5){vec2 q=uv*2.-1.;q*=1.+dot(q.yx,q.yx)*vec2(.04,.06);U=q*.5+.5;vg=(U.x<0.||U.x>1.||U.y<0.||U.y>1.)?0.:1.;}
  else if(flt>5.5&&flt<6.5)U=(floor(uv*res/4.)+.5)*4./res;
  vec3 c=at(vec2(0));if(flt>6.5&&flt<7.5)c=vec3(at(vec2(-2,0)).r,c.g,at(vec2(2,0)).b);
  if(sharp>0.){ // CAS-style: weight falls with local contrast so already-sharp edges don't ring
    vec3 a=at(vec2(0,-1)),b=at(vec2(-1,0)),d=at(vec2(1,0)),e=at(vec2(0,1));
    vec3 mn=min(min(a,b),min(min(d,e),c)),mx=max(max(a,b),max(max(d,e),c));
    vec3 amp=sqrt(clamp(min(mn,1.-mx)/max(mx,1e-4),0.,1.));
    vec3 w=-amp*mix(.125,.2,sharp);
    c=clamp((w*(a+b+d+e)+c)/(1.+4.*w),0.,1.);}
  if(bloom>0.) c+=texture2D(bl,uv).rgb*bloom;
  if(edge>0.){
    float l00=lm(at(vec2(-1,-1))),l10=lm(at(vec2(0,-1))),l20=lm(at(vec2(1,-1))),l01=lm(at(vec2(-1,0))),l21=lm(at(vec2(1,0))),
          l02=lm(at(vec2(-1,1))),l12=lm(at(vec2(0,1))),l22=lm(at(vec2(1,1)));
    float gx=l20+2.*l21+l22-l00-2.*l01-l02,gy=l02+2.*l12+l22-l00-2.*l10-l20;
    c=mix(c,vec3(.03),smoothstep(.22,.5,length(vec2(gx,gy))));}
  if(dith>.5){
    float t=bayer(gl_FragCoord.xy);
    if(dith<1.5)      c=floor(c*3.+t)/3.;                          // 64 colours: 4 levels per channel
    else if(dith<2.5){vec3 n=vec3(1.,3.,1.);c=floor(c*n+t)/n;}    // 16 colours: 2 x 4 x 2 levels (R,G,B)
    else{float i=floor(lm(c)*3.+t);                                // Game Boy: 4 greens
      c=i<.5?vec3(.059,.22,.059):i<1.5?vec3(.188,.384,.188):i<2.5?vec3(.545,.675,.059):vec3(.608,.737,.059);}}
  if(flt>.5&&flt<1.5){c*=vg*(.78+.22*sin(fp.y*3.14159));c*=.85+.15*sin(fp.x*2.094+vec3(0.,2.094,4.189));c*=1.15;}   // CRT: curvature, scanlines, aperture mask
  else if(flt>1.5&&flt<2.5)c*=.75+.25*sin(fp.y*3.14159);
  else if(flt>2.5&&flt<3.5){vec2 g=mod(fp,3.);c*=(g.x<1.||g.y<1.)?.7:1.1;}
  else if(flt>3.5&&flt<4.5)c=vec3(lm(c));
  else if(flt>4.5&&flt<5.5){float l=lm(c);c=clamp(vec3(l*1.2,l*.95,l*.7),0.,1.);}
  else if(flt>7.5&&flt<8.5)c=vec3(1.)-c;
  else if(flt>8.5&&flt<9.5)c*=smoothstep(1.1,.3,length(uv-.5)*1.4);
  gl_FragColor=vec4(c,1.);}`,
    jpg_fh: 'precision mediump float;precision mediump int;varying vec2 uv;uniform sampler2D t;uniform vec2 res;\n#define PI 3.14159265359\nvoid main(){vec2 fc=gl_FragCoord.xy-0.5; float bx=floor(fc.x/8.)*8.; float u=mod(fc.x,8.);\n vec3 sum=vec3(0.); for(int n=0;n<8;n++){ vec3 s=texture2D(t,vec2(bx+float(n)+0.5,fc.y+0.5)/res).rgb; float Y=dot(s,vec3(0.299,0.587,0.114)); vec3 ycc=vec3(Y,0.564*(s.b-Y)+0.5,0.713*(s.r-Y)+0.5)*255.0-128.0; sum+=cos((2.0*float(n)+1.0)*u*PI/16.0)*ycc; }\n float cu=(u<0.5)?0.70710678:1.0; gl_FragColor=vec4(0.5*cu*sum,1.0); }',
    jpg_fv: 'precision mediump float;precision mediump int;varying vec2 uv;uniform sampler2D t;uniform vec2 res;\n#define PI 3.14159265359\nvoid main(){vec2 fc=gl_FragCoord.xy-0.5; float by=floor(fc.y/8.)*8.; float v=mod(fc.y,8.);\n vec3 sum=vec3(0.); for(int n=0;n<8;n++){ vec3 s=texture2D(t,vec2(fc.x+0.5,by+float(n)+0.5)/res).rgb; sum+=cos((2.0*float(n)+1.0)*v*PI/16.0)*s; }\n float cv=(v<0.5)?0.70710678:1.0; gl_FragColor=vec4(0.5*cv*sum,1.0); }',
    jpg_q: 'precision mediump float;precision mediump int;varying vec2 uv;uniform sampler2D t;uniform vec2 res;uniform float quality;\nfloat QY(float i){ if(i<8.)return (i<1.)?16.:(i<2.)?11.:(i<3.)?10.:(i<4.)?16.:(i<5.)?24.:(i<6.)?40.:(i<7.)?51.:61.; if(i<16.){float j=i-8.; return (j<1.)?12.:(j<2.)?12.:(j<3.)?14.:(j<4.)?19.:(j<5.)?26.:(j<6.)?58.:(j<7.)?60.:55.;} if(i<24.){float j=i-16.; return (j<1.)?14.:(j<2.)?13.:(j<3.)?16.:(j<4.)?24.:(j<5.)?40.:(j<6.)?57.:(j<7.)?69.:56.;} if(i<32.){float j=i-24.; return (j<1.)?14.:(j<2.)?17.:(j<3.)?22.:(j<4.)?29.:(j<5.)?51.:(j<6.)?87.:(j<7.)?80.:62.;} if(i<40.){float j=i-32.; return (j<1.)?18.:(j<2.)?22.:(j<3.)?37.:(j<4.)?56.:(j<5.)?68.:(j<6.)?109.:(j<7.)?103.:77.;} if(i<48.){float j=i-40.; return (j<1.)?24.:(j<2.)?35.:(j<3.)?55.:(j<4.)?64.:(j<5.)?81.:(j<6.)?104.:(j<7.)?113.:92.;} if(i<56.){float j=i-48.; return (j<1.)?49.:(j<2.)?64.:(j<3.)?78.:(j<4.)?87.:(j<5.)?103.:(j<6.)?121.:(j<7.)?120.:101.;} float j=i-56.; return (j<1.)?72.:(j<2.)?92.:(j<3.)?95.:(j<4.)?98.:(j<5.)?112.:(j<6.)?100.:(j<7.)?103.:99.; }\nfloat QC(float i){ if(i<8.)return (i<1.)?17.:(i<2.)?18.:(i<3.)?24.:(i<4.)?47.:99.; if(i<16.){float j=i-8.; return (j<1.)?18.:(j<2.)?21.:(j<3.)?26.:(j<4.)?66.:99.;} if(i<24.){float j=i-16.; return (j<1.)?24.:(j<2.)?26.:(j<3.)?56.:99.;} if(i<32.){float j=i-24.; return (j<1.)?47.:(j<2.)?66.:99.;} return 99.; }\nvoid main(){vec2 fc=gl_FragCoord.xy-0.5; float u=mod(fc.x,8.); float v=mod(fc.y,8.); float idx=v*8.+u; vec3 c=texture2D(t,(fc+0.5)/res).rgb; float qScale=mix(0.15,50.0,pow(quality/100.,3.0)); vec3 q=vec3(QY(idx)*qScale, QC(idx)*qScale, QC(idx)*qScale); q=max(q,vec3(1.)); gl_FragColor=vec4(floor(c/q+0.5)*q,1.0); }',
    jpg_iv: 'precision mediump float;precision mediump int;varying vec2 uv;uniform sampler2D t;uniform vec2 res;\n#define PI 3.14159265359\nvoid main(){vec2 fc=gl_FragCoord.xy-0.5; float by=floor(fc.y/8.)*8.; float y=mod(fc.y,8.);\n vec3 sum=vec3(0.); for(int k=0;k<8;k++){ float ck=(k==0)?0.70710678:1.0; vec3 coeff=texture2D(t,vec2(fc.x+0.5,by+float(k)+0.5)/res).rgb; sum+=ck*coeff*cos((2.0*y+1.0)*float(k)*PI/16.0); }\n gl_FragColor=vec4(0.5*sum,1.0); }',
    jpg_ih: 'precision mediump float;precision mediump int;varying vec2 uv;uniform sampler2D t;uniform vec2 res;\n#define PI 3.14159265359\nvoid main(){vec2 fc=gl_FragCoord.xy-0.5; float bx=floor(fc.x/8.)*8.; float x=mod(fc.x,8.);\n vec3 sum=vec3(0.); for(int k=0;k<8;k++){ float ck=(k==0)?0.70710678:1.0; vec3 coeff=texture2D(t,vec2(bx+float(k)+0.5,fc.y+0.5)/res).rgb; sum+=ck*coeff*cos((2.0*x+1.0)*float(k)*PI/16.0); }\n vec3 c=0.5*sum; float Y=(c.x+128.0)/255.0; float Cb=c.y/255.0; float Cr=c.z/255.0;\n vec3 rgb=vec3(Y+1.402*Cr, Y-0.714136*Cr-0.344136*Cb, Y+1.772*Cb);\n gl_FragColor=vec4(clamp(rgb,0.,1.),1.0); }',
  };

  function prog(gl, name) {
    if (S.progs[name]) return S.progs[name];
    const mk = (type, src) => { const s = gl.createShader(type); gl.shaderSource(s, src); gl.compileShader(s); if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(name + ': ' + gl.getShaderInfoLog(s)); return s; };
    const p = gl.createProgram();
    gl.attachShader(p, mk(gl.VERTEX_SHADER, VS)); gl.attachShader(p, mk(gl.FRAGMENT_SHADER, FS[name]));
    gl.bindAttribLocation(p, 0, 'p'); gl.linkProgram(p);
    if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(name + ': ' + gl.getProgramInfoLog(p));
    const u = {}; for (let i = 0, n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS); i < n; i++) { const nm = gl.getActiveUniform(p, i).name; u[nm] = gl.getUniformLocation(p, nm); }
    return (S.progs[name] = { p, u });
  }
  function target(gl, key, w, h, float) {
    let type = float && S.floatExt ? gl.FLOAT : gl.UNSIGNED_BYTE;
    let filter = type === gl.FLOAT ? gl.NEAREST : gl.LINEAR;
    let t = S.targets[key];
    if (t && t.w === w && t.h === h && t.type === type) return t;
    if (!t) { t = S.targets[key] = { tex: gl.createTexture(), fbo: gl.createFramebuffer(), w: 0, h: 0, type: null }; }
    gl.bindTexture(gl.TEXTURE_2D, t.tex);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, w, h, 0, gl.RGBA, type, null);
    for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, filter], [gl.TEXTURE_MAG_FILTER, filter], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v);
    gl.bindFramebuffer(gl.FRAMEBUFFER, t.fbo);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, t.tex, 0);
    if (type === gl.FLOAT && gl.checkFramebufferStatus(gl.FRAMEBUFFER) !== gl.FRAMEBUFFER_COMPLETE) {
      type = gl.UNSIGNED_BYTE; filter = gl.LINEAR;
      gl.bindTexture(gl.TEXTURE_2D, t.tex);
      gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, w, h, 0, gl.RGBA, type, null);
      for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, filter], [gl.TEXTURE_MAG_FILTER, filter], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v);
      gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, t.tex, 0);
      S.floatExt = null;
    }
    t.w = w; t.h = h; t.type = type; return t;
  }
  // One full-screen pass: program `name`, texture(s) bound to units 0 (and 1), uniforms via cb, into target `dst` (null = the overlay canvas).
  function pass(name, src, dst, w, h, cb, src2) {
    const gl = S.gl, P = prog(gl, name);
    gl.bindFramebuffer(gl.FRAMEBUFFER, dst ? dst.fbo : null); gl.viewport(0, 0, w, h);
    gl.useProgram(P.p);
    gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, src); gl.uniform1i(P.u.t, 0);
    if (src2) { gl.activeTexture(gl.TEXTURE1); gl.bindTexture(gl.TEXTURE_2D, src2); gl.uniform1i(P.u.bl, 1); gl.activeTexture(gl.TEXTURE0); }
    if (cb) cb(P.u, gl);
    gl.drawArrays(gl.TRIANGLES, 0, 3);
  }

  function setup() {
    if (S.gl) return true;
    const ov = document.createElement('canvas'); ov.id = 'fxcanvas';
    ov.style.cssText = 'position:fixed;pointer-events:none;z-index:1;display:none';
    S.canvas.insertAdjacentElement('afterend', ov);
    const gl = ov.getContext('webgl', { alpha: false, antialias: false, depth: false, stencil: false, premultipliedAlpha: false, preserveDrawingBuffer: false });
    if (!gl) return false;
    S.ov = ov; S.gl = gl;
    S.floatExt = gl.getExtension('OES_texture_float'); S.floatBufExt = gl.getExtension('WEBGL_color_buffer_float') || gl.getExtension('EXT_color_buffer_float');
    S.quad = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, S.quad);
    gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 3, -1, -1, 3]), gl.STATIC_DRAW);
    gl.enableVertexAttribArray(0); gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
    gl.disable(gl.DEPTH_TEST); gl.disable(gl.BLEND);
    S.srcTex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, S.srcTex);
    for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, gl.LINEAR], [gl.TEXTURE_MAG_FILTER, gl.LINEAR], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v);
    gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, true);
    return true;
  }

  const updCss = () => {
    const r = S.canvas.getBoundingClientRect(); S.rect = r;
    S.css[0] = Math.min(4096, Math.max(2, Math.round(r.width * S.scale))); S.css[1] = Math.min(4096, Math.max(2, Math.round(r.height * S.scale)));
  };

  function configure(cfg) {
    Object.assign(S.cfg, cfg);
    const c = S.cfg, nearestChanged = c.nearest !== S.nearestApplied;
    S.scale = Math.min(2, Math.max(0.25, (+c.scale || 100) / 100));
    if (S.canvas) updCss();
    S.on = !!(S.canvas && (S.scale !== 1 || c.dither !== 'off' || c.sharpen > 0 || c.bloom > 0 || c.edges || c.filter !== 'off' || c.jpeg > 0));
    if (S.on && !setup()) { S.on = false; console.warn('[postfx] no WebGL for the overlay'); }
    if (S.ov) S.ov.style.display = S.on ? 'block' : 'none';
    if (nearestChanged) { S.nearestApplied = c.nearest; reapplyFilters(); }
  }

  // Called once after each engine render, in the same task (the engine's drawing buffer is still valid).
  function frame() {
    if (!S.on) return;
    const gl = S.gl, c = S.cfg, ec = S.canvas, r = S.rect || ec.getBoundingClientRect();
    const ow = Math.max(2, Math.round(r.width)), oh = Math.max(2, Math.round(r.height)), iw = ec.width, ih = ec.height;
    if (S.ov.width !== ow || S.ov.height !== oh) { S.ov.width = ow; S.ov.height = oh; }
    S.ov.style.left = r.left + 'px'; S.ov.style.top = r.top + 'px'; S.ov.style.width = r.width + 'px'; S.ov.style.height = r.height + 'px';
    gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, S.srcTex);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, ec);
    let cur = S.srcTex;
    const fsr = S.scale < 1 && c.fsr, main = !fsr || c.dither !== 'off' || c.sharpen > 0 || c.bloom > 0 || c.edges || c.filter !== 'off' || c.jpeg > 0;   // scale != 1 without FSR: the main pass is the (bilinear) resample
    if (fsr) {
      const a = target(gl, 'easu', ow, oh);
      pass('easu', cur, a, ow, oh, (u) => { gl.uniform2f(u.inSz, iw, ih); gl.uniform2f(u.outSz, ow, oh); });
      const b = main ? target(gl, 'rcas', ow, oh) : null;
      pass('rcas', a.tex, b, ow, oh, (u) => { gl.uniform2f(u.sz, ow, oh); gl.uniform1f(u.sharp, Math.pow(2, -0.2)); });   // sharpness 0.2 stops
      cur = b ? b.tex : null;
    }
    if (!main) return;
    const w = fsr ? ow : iw, h = fsr ? oh : ih;
    if (c.jpeg > 0 && S.floatExt && !S.jpegBroken) {
      try {
        const j1 = target(gl, 'j1', w, h, true), j2 = target(gl, 'j2', w, h, true), j3 = target(gl, 'j3', w, h, true), j4 = target(gl, 'j4', w, h);
        pass('jpg_fh', cur, j1, w, h, (u) => { gl.uniform2f(u.res, w, h); });
        pass('jpg_fv', j1.tex, j2, w, h, (u) => { gl.uniform2f(u.res, w, h); });
        pass('jpg_q',  j2.tex, j3, w, h, (u) => { gl.uniform2f(u.res, w, h); gl.uniform1f(u.quality, c.jpeg || 0); });
        pass('jpg_iv', j3.tex, j2, w, h, (u) => { gl.uniform2f(u.res, w, h); });
        pass('jpg_ih', j2.tex, j4, w, h, (u) => { gl.uniform2f(u.res, w, h); });
        cur = j4.tex;
      } catch (e) { console.error('[postfx] jpeg failed, disabling:', e); S.jpegBroken = true; }
    }
    let bloomTex = null;
    if (c.bloom > 0) {
      const bw = Math.max(2, w >> 1), bh = Math.max(2, h >> 1), t1 = target(gl, 'b1', bw, bh), t2 = target(gl, 'b2', bw, bh);
      pass('bright', cur, t1, bw, bh, (u) => { gl.uniform2f(u.px, 1 / w, 1 / h); gl.uniform1f(u.thr, 0.6); });
      pass('blur', t1.tex, t2, bw, bh, (u) => gl.uniform2f(u.d, 1 / bw, 0));
      pass('blur', t2.tex, t1, bw, bh, (u) => gl.uniform2f(u.d, 0, 1 / bh));
      bloomTex = t1.tex;
    }
    const D = { off: 0, '64': 1, '16': 2, gb: 3 }[c.dither] || 0;
    pass('main', cur, null, ow, oh, (u) => {
      gl.uniform2f(u.px, 1 / w, 1 / h); gl.uniform1f(u.sharp, c.sharpen / 100); gl.uniform1f(u.bloom, c.bloom / 100 * 1.5);
      gl.uniform1f(u.edge, c.edges ? 1 : 0); gl.uniform1f(u.dith, D); gl.uniform2f(u.res, ow, oh); gl.uniform1f(u.flt, FLT.indexOf(c.filter) + 1);
    }, bloomTex || cur);
  }

  const FLT = ['crt', 'scanlines', 'lcd', 'mono', 'sepia', 'pixelate', 'vhs', 'invert', 'vignette'];   // indexOf+1 = shader id; 0 = off
  window.RCPostFx = {
    // Engine canvas init: the engine reads its size from Module.rbxCanvasCss ([w,h] in CSS px); handing it the array lets the page scale it for FSR.
    init(canvas) {
      S.canvas = canvas; updCss();
      new ResizeObserver(updCss).observe(canvas);
      return S.css;
    },
    configure, frame,
    get active() { return S.on; },
    get scale() { return S.scale; },
  };
})();
