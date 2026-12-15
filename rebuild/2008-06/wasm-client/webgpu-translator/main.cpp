// main.cpp — T1 gate scene. Drives ONLY the translator (glwgpu.h) API in an
// Ogre-1.4.5-GL-RS-like pattern: set matrices/lights/material, bind texture,
// bind VBO, glDrawElements; then an alpha-tested blended client-array quad;
// then a polygon-offset decal quad. No direct Dawn calls here.
#include "glwgpu.h"
#include <emscripten.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>

EM_JS(void, setStatus, (const char* msg), {
  const t = UTF8ToString(msg);
  console.log('[t1] ' + t);
  const el = document.getElementById('status');
  if (el) el.textContent = t;
});
EM_JS(void, canvasSize, (uint32_t* w, uint32_t* h), {
  const c = document.getElementById('canvas');
  const dpr = Math.min(window.devicePixelRatio || 1, 2);
  const W = Math.max(1, Math.round((c.clientWidth||c.width||960)*dpr));
  const H = Math.max(1, Math.round((c.clientHeight||c.height||640)*dpr));
  if (c.width!==W||c.height!==H){c.width=W;c.height=H;}
  HEAPU32[w>>2]=W; HEAPU32[h>>2]=H;
});

// interleaved box vertex: pos3 normal3 color4 uv2 (stride 48B)
struct V { float p[3], n[3], c[4], uv[2]; };
static std::vector<V> g_boxVerts;
static std::vector<uint32_t> g_boxIdx;
static GLuint g_texBox=0, g_texAlpha=0, g_texDecal=0, g_vbBox=0, g_ibBox=0;
static bool g_setup=false;
static int g_frameNo=0;

static void addFace(float n[3], float tint[4], float corners[4][3]) {
  static const float uvs[4][2] = {{0,0},{1,0},{1,1},{0,1}};
  uint32_t base = (uint32_t)g_boxVerts.size();
  for (int i=0;i<4;i++) { V v{}; memcpy(v.p,corners[i],12); memcpy(v.n,n,12);
    memcpy(v.c,tint,16); memcpy(v.uv,uvs[i],8); g_boxVerts.push_back(v); }
  g_boxIdx.push_back(base+0); g_boxIdx.push_back(base+1); g_boxIdx.push_back(base+2);
  g_boxIdx.push_back(base+0); g_boxIdx.push_back(base+2); g_boxIdx.push_back(base+3);
}

static GLuint makeTex(int w,int h,int variant) {
  std::vector<uint8_t> px((size_t)w*h*4);
  for (int y=0;y<h;y++) for (int x=0;x<w;x++) {
    uint8_t* p=&px[((size_t)y*w+x)*4];
    if (variant==0) { // box: cream/orange checker + red stripes (NPOT 96x80)
      bool chk=((x/8)+(y/8))%2==0; bool st=(y%16)<3;
      if (st){p[0]=255;p[1]=64;p[2]=64;} else if(chk){p[0]=245;p[1]=240;p[2]=225;}
      else {p[0]=200;p[1]=90;p[2]=40;} p[3]=255;
    } else if (variant==1) { // alpha: magenta/teal cells, alpha holes + semi border (NPOT 64x48)
      int cx=x/8, cy=y/8; bool cell=(cx+cy)%2==0; bool edge=(x%8<2||y%8<2);
      if (cell){ p[0]=255;p[1]=0;p[2]=180;p[3]=0; }            // cutout holes
      else if (edge){ p[0]=0;p[1]=230;p[2]=210;p[3]=140; }     // semi => blend visible
      else { p[0]=0;p[1]=220;p[2]=200;p[3]=255; }
    } else { // decal: red border, yellow field, green core (32x32)
      bool border=(x<3||y<3||x>=w-3||y>=h-3);
      bool core=(x>=12&&x<20&&y>=12&&y<20);
      if(border){p[0]=255;p[1]=30;p[2]=30;} else if(core){p[0]=30;p[1]=255;p[2]=60;}
      else {p[0]=255;p[1]=220;p[2]=40;} p[3]=255;
    }
  }
  GLuint id=0; glGenTextures(1,&id); glBindTexture(GL_TEXTURE_2D,id);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,
                  variant==0?GL_LINEAR_MIPMAP_LINEAR:GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
  if (variant==0) glGenerateMipmap(GL_TEXTURE_2D);
  return id;
}

