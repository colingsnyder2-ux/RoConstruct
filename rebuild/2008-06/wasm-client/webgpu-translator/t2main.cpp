// t2main.cpp — T2 gate scene: 12 front-parallel regions (a..l) on a wall at
// eye-depth 6, each exercising T2 semantics through the translator API only.
// Pixel rects (960x640 canvas) are shared constants with probe_t2.py/oracle.
//   a 2-unit MODULATE (+unit1 texture matrix)   b DECAL            c BLEND env
//   d TEXGEN EYE_LINEAR + GL_FLAT curved patch   e LINEAR fog       f Ogre COMBINE_X2
//   g spot+attenuated light pool                 h COLOR_MATERIAL   i NV combiner (subset)
//   j ADD                                        k COMBINE INTERPOLATE  l COMBINE DOT3_RGB
#include "glwgpu.h"
#include <emscripten.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>

EM_JS(void, setStatus, (const char* msg), {
  const t = UTF8ToString(msg); console.log('[t2] ' + t);
  const el = document.getElementById('status'); if (el) el.textContent = t;
});
EM_JS(void, canvasSize, (uint32_t* w, uint32_t* h), {
  const c = document.getElementById('canvas');
  const W = Math.max(1, Math.round((c.clientWidth||c.width||960)));
  const H = Math.max(1, Math.round((c.clientHeight||c.height||640)));
  if (c.width!==W||c.height!==H){c.width=W;c.height=H;}
  HEAPU32[w>>2]=W; HEAPU32[h>>2]=H;
});

// region pixel rects (x0,y0,x1,y1), y down. cols/rows shared with probe/oracle.
static const int kRects[12][4] = {
  {40,30,300,150},{330,30,590,150},{620,30,920,150},      // a b c
  {40,190,300,310},{330,190,590,310},{620,190,920,310},   // d e f
  {40,350,300,470},{330,350,590,470},{620,350,920,470},   // g h i
  {40,510,300,630},{330,510,590,630},{620,510,920,630}};  // j k l
static const float kTan25 = 0.466307658f; // tan(25deg)
static void rectWorld(const int r[4], float& cx, float& cy, float& w, float& h) {
  float halfH = kTan25*6.f, halfW = halfH*1.5f;
  float nx0 = 2.f*r[0]/960.f-1.f, nx1 = 2.f*r[2]/960.f-1.f;
  float nyT = 1.f-2.f*r[1]/640.f, nyB = 1.f-2.f*r[3]/640.f; // GL y up
  cx = 0.5f*(nx0+nx1)*halfW; cy = 0.5f*(nyT+nyB)*halfH;
  w = (nx1-nx0)*halfW; h = (nyT-nyB)*halfH;
}

// textures ------------------------------------------------------------------
static GLuint makeTex(const std::vector<uint8_t>& px,int w,int h,bool mips){
  GLuint id=0; glGenTextures(1,&id); glBindTexture(GL_TEXTURE_2D,id);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, mips?GL_LINEAR_MIPMAP_LINEAR:GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
  if (mips) glGenerateMipmap(GL_TEXTURE_2D);
  return id;
}
static std::vector<uint8_t> checkerTex(int w,int h,int cell,uint8_t c1[4],uint8_t c2[4]){
  std::vector<uint8_t> px((size_t)w*h*4);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    uint8_t* p=&px[((size_t)y*w+x)*4]; uint8_t* c=(((x/cell)+(y/cell))%2==0)?c1:c2;
    memcpy(p,c,4);
  }
  return px;
}
static std::vector<uint8_t> solidTex(int w,int h,uint8_t c[4]){
  std::vector<uint8_t> px((size_t)w*h*4);
  for(size_t i=0;i<px.size();i+=4) memcpy(&px[i],c,4);
  return px;
}
static GLuint g_base, g_detail, g_decal, g_blend, g_solid300, g_solid750, g_checker;
static bool g_setup=false;