static void setupScene() {
  const float s=0.62f;
  { float n[3]={1,0,0},t[4]={1,.72f,.68f,1}; float c[4][3]={{s,-s,s},{s,-s,-s},{s,s,-s},{s,s,s}}; addFace(n,t,c); }
  { float n[3]={-1,0,0},t[4]={.68f,.95f,1,1}; float c[4][3]={{-s,-s,-s},{-s,-s,s},{-s,s,s},{-s,s,-s}}; addFace(n,t,c); }
  { float n[3]={0,1,0},t[4]={.78f,1,.78f,1}; float c[4][3]={{-s,s,s},{s,s,s},{s,s,-s},{-s,s,-s}}; addFace(n,t,c); }
  { float n[3]={0,-1,0},t[4]={1,.9f,.6f,1}; float c[4][3]={{-s,-s,-s},{s,-s,-s},{s,-s,s},{-s,-s,s}}; addFace(n,t,c); }
  { float n[3]={0,0,1},t[4]={1,1,1,1}; float c[4][3]={{-s,-s,s},{s,-s,s},{s,s,s},{-s,s,s}}; addFace(n,t,c); }
  { float n[3]={0,0,-1},t[4]={.95f,.72f,1,1}; float c[4][3]={{s,-s,-s},{-s,-s,-s},{-s,s,-s},{s,s,-s}}; addFace(n,t,c); }

  g_texBox = makeTex(96,80,0);   // NPOT + mips
  g_texAlpha = makeTex(64,48,1); // NPOT alpha cutout
  g_texDecal = makeTex(32,32,2);

  glGenBuffers(1,&g_vbBox); glBindBuffer(GL_ARRAY_BUFFER,g_vbBox);
  glBufferData(GL_ARRAY_BUFFER,(GLsizeiptr)(g_boxVerts.size()*sizeof(V)),g_boxVerts.data(),GL_STATIC_DRAW);
  glGenBuffers(1,&g_ibBox); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,g_ibBox);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,(GLsizeiptr)(g_boxIdx.size()*4),g_boxIdx.data(),GL_STATIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER,0); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  g_setup=true;
  setStatus("ready: scene setup done (NPOT tex + VBO box)");
}

// client-array quad data (separate arrays, stride 0)
static const float kQuadPos[6][3] = {
  {-0.45f,-0.35f,0},{0.45f,-0.35f,0},{0.45f,0.35f,0},
  {-0.45f,-0.35f,0},{0.45f,0.35f,0},{-0.45f,0.35f,0}};
static const float kQuadUV[6][2] = {{0,0},{1,0},{1,1},{0,0},{1,1},{0,1}};
static const float kDecalPos[6][3] = {
  {-0.25f,-0.25f,0},{0.25f,-0.25f,0},{0.25f,0.25f,0},
  {-0.25f,-0.25f,0},{0.25f,0.25f,0},{-0.25f,0.25f,0}};

static void frame() {
  if (!glwBeginFrame()) return;
  if (!g_setup) { setupScene(); }
  uint32_t W=960,H=640; canvasSize(&W,&H);
  g_frameNo++;
  double t = emscripten_get_now()/1000.0;

  glViewport(0,0,(GLint)W,(GLint)H);
  glClearColor(0.07f,0.09f,0.16f,1.f); glClearDepth(1.f);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS); glDepthMask(GL_TRUE);
  glEnable(GL_CULL_FACE); glCullFace(GL_BACK); glFrontFace(GL_CCW);
  glDisable(GL_BLEND); glDisable(GL_ALPHA_TEST); glDisable(GL_POLYGON_OFFSET_FILL);
  glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);

  float aspect=(float)W/(float)H; float tn=0.04663f; // tan(25deg)*near(0.1)
  glMatrixMode(GL_PROJECTION); glLoadIdentity();
  glFrustum(-aspect*tn,aspect*tn,-tn,tn,0.1f,100.f);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  glTranslatef(0,0,-4.4f);
  glRotatef(28.f+(float)(sin(t*0.25)*4.0),0,1,0);
  glRotatef(16.f,1,0,0);

  // ---- draw 1: Ogre-pattern lit textured VBO box (MODULATE, LIGHT0)
  glEnable(GL_LIGHTING); glEnable(GL_LIGHT0);
  glShadeModel(GL_SMOOTH);
  { float p[4]={2.5f,3.f,4.f,1.f}; glLightfv(GL_LIGHT0,GL_POSITION,p);
    float d[4]={0.95f,0.95f,0.95f,1.f}; glLightfv(GL_LIGHT0,GL_DIFFUSE,d);
    float a[4]={0.25f,0.25f,0.25f,1.f}; glLightfv(GL_LIGHT0,GL_AMBIENT,a);
    float sp[4]={0.8f,0.8f,0.8f,1.f}; glLightfv(GL_LIGHT0,GL_SPECULAR,sp); }
  { float ga[4]={0.3f,0.3f,0.3f,1.f}; glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ga); }
  { float ma[4]={0.35f,0.35f,0.35f,1.f}; glMaterialfv(GL_FRONT,GL_AMBIENT,ma);
    float md[4]={1,1,1,1}; glMaterialfv(GL_FRONT,GL_DIFFUSE,md);
    float ms[4]={0.6f,0.6f,0.6f,1.f}; glMaterialfv(GL_FRONT,GL_SPECULAR,ms);
    glMaterialf(GL_FRONT,GL_SHININESS,24.f);
    float me[4]={0.03f,0.02f,0.02f,1.f}; glMaterialfv(GL_FRONT,GL_EMISSION,me); }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D,g_texBox);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
  glEnable(GL_TEXTURE_2D);
  glBindBuffer(GL_ARRAY_BUFFER,g_vbBox);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,g_ibBox);
  glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_NORMAL_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY); glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glVertexPointer(3,GL_FLOAT,sizeof(V),(const GLvoid*)0);
  glNormalPointer(GL_FLOAT,sizeof(V),(const GLvoid*)12);
  glColorPointer(4,GL_FLOAT,sizeof(V),(const GLvoid*)24);
  glTexCoordPointer(2,GL_FLOAT,sizeof(V),(const GLvoid*)40);
  glDrawElements(GL_TRIANGLES,(GLsizei)g_boxIdx.size(),GL_UNSIGNED_INT,0);

  // ---- draw 2: alpha-tested blended quad, CLIENT arrays, in front-right
  glPushMatrix();
  glTranslatef(0.38f,-0.52f,0.98f); // overlaps box front-right so blend is over the box
  glDisable(GL_LIGHTING);
  glBindTexture(GL_TEXTURE_2D,g_texAlpha);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
  glEnable(GL_TEXTURE_2D);
  glColor4f(1,1,1,1);
  glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER,0.4f);
  glBindBuffer(GL_ARRAY_BUFFER,0); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY);
  glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glVertexPointer(3,GL_FLOAT,0,kQuadPos);
  glTexCoordPointer(2,GL_FLOAT,0,kQuadUV);
  glDrawArrays(GL_TRIANGLES,0,6);
  glDisable(GL_BLEND); glDisable(GL_ALPHA_TEST);
  glPopMatrix();

  // ---- draw 3: polygon-offset decal on the box front face (+Z local)
  glPushMatrix();
  glTranslatef(-0.16f,0.14f,0.625f);
  glBindTexture(GL_TEXTURE_2D,g_texDecal);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
  glEnable(GL_TEXTURE_2D);
  glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(-2.f,-2.f);
  glVertexPointer(3,GL_FLOAT,0,kDecalPos);
  glTexCoordPointer(2,GL_FLOAT,0,kQuadUV);
  glDrawArrays(GL_TRIANGLES,0,6);
  glDisable(GL_POLYGON_OFFSET_FILL);
  glPopMatrix();

  glwEndFrame();
  if (g_frameNo%90==1) {
    char b[256]; snprintf(b,sizeof b,"ready rendering frame=%d uncaptured=%d glErr=0x%x",
                          g_frameNo, glwUncapturedErrorCount(), (unsigned)glGetError());
    setStatus(b);
  }
}

int main() {
  glwSetStatusCallback([](const char* m){ setStatus(m); });
  if (!glwInit("#canvas")) { setStatus("glwInit failed"); return 1; }
  emscripten_set_main_loop(frame,0,1);
  return 0;
}