static void setup() {
  uint8_t cream[4]={245,240,225,255}, orange[4]={200,90,40,255};
  g_base = makeTex(checkerTex(64,64,8,cream,orange),64,64,true);
  { // detail: left half white, right half 0.6 grey (alpha 255)
    std::vector<uint8_t> px(32*32*4);
    for(int y=0;y<32;y++)for(int x=0;x<32;x++){ uint8_t* p=&px[((size_t)y*32+x)*4];
      uint8_t v = x<16?255:153; p[0]=p[1]=p[2]=v; p[3]=255; }
    g_detail = makeTex(px,32,32,false);
  }
  { // decal: left alpha .25 yellow, right alpha .75 green
    std::vector<uint8_t> px(32*16*4);
    for(int y=0;y<16;y++)for(int x=0;x<32;x++){ uint8_t* p=&px[((size_t)y*32+x)*4];
      if(x<16){p[0]=255;p[1]=217;p[2]=51;p[3]=64;} else {p[0]=51;p[1]=255;p[2]=102;p[3]=191;} }
    g_decal = makeTex(px,32,16,false);
  }
  { // blend tex: alpha halves .3 (x<16) / .8, rgb white
    std::vector<uint8_t> px(32*16*4);
    for(int y=0;y<16;y++)for(int x=0;x<32;x++){ uint8_t* p=&px[((size_t)y*32+x)*4];
      p[0]=p[1]=p[2]=255; p[3]= x<16?77:204; }
    g_blend = makeTex(px,32,16,false);
  }
  uint8_t s300[4]={77,51,26,102}; g_solid300 = makeTex(solidTex(16,16,s300),16,16,false);
  uint8_t s750[4]={191,140,89,255}; g_solid750 = makeTex(solidTex(16,16,s750),16,16,false);
  uint32_t grey[4]={120,110,100,255}; (void)grey;
  uint8_t g1[4]={230,230,230,255}, g2[4]={40,40,40,255};
  g_checker = makeTex(checkerTex(64,64,8,g1,g2),64,64,true);
  g_setup=true;
}

// unit quad / patch ---------------------------------------------------------
static const float kQuadPos[6][3] = {
  {-0.5f,-0.5f,0},{0.5f,-0.5f,0},{0.5f,0.5f,0},
  {-0.5f,-0.5f,0},{0.5f,0.5f,0},{-0.5f,0.5f,0}};
static const float kQuadUV[6][2] = {{0,0},{1,0},{1,1},{0,0},{1,1},{0,1}};
static const float kNrmZ[6][3] = {{0,0,1},{0,0,1},{0,0,1},{0,0,1},{0,0,1},{0,0,1}};

static void drawQuad(const float pos[6][3], const float uv[6][2], bool useUV, bool useNrm) {
  glEnableClientState(GL_VERTEX_ARRAY);
  glVertexPointer(3,GL_FLOAT,0,pos);
  if (useNrm) { glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT,0,kNrmZ); }
  else glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_COLOR_ARRAY);
  if (useUV) { glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2,GL_FLOAT,0,uv); }
  else glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDrawArrays(GL_TRIANGLES,0,6);
}
static void regionBase(int idx, float& cx, float& cy, float& w, float& h) {
  rectWorld(kRects[idx],cx,cy,w,h);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(0,0,-6.f);
  glPushMatrix(); glTranslatef(cx,cy,0); glScalef(w,h,1);
}
static void resetCommon() {
  glDisable(GL_LIGHTING); glDisable(GL_FOG); glDisable(GL_BLEND); glDisable(GL_ALPHA_TEST);
  glDisable(GL_COLOR_MATERIAL); glDisable(GL_REGISTER_COMBINERS_NV);
  glShadeModel(GL_SMOOTH);
  for(int u=0;u<4;u++){ glActiveTexture(GL_TEXTURE0+u); glDisable(GL_TEXTURE_GEN_S); glDisable(GL_TEXTURE_GEN_T);
    glDisable(GL_TEXTURE_GEN_R); glDisable(GL_TEXTURE_GEN_Q); glDisable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV,GL_RGB_SCALE,1); glTexEnvi(GL_TEXTURE_ENV,GL_ALPHA_SCALE,1);
    glTexEnvi(GL_TEXTURE_ENV,GL_RGB_BIAS,0); glTexEnvi(GL_TEXTURE_ENV,GL_ALPHA_BIAS,0);
    glMatrixMode(GL_TEXTURE); glLoadIdentity(); }
  glActiveTexture(GL_TEXTURE0); glMatrixMode(GL_MODELVIEW);
  glDisable(GL_LIGHT0);
  glColor4f(1,1,1,1);
}
static void bindUnit(int u, GLuint tex, GLenum envMode) {
  glActiveTexture(GL_TEXTURE0+u); glBindTexture(GL_TEXTURE_2D,tex);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,envMode); glEnable(GL_TEXTURE_2D);
  glActiveTexture(GL_TEXTURE0);
}

static void frame() {
  if (!glwBeginFrame()) return;
  if (!g_setup) setup();
  glViewport(0,0,960,640);
  glClearColor(0.07f,0.09f,0.16f,1.f); glClearDepth(1.f);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS); glDepthMask(GL_TRUE);
  glDisable(GL_CULL_FACE);
  float aspect=1.5f, tn=kTan25*0.1f;
  glMatrixMode(GL_PROJECTION); glLoadIdentity();
  glFrustum(-aspect*tn,aspect*tn,-tn,tn,0.1f,100.f);
  glMatrixMode(GL_MODELVIEW);

  float cx,cy,w,h;
  // ---- a: two-unit MODULATE, unit1 texture-matrix scale x2
  resetCommon(); regionBase(0,cx,cy,w,h);
  glColor4f(1,1,1,1);
  bindUnit(0,g_base,GL_MODULATE);
  glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D,g_detail);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE); glEnable(GL_TEXTURE_2D);
  glMatrixMode(GL_TEXTURE); glLoadIdentity(); glScalef(2,2,1);
  glActiveTexture(GL_TEXTURE0); glMatrixMode(GL_MODELVIEW);
  { // unit0 + unit1 texcoord arrays (per-unit pointers, GL style)
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3,GL_FLOAT,0,kQuadPos);
    glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY);
    glActiveTexture(GL_TEXTURE0);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2,GL_FLOAT,0,kQuadUV);
    glActiveTexture(GL_TEXTURE1);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2,GL_FLOAT,0,kQuadUV);
    glActiveTexture(GL_TEXTURE0);
    glDrawArrays(GL_TRIANGLES,0,6);
  }
  glPopMatrix();

  // ---- b: DECAL (prev fixed blue, tex halves alpha .25/.75)
  resetCommon(); regionBase(1,cx,cy,w,h);
  glColor4f(0.2f,0.4f,0.9f,1.f);
  bindUnit(0,g_decal,GL_DECAL);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- c: BLEND env (envColor mixes by tex alpha; tex alpha .3/.8)
  resetCommon(); regionBase(2,cx,cy,w,h);
  glColor4f(0.85f,0.35f,0.3f,1.f);
  bindUnit(0,g_blend,GL_BLEND);
  { glActiveTexture(GL_TEXTURE0); float ec[4]={0.15f,0.85f,0.25f,0.6f};
    glTexEnvfv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_COLOR,ec); }
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- d: TEXGEN EYE_LINEAR checker on curved patch + GL_FLAT
  resetCommon();
  {
    // curved patch grid (dome toward camera), normals radial-ish
    static float pp[25][3]; static float nn[25][3]; static uint32_t idx[4*4*6];
    static bool built=false;
    if(!built){ int t=0;
      for(int j=0;j<5;j++)for(int i=0;i<5;i++){ int id=j*5+i;
        float x=-0.5f+i*0.25f, y=-0.5f+j*0.25f; float r2=x*x+y*y;
        pp[id][0]=x; pp[id][1]=y; pp[id][2]=0.4f*(1.f-r2*1.6f);
        float inv=1.f/sqrtf(x*x*2.2f+y*y*2.2f+1.f);
        nn[id][0]=x*1.5f*inv; nn[id][1]=y*1.5f*inv; nn[id][2]=inv; }
      for(int j=0;j<4;j++)for(int i=0;i<4;i++){ int a=j*5+i,b=a+1,c=a+5,d=c+1;
        idx[t++]=a;idx[t++]=b;idx[t++]=c; idx[t++]=b;idx[t++]=d;idx[t++]=c; }
      built=true; }
    regionBase(3,cx,cy,w,h);
    glColor4f(1,1,1,1);
    glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glShadeModel(GL_FLAT);
    { float dir[4]={0.35f,0.55f,0.75f,0.f}; glLightfv(GL_LIGHT0,GL_POSITION,dir);
      float d[4]={0.95f,0.95f,0.95f,1.f}; glLightfv(GL_LIGHT0,GL_DIFFUSE,d);
      float a[4]={0.35f,0.35f,0.35f,1.f}; glLightfv(GL_LIGHT0,GL_AMBIENT,a); }
    { float ma[4]={0.4f,0.4f,0.4f,1.f}; glMaterialfv(GL_FRONT,GL_AMBIENT,ma);
      float md[4]={1,1,1,1}; glMaterialfv(GL_FRONT,GL_DIFFUSE,md); }
    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,g_checker);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE); glEnable(GL_TEXTURE_2D);
    glTexGeni(GL_S,GL_TEXTURE_GEN_MODE,GL_EYE_LINEAR);
    glTexGeni(GL_T,GL_TEXTURE_GEN_MODE,GL_EYE_LINEAR);
    { float ps[4]={0.45f,0.f,0.f,2.2f}; float pt[4]={0.f,0.45f,0.f,2.2f};
      glTexGenfv(GL_S,GL_EYE_PLANE,ps); glTexGenfv(GL_T,GL_EYE_PLANE,pt); }
    glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T);
    // patch via indexed client arrays
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3,GL_FLOAT,0,pp);
    glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT,0,nn);
    glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDrawElements(GL_TRIANGLES,96,GL_UNSIGNED_INT,idx);
    glPopMatrix();
  }

  // ---- e: LINEAR fog on slanted quad
  resetCommon(); regionBase(4,cx,cy,w,h);
  glRotatef(-50.f,1,0,0);
  glColor4f(0.75f,0.45f,0.25f,1.f);
  glEnable(GL_FOG); glFogi(GL_FOG_MODE,GL_LINEAR);
  { float fc[4]={0.92f,0.88f,0.72f,1.f}; glFogfv(GL_FOG_COLOR,fc); }
  glFogf(GL_FOG_START,5.2f); glFogf(GL_FOG_END,7.5f); glFogf(GL_FOG_DENSITY,1.f);
  drawQuad(kQuadPos,kQuadUV,false,false);
  glPopMatrix();

  // ---- f: Ogre _setTextureBlendMode LBX_MODULATE_X2 (GL_COMBINE, RGB_SCALE=2)
  resetCommon(); regionBase(5,cx,cy,w,h);
  glColor4f(0.5f,0.6f,0.7f,1.f);
  glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,g_base); glEnable(GL_TEXTURE_2D);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_COMBINE);
  glTexEnvi(GL_TEXTURE_ENV,GL_COMBINE_RGB,GL_MODULATE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE0_RGB,GL_TEXTURE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE1_RGB,GL_PREVIOUS);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND0_RGB,GL_SRC_COLOR);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND1_RGB,GL_SRC_COLOR);
  glTexEnvi(GL_TEXTURE_ENV,GL_RGB_SCALE,2);
  glTexEnvi(GL_TEXTURE_ENV,GL_COMBINE_ALPHA,GL_MODULATE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE0_ALPHA,GL_TEXTURE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE1_ALPHA,GL_PREVIOUS);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND0_ALPHA,GL_SRC_ALPHA);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND1_ALPHA,GL_SRC_ALPHA);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- g: spot + attenuation pool (light set under base camera MV -> eye (cx,cy,-3))
  resetCommon();
  rectWorld(kRects[6],cx,cy,w,h);
  glEnable(GL_LIGHTING); glEnable(GL_LIGHT0);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(0,0,-6.f);
  { float p[4]={cx,cy,3.f,1.f}; // MV*p = (cx,cy,-3,1): 3 units in front of quad plane (eye z=-6)
    glLightfv(GL_LIGHT0,GL_POSITION,p);
    float sd[3]={0,0,-1}; glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,sd);
    glLightf(GL_LIGHT0,GL_SPOT_CUTOFF,35.f); glLightf(GL_LIGHT0,GL_SPOT_EXPONENT,2.f);
    glLightf(GL_LIGHT0,GL_CONSTANT_ATTENUATION,0.5f);
    glLightf(GL_LIGHT0,GL_LINEAR_ATTENUATION,0.15f);
    glLightf(GL_LIGHT0,GL_QUADRATIC_ATTENUATION,0.05f);
    float d[4]={1,1,1,1}; glLightfv(GL_LIGHT0,GL_DIFFUSE,d);
    float a[4]={0,0,0,1}; glLightfv(GL_LIGHT0,GL_AMBIENT,a);
    float ga[4]={0,0,0,1}; glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ga); }
  regionBase(6,cx,cy,w,h);
  { float ma[4]={0,0,0,1}; glMaterialfv(GL_FRONT,GL_AMBIENT,ma);
    float md[4]={0.9f,0.9f,0.9f,1.f}; glMaterialfv(GL_FRONT,GL_DIFFUSE,md); }
  glColor4f(1,1,1,1);
  { // subdivided grid so per-vertex spot pool actually gradients
    static float gp[144][3]; static float gn[144][3]; static uint32_t gi[11*11*6];
    static bool gb=false;
    if(!gb){ int t=0;
      for(int j=0;j<12;j++)for(int i=0;i<12;i++){ int id=j*12+i;
        gp[id][0]=-0.5f+i/11.f; gp[id][1]=-0.5f+j/11.f; gp[id][2]=0;
        gn[id][0]=0;gn[id][1]=0;gn[id][2]=1; }
      for(int j=0;j<11;j++)for(int i=0;i<11;i++){ int a=j*12+i,b=a+1,c=a+12,d=c+1;
        gi[t++]=a;gi[t++]=b;gi[t++]=c; gi[t++]=b;gi[t++]=d;gi[t++]=c; }
      gb=true; }
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3,GL_FLOAT,0,gp);
    glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT,0,gn);
    glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDrawElements(GL_TRIANGLES,11*11*6,GL_UNSIGNED_INT,gi);
  }
  glPopMatrix();

  // ---- h: COLOR_MATERIAL diffuse tracking on a cube
  resetCommon(); regionBase(7,cx,cy,w,h);
  glRotatef(24.f,0,1,0); glRotatef(16.f,1,0,0); glScalef(0.62f,0.62f,0.62f);
  glEnable(GL_LIGHTING); glEnable(GL_LIGHT0);
  { float dir[4]={0.4f,0.6f,0.7f,0.f}; glLightfv(GL_LIGHT0,GL_POSITION,dir);
    float d[4]={0.95f,0.95f,0.95f,1.f}; glLightfv(GL_LIGHT0,GL_DIFFUSE,d);
    float a[4]={0.3f,0.3f,0.3f,1.f}; glLightfv(GL_LIGHT0,GL_AMBIENT,a);
    float ga[4]={0.25f,0.25f,0.25f,1.f}; glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ga); }
  { float ma[4]={0.5f,0.5f,0.5f,1.f}; glMaterialfv(GL_FRONT,GL_AMBIENT,ma);
    float md[4]={0.15f,0.15f,0.15f,1.f}; glMaterialfv(GL_FRONT,GL_DIFFUSE,md); }
  glEnable(GL_COLOR_MATERIAL); glColorMaterial(GL_FRONT,GL_DIFFUSE);
  glColor4f(0.92f,0.38f,0.12f,1.f);
  {
    struct CF{ float n[3],c[4][3]; };
    const float s=0.5f;
    CF faces[6]={
      {{1,0,0},{{s,-s,s},{s,-s,-s},{s,s,-s},{s,s,s}}},
      {{-1,0,0},{{-s,-s,-s},{-s,-s,s},{-s,s,s},{-s,s,-s}}},
      {{0,1,0},{{-s,s,s},{s,s,s},{s,s,-s},{-s,s,-s}}},
      {{0,-1,0},{{-s,-s,-s},{s,-s,-s},{s,-s,s},{-s,-s,s}}},
      {{0,0,1},{{-s,-s,s},{s,-s,s},{s,s,s},{-s,s,s}}},
      {{0,0,-1},{{s,-s,-s},{-s,-s,-s},{-s,s,-s},{s,s,-s}}}};
    static float vp[24][3]; static float vn[24][3]; static uint32_t vi[36];
    static bool bb=false;
    if(!bb){ int t=0;
      for(int f=0;f<6;f++){ for(int i=0;i<4;i++){ memcpy(vp[f*4+i],faces[f].c[i],12); memcpy(vn[f*4+i],faces[f].n,12);} 
        uint32_t b=f*4; vi[t++]=b;vi[t++]=b+1;vi[t++]=b+2; vi[t++]=b;vi[t++]=b+2;vi[t++]=b+3; }
      bb=true; }
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3,GL_FLOAT,0,vp);
    glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT,0,vn);
    glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_INT,vi);
  }
  glPopMatrix();

  // ---- i: NV register combiner subset (stage0 TEX*PRIMARY -> SPARE0 -> final)
  resetCommon(); regionBase(8,cx,cy,w,h);
  glColor4f(0.85f,0.7f,0.5f,1.f);
  bindUnit(0,g_checker,GL_MODULATE); // env ignored when NV on (generator NV path)
  glCombinerParameteriNV(GL_NUM_GENERAL_COMBINERS_NV,1);
  glCombinerInputNV(GL_COMBINER0_NV,GL_VARIABLE_A_NV,GL_TEXTURE0,GL_UNSIGNED_IDENTITY_NV,GL_RGB,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glCombinerInputNV(GL_COMBINER0_NV,GL_VARIABLE_B_NV,GL_PRIMARY_COLOR_NV,GL_UNSIGNED_IDENTITY_NV,GL_RGB,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glCombinerStageParameterfNV(GL_COMBINER0_NV,GL_BIAS_BY_X_NV,0.f);
  glCombinerStageParameterfNV(GL_COMBINER0_NV,GL_SCALE_BY_X_NV,1.f);
  glCombinerOutputNV(GL_COMBINER0_NV,GL_SPARE0_NV,GL_DISCARD_NV,GL_FALSE,GL_FALSE,GL_TRUE,GL_FALSE,GL_FALSE,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glFinalCombinerInputNV(GL_RGB,GL_VARIABLE_A_NV,GL_SPARE0_NV,GL_UNSIGNED_IDENTITY_NV,GL_RGB,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glFinalCombinerInputNV(GL_RGB,GL_VARIABLE_B_NV,GL_DISCARD_NV,GL_UNSIGNED_IDENTITY_NV,GL_RGB,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glFinalCombinerInputNV(GL_ALPHA,GL_VARIABLE_D_NV,GL_SPARE0_NV,GL_UNSIGNED_IDENTITY_NV,GL_ALPHA,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glFinalCombinerInputNV(GL_ALPHA,GL_VARIABLE_E_NV,GL_DISCARD_NV,GL_UNSIGNED_IDENTITY_NV,GL_ALPHA,GL_BIAS_BY_X_NV,GL_SCALE_BY_X_NV);
  glEnable(GL_REGISTER_COMBINERS_NV);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- j: ADD simple env
  resetCommon(); regionBase(9,cx,cy,w,h);
  glColor4f(0.5f,0.6f,0.7f,0.5f);
  bindUnit(0,g_solid300,GL_ADD);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- k: COMBINE INTERPOLATE (src2=CONSTANT alpha .25 factor)
  resetCommon(); regionBase(10,cx,cy,w,h);
  glColor4f(0.2f,0.3f,0.8f,1.f);
  glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,g_solid750); glEnable(GL_TEXTURE_2D);
  { float ec[4]={0,0,0,0.25f}; glTexEnvfv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_COLOR,ec); }
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_COMBINE);
  glTexEnvi(GL_TEXTURE_ENV,GL_COMBINE_RGB,GL_INTERPOLATE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE0_RGB,GL_PREVIOUS);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE1_RGB,GL_TEXTURE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE2_RGB,GL_CONSTANT);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND0_RGB,GL_SRC_COLOR);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND1_RGB,GL_SRC_COLOR);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND2_RGB,GL_SRC_ALPHA);
  glTexEnvi(GL_TEXTURE_ENV,GL_COMBINE_ALPHA,GL_MODULATE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE0_ALPHA,GL_PREVIOUS);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE1_ALPHA,GL_TEXTURE);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND0_ALPHA,GL_SRC_ALPHA);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND1_ALPHA,GL_SRC_ALPHA);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  // ---- l: COMBINE DOT3_RGB (tex vs constant)
  resetCommon(); regionBase(11,cx,cy,w,h);
  glColor4f(1,1,1,1);
  glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,g_solid750); glEnable(GL_TEXTURE_2D);
  { float ec[4]={0.6f,0.5f,0.4f,1.f}; glTexEnvfv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_COLOR,ec); }
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_COMBINE);
  glTexEnvi(GL_TEXTURE_ENV,GL_COMBINE_RGB,GL_DOT3_RGB);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE0_RGB,GL_TEXTURE);
  glTexEnvi(GL_TEXTURE_ENV,GL_SOURCE1_RGB,GL_CONSTANT);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND0_RGB,GL_SRC_COLOR);
  glTexEnvi(GL_TEXTURE_ENV,GL_OPERAND1_RGB,GL_SRC_COLOR);
  drawQuad(kQuadPos,kQuadUV,true,false);
  glPopMatrix();

  glwEndFrame();
  static int fn=0; fn++;
  if (fn%120==1) { char b[256];
    snprintf(b,sizeof b,"ready t2 regions done pipelines=%d uncaptured=%d glErr=0x%x",
             glwPipelineCount(), glwUncapturedErrorCount(), (unsigned)glGetError());
    setStatus(b); }
}

int main() {
  glwSetStatusCallback([](const char* m){ setStatus(m); });
  if (!glwInit("#canvas")) { setStatus("glwInit failed"); return 1; }
  emscripten_set_main_loop(frame,0,1);
  return 0;
}
