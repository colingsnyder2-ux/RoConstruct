// t3main.cpp — T3 gate: framebuffer objects, stencil shadow volumes, synchronous
// glReadPixels. All scene rendering goes into ONE canvas-sized FBO (960x640);
// the FBO is displayed to the screen once at the end of the frame. Rationale:
// glReadPixels must submit mid-frame, and a swap-chain texture cannot be used by
// a second submit after the first (probed: "Destroyed texture ... used in a
// submit"), and this platform's surface does not expose CopySrc. Reading the FBO
// keeps readback correct and leaves the surface to a single submit per frame.
//
// In-harness assertions (printed to the console):
//   1. FBO round-trip: a box rendered into a 380x260 FBO, displayed 1:1 with a
//      NEAREST quad, compared against the same box drawn directly: max diff 0.
//   2. Known-colour readback: solid (0.2,0.4,0.6) reads back exactly (51,102,153).
//   3. Stencil shadow volume (Ogre modulative z-pass structure): sampled ground
//      pixels compared against an analytic ray/box shadow test.
#include "glwgpu.h"
#include <emscripten.h>
#include <algorithm>
#include <cstdlib>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>

EM_JS(void, setStatus, (const char* msg), {
  const t = UTF8ToString(msg); console.log('[t3] ' + t);
  const el = document.getElementById('status'); if (el) el.textContent = t;
});

static const int W = 960, H = 640;
// Layout (GL coords, y up) inside the canvas-sized FBO:
//   A/B region:   y 340..600, x 40..420 (direct) and 540..920 (FBO round-trip)
//   solid band:   y 310..330, x 40..420
//   shadow strip: y 40..300,  x 40..920
static const int kRegW = 380, kRegH = 260;
static const int kRegAY = 340, kRegAX = 40, kRegBX = 540;
static const int kSolidY = 310, kSolidH = 20;
static const int kShY = 40, kShX = 40, kShW = 880, kShH = 260;

// ---------------------------------------------------------------- matrices (GL column-major)
struct M4 { float m[16]; };
static M4 mul(const M4& a, const M4& b) {
  M4 r{};
  for (int c = 0; c < 4; c++) for (int row = 0; row < 4; row++) {
    float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + row] * b.m[c * 4 + k];
    r.m[c * 4 + row] = s;
  }
  return r;
}
static void xform(const M4& m, const float p[3], float out[4]) {
  for (int r = 0; r < 4; r++) out[r] = m.m[0 * 4 + r] * p[0] + m.m[1 * 4 + r] * p[1] + m.m[2 * 4 + r] * p[2] + m.m[3 * 4 + r];
}
static M4 g_proj{}, g_mv{};

// ---------------------------------------------------------------- textures / FBOs
static GLuint g_checker = 0, g_smallTex = 0, g_bigTex = 0;
static GLuint g_smallFbo = 0, g_smallDepthRb = 0, g_bigFbo = 0, g_bigDepthRb = 0;
static bool g_setup = false;

static std::vector<uint8_t> checkerPx(int w, int h, int cell, const uint8_t c1[4], const uint8_t c2[4]) {
  std::vector<uint8_t> px((size_t)w * h * 4);
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
    uint8_t* p = &px[((size_t)y * w + x) * 4];
    memcpy(p, (((x / cell) + (y / cell)) % 2 == 0) ? c1 : c2, 4);
  }
  return px;
}
static GLuint makeTex(int w, int h, const uint8_t* px, GLenum wrap, GLenum mag, GLenum minf) {
  GLuint id = 0; glGenTextures(1, &id); glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minf);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
  return id;
}
static GLuint makeFbo(GLuint colorTex, GLuint* depthRb, int w, int h) {
  GLuint fbo = 0;
  glGenFramebuffers(1, &fbo);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTex, 0);
  glGenRenderbuffers(1, depthRb);
  glBindRenderbuffer(GL_RENDERBUFFER, *depthRb);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, *depthRb);
  GLenum st = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  char b[160];
  snprintf(b, sizeof b, "t3 setup: fbo %dx%d status=0x%x (complete=0x%x)", w, h, (unsigned)st, (unsigned)GL_FRAMEBUFFER_COMPLETE);
  setStatus(b);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  return fbo;
}

// ---------------------------------------------------------------- geometry
static void drawColoredBox(float hx, float hy, float hz) {
  struct CF { float n[3], c[4][3]; };
  CF faces[6] = {
    {{1, 0, 0}, {{hx, -hy, hz}, {hx, -hy, -hz}, {hx, hy, -hz}, {hx, hy, hz}}},
    {{-1, 0, 0}, {{-hx, -hy, -hz}, {-hx, -hy, hz}, {-hx, hy, hz}, {-hx, hy, -hz}}},
    {{0, 1, 0}, {{-hx, hy, hz}, {hx, hy, hz}, {hx, hy, -hz}, {-hx, hy, -hz}}},
    {{0, -1, 0}, {{-hx, -hy, -hz}, {hx, -hy, -hz}, {hx, -hy, hz}, {-hx, -hy, hz}}},
    {{0, 0, 1}, {{-hx, -hy, hz}, {hx, -hy, hz}, {hx, hy, hz}, {-hx, hy, hz}}},
    {{0, 0, -1}, {{hx, -hy, -hz}, {-hx, -hy, -hz}, {-hx, hy, -hz}, {hx, hy, -hz}}}};
  static float vp[24][3], vn[24][3]; static uint32_t vi[36]; static bool bb = false;
  if (!bb) {
    int t = 0;
    for (int f = 0; f < 6; f++) {
      for (int i = 0; i < 4; i++) { memcpy(vp[f * 4 + i], faces[f].c[i], 12); memcpy(vn[f * 4 + i], faces[f].n, 12); }
      uint32_t b = f * 4; vi[t++] = b; vi[t++] = b + 1; vi[t++] = b + 2; vi[t++] = b; vi[t++] = b + 2; vi[t++] = b + 3;
    }
    bb = true;
  }
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, vp);
  glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT, 0, vn);
  glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, vi);
}

static void drawTexturedBox(float hx, float hy, float hz) {
  struct FC { float c[4][3]; float uv[4][2]; };
  FC faces[6] = {
    {{{hx, -hy, hz}, {hx, -hy, -hz}, {hx, hy, -hz}, {hx, hy, hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}},
    {{{-hx, -hy, -hz}, {-hx, -hy, hz}, {-hx, hy, hz}, {-hx, hy, -hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}},
    {{{-hx, hy, hz}, {hx, hy, hz}, {hx, hy, -hz}, {-hx, hy, -hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}},
    {{{-hx, -hy, -hz}, {hx, -hy, -hz}, {hx, -hy, hz}, {-hx, -hy, hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}},
    {{{-hx, -hy, hz}, {hx, -hy, hz}, {hx, hy, hz}, {-hx, hy, hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}},
    {{{hx, -hy, -hz}, {-hx, -hy, -hz}, {-hx, hy, -hz}, {hx, hy, -hz}}, {{0, 0}, {1, 0}, {1, 1}, {0, 1}}}};
  static float vp[24][3], vt[24][2]; static uint32_t vi[36]; static bool bb = false;
  if (!bb) {
    int t = 0;
    for (int f = 0; f < 6; f++) {
      for (int i = 0; i < 4; i++) { memcpy(vp[f * 4 + i], faces[f].c[i], 12); memcpy(vt[f * 4 + i], faces[f].uv[i], 8); }
      uint32_t b = f * 4; vi[t++] = b; vi[t++] = b + 1; vi[t++] = b + 2; vi[t++] = b; vi[t++] = b + 2; vi[t++] = b + 3;
    }
    bb = true;
  }
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, vp);
  glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2, GL_FLOAT, 0, vt);
  glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, vi);
}

static void drawGroundQuad(float half) {
  float vp[6][3] = {{-half, 0, -half}, {half, 0, -half}, {half, 0, half}, {-half, 0, -half}, {half, 0, half}, {-half, 0, half}};
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, vp);
  glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDrawArrays(GL_TRIANGLES, 0, 6);
}
static void drawScreenQuad(int w, int h, bool flipV) {
  float v0 = flipV ? 1.f : 0.f, v1 = flipV ? 0.f : 1.f;
  float pos[6][3] = {{0, 0, 0}, {(float)w, 0, 0}, {(float)w, (float)h, 0}, {0, 0, 0}, {(float)w, (float)h, 0}, {0, (float)h, 0}};
  float uv[6][2] = {{0, v0}, {1, v0}, {1, v1}, {0, v0}, {1, v1}, {0, v1}};
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, pos);
  glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2, GL_FLOAT, 0, uv);
  glDrawArrays(GL_TRIANGLES, 0, 6);
}

// ---------------------------------------------------------------- setup
static void setup() {
  uint8_t cream[4] = {245, 240, 225, 255}, orange[4] = {200, 90, 40, 255};
  auto px = checkerPx(64, 64, 8, cream, orange);
  g_checker = makeTex(64, 64, px.data(), GL_REPEAT, GL_LINEAR, GL_LINEAR_MIPMAP_LINEAR);
  glBindTexture(GL_TEXTURE_2D, g_checker); glGenerateMipmap(GL_TEXTURE_2D);
  std::vector<uint8_t> zeros((size_t)W * H * 4, 0);
  g_bigTex = makeTex(W, H, zeros.data(), GL_CLAMP_TO_EDGE, GL_NEAREST, GL_NEAREST);
  zeros.assign((size_t)kRegW * kRegH * 4, 0);
  g_smallTex = makeTex(kRegW, kRegH, zeros.data(), GL_CLAMP_TO_EDGE, GL_NEAREST, GL_NEAREST);
  g_smallFbo = makeFbo(g_smallTex, &g_smallDepthRb, kRegW, kRegH);
  g_bigFbo = makeFbo(g_bigTex, &g_bigDepthRb, W, H);
  g_setup = true;
}

// ---------------------------------------------------------------- shadow volume (box, directional light)
static const float kBoxC[3] = {0.f, 0.6f, 0.f};
static const float kBoxH = 0.7f;
static float g_L[3]; // normalized light TRAVEL direction (downwards)

static void boxCorners(float out[8][3]) {
  int i = 0;
  for (int x = -1; x <= 1; x += 2) for (int y = -1; y <= 1; y += 2) for (int z = -1; z <= 1; z += 2) {
    out[i][0] = kBoxC[0] + x * kBoxH; out[i][1] = kBoxC[1] + y * kBoxH; out[i][2] = kBoxC[2] + z * kBoxH; i++;
  }
}
static void buildShadowVolume(std::vector<float>& tris) {
  float c[8][3]; boxCorners(c);
  // corner index i = (x<0?0:1)*4 + (y<0?0:1)*2 + (z<0?0:1)
  struct Face { int v[4]; float n[3]; };
  Face faces[6] = {
    {{0, 1, 3, 2}, {}}, {{4, 5, 7, 6}, {}}, {{2, 3, 7, 6}, {}},
    {{0, 1, 5, 4}, {}}, {{0, 2, 6, 4}, {}}, {{1, 3, 7, 5}, {}}};
  // Derive each face normal geometrically (and orient it outward) instead of
  // hardcoding it: a wrong normal silently corrupts the silhouette.
  for (int f = 0; f < 6; f++) {
    const float* p0 = c[faces[f].v[0]]; const float* p1 = c[faces[f].v[1]]; const float* p2 = c[faces[f].v[2]];
    float a[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
    float b[3] = {p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]};
    float n[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
    float m[3] = {(p0[0] + p1[0] + p2[0]) / 3 - kBoxC[0], (p0[1] + p1[1] + p2[1]) / 3 - kBoxC[1], (p0[2] + p1[2] + p2[2]) / 3 - kBoxC[2]};
    if (n[0] * m[0] + n[1] * m[1] + n[2] * m[2] < 0) for (int i = 0; i < 3; i++) n[i] = -n[i];
    memcpy(faces[f].n, n, sizeof n);
  }
  struct Edge { int a, b; int f0 = -1, f1 = -1; };
  std::vector<Edge> edges;
  for (int f = 0; f < 6; f++) for (int e = 0; e < 4; e++) {
    int a = faces[f].v[e], b = faces[f].v[(e + 1) % 4];
    int lo = std::min(a, b), hi = std::max(a, b);
    int found = -1;
    for (size_t k = 0; k < edges.size(); k++) if (edges[k].a == lo && edges[k].b == hi) { found = (int)k; break; }
    if (found < 0) { Edge ne; ne.a = lo; ne.b = hi; ne.f0 = f; edges.push_back(ne); }
    else edges[found].f1 = f;
  }
  float lit[6];
  for (int f = 0; f < 6; f++) lit[f] = (faces[f].n[0] * g_L[0] + faces[f].n[1] * g_L[1] + faces[f].n[2] * g_L[2]) > 0.f ? 0.f : 1.f;
  const float EXT = 30.f;
  for (auto& e : edges) {
    if (e.f1 < 0 || lit[e.f0] == lit[e.f1]) continue;
    const float* p0 = c[e.a]; const float* p1 = c[e.b];
    float q0[3] = {p0[0] + g_L[0] * EXT, p0[1] + g_L[1] * EXT, p0[2] + g_L[2] * EXT};
    float q1[3] = {p1[0] + g_L[0] * EXT, p1[1] + g_L[1] * EXT, p1[2] + g_L[2] * EXT};
    float u[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
    float w[3] = {q0[0] - p0[0], q0[1] - p0[1], q0[2] - p0[2]};
    float n[3] = {u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]};
    float mid[3] = {(p0[0] + p1[0]) / 2 - kBoxC[0], (p0[1] + p1[1]) / 2 - kBoxC[1], (p0[2] + p1[2]) / 2 - kBoxC[2]};
    bool outward = (n[0] * mid[0] + n[1] * mid[1] + n[2] * mid[2]) > 0;
    auto push = [&](const float* v) { tris.push_back(v[0]); tris.push_back(v[1]); tris.push_back(v[2]); };
    if (outward) { push(p0); push(p1); push(q1); push(p0); push(q1); push(q0); }
    else { push(p0); push(q1); push(p1); push(p0); push(q0); push(q1); }
  }
}
static void drawShadowVolume() {
  std::vector<float> tris; buildShadowVolume(tris);
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, tris.data());
  glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(tris.size() / 3));
}

static bool pointInShadow(float x, float z) {
  float o[3] = {x, -1.f, z};
  float d[3] = {-g_L[0], -g_L[1], -g_L[2]}; // toward the light
  float tmin = -1e30f, tmax = 1e30f;
  for (int a = 0; a < 3; a++) {
    float lo = kBoxC[a] - kBoxH, hi = kBoxC[a] + kBoxH;
    if (fabsf(d[a]) < 1e-6f) { if (o[a] < lo || o[a] > hi) return false; continue; }
    float t1 = (lo - o[a]) / d[a], t2 = (hi - o[a]) / d[a];
    if (t1 > t2) { float tmp = t1; t1 = t2; t2 = tmp; }
    if (t1 > tmin) tmin = t1;
    if (t2 < tmax) tmax = t2;
    if (tmin > tmax) return false;
  }
  return tmax > std::max(tmin, 0.f);
}

// ---------------------------------------------------------------- frame
static bool g_asserted = false;
static void frame() {
  if (!glwBeginFrame()) return;
  if (!g_setup) setup();
  // ---- render the whole gate into the canvas-sized FBO
  glBindFramebuffer(GL_FRAMEBUFFER, g_bigFbo);
  glViewport(0, 0, W, H);
  glClearColor(0.07f, 0.09f, 0.16f, 1.f); glClearDepth(1.f); glClearStencil(0);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LESS); glDepthMask(GL_TRUE);
  glDisable(GL_CULL_FACE); glDisable(GL_BLEND); glDisable(GL_ALPHA_TEST);
  glDisable(GL_LIGHTING); glDisable(GL_STENCIL_TEST);
  glColorMask(1, 1, 1, 1);

  float aspect = (float)kRegW / (float)kRegH, tn = tanf(25.f * 3.14159265f / 180.f);
  static std::vector<uint8_t> fboPix((size_t)kRegW * kRegH * 4), leftPix((size_t)kRegW * kRegH * 4), rightPix((size_t)kRegW * kRegH * 4);

  // ---- 1. FBO round-trip -------------------------------------------------
  glBindFramebuffer(GL_FRAMEBUFFER, g_smallFbo);
  glViewport(0, 0, kRegW, kRegH);
  // same clear colour as the big FBO so the round-trip compare is exact
  glClearColor(0.07f, 0.09f, 0.16f, 1.f); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_PROJECTION); glLoadIdentity(); glFrustum(-aspect * tn, aspect * tn, -tn, tn, 0.1f, 100.f);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(0, 0, -4.f); glRotatef(25.f, 1, 0, 0); glRotatef(30.f, 0, 1, 0);
  glBindTexture(GL_TEXTURE_2D, g_checker); glEnable(GL_TEXTURE_2D);
  glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
  glColor4f(0.8f, 0.9f, 1.f, 1.f);
  drawTexturedBox(1.f, 1.f, 1.f);
  if (!g_asserted) glReadPixels(0, 0, kRegW, kRegH, GL_RGBA, GL_UNSIGNED_BYTE, fboPix.data());

  glBindFramebuffer(GL_FRAMEBUFFER, g_bigFbo);
  // direct on-screen (left)
  glViewport(kRegAX, kRegAY, kRegW, kRegH);
  glMatrixMode(GL_PROJECTION); glLoadIdentity(); glFrustum(-aspect * tn, aspect * tn, -tn, tn, 0.1f, 100.f);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(0, 0, -4.f); glRotatef(25.f, 1, 0, 0); glRotatef(30.f, 0, 1, 0);
  drawTexturedBox(1.f, 1.f, 1.f);
  if (!g_asserted) glReadPixels(kRegAX, kRegAY, kRegW, kRegH, GL_RGBA, GL_UNSIGNED_BYTE, leftPix.data());
  // the small FBO displayed 1:1 (right)
  glViewport(kRegBX, kRegAY, kRegW, kRegH);
  glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, kRegW, 0, kRegH, -1, 1);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  glDisable(GL_DEPTH_TEST);
  glBindTexture(GL_TEXTURE_2D, g_smallTex); glEnable(GL_TEXTURE_2D);
  glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
  glColor4f(1, 1, 1, 1);
  drawScreenQuad(kRegW, kRegH, true);
  if (!g_asserted) glReadPixels(kRegBX, kRegAY, kRegW, kRegH, GL_RGBA, GL_UNSIGNED_BYTE, rightPix.data());
  glEnable(GL_DEPTH_TEST);

  // ---- 2. known-colour readback ----------------------------------------
  glViewport(kRegAX, kSolidY, kRegW, kSolidH);
  glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1, 1, -1, 1, -1, 1);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  glDisable(GL_DEPTH_TEST); glDisable(GL_TEXTURE_2D);
  glColor4f(0.2f, 0.4f, 0.6f, 1.f);
  {
    float vp[6][3] = {{-1, -1, 0}, {1, -1, 0}, {1, 1, 0}, {-1, -1, 0}, {1, 1, 0}, {-1, 1, 0}};
    glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3, GL_FLOAT, 0, vp);
    glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_COLOR_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDrawArrays(GL_TRIANGLES, 0, 6);
  }
  uint8_t solidPix[4] = {0, 0, 0, 0};
  if (!g_asserted) glReadPixels(kRegAX + kRegW / 2, kSolidY + kSolidH / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, solidPix);
  glEnable(GL_DEPTH_TEST);

  // ---- 3. stencil shadow volume -----------------------------------------
  glViewport(kShX, kShY, kShW, kShH);
  float shAspect = (float)kShW / (float)kShH;
  glMatrixMode(GL_PROJECTION); glLoadIdentity();
  glFrustum(-shAspect * tn, shAspect * tn, -tn, tn, 0.5f, 100.f);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  {
    float eye[3] = {0, 4, 9}, ctr[3] = {0, 0, 0}, up[3] = {0, 1, 0};
    float f[3] = {ctr[0] - eye[0], ctr[1] - eye[1], ctr[2] - eye[2]};
    float fl = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]); for (int i = 0; i < 3; i++) f[i] /= fl;
    float s[3] = {f[1] * up[2] - f[2] * up[1], f[2] * up[0] - f[0] * up[2], f[0] * up[1] - f[1] * up[0]};
    float sl = sqrtf(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]); for (int i = 0; i < 3; i++) s[i] /= sl;
    float u[3] = {s[1] * f[2] - s[2] * f[1], s[2] * f[0] - s[0] * f[2], s[0] * f[1] - s[1] * f[0]};
    M4 mv{}; mv.m[0] = s[0]; mv.m[1] = u[0]; mv.m[2] = -f[0]; mv.m[3] = 0;
    mv.m[4] = s[1]; mv.m[5] = u[1]; mv.m[6] = -f[1]; mv.m[7] = 0;
    mv.m[8] = s[2]; mv.m[9] = u[2]; mv.m[10] = -f[2]; mv.m[11] = 0;
    mv.m[12] = -(s[0] * eye[0] + s[1] * eye[1] + s[2] * eye[2]);
    mv.m[13] = -(u[0] * eye[0] + u[1] * eye[1] + u[2] * eye[2]);
    mv.m[14] = f[0] * eye[0] + f[1] * eye[1] + f[2] * eye[2]; mv.m[15] = 1;
    glLoadMatrixf(mv.m);
    g_mv = mv;
    M4 pr{};
    float n = 0.5f, ff = 100.f, l = -shAspect * tn, r = shAspect * tn, b = -tn, t = tn;
    pr.m[0] = 2 * n / (r - l); pr.m[5] = 2 * n / (t - b);
    pr.m[8] = (r + l) / (r - l); pr.m[9] = (t + b) / (t - b);
    pr.m[10] = -(ff + n) / (ff - n); pr.m[11] = -1;
    pr.m[14] = -2 * ff * n / (ff - n);
    g_proj = pr;
  }
  {
    // Extrude AWAY from the camera (z=+9): z-pass stencil counting is only
    // valid while the camera is outside the shadow volume.
    float L[3] = {-0.35f, -1.f, -0.25f}; float ll = sqrtf(L[0] * L[0] + L[1] * L[1] + L[2] * L[2]);
    for (int i = 0; i < 3; i++) g_L[i] = L[i] / ll;
  }
  glTranslatef(0, -1.f, 0);
  glColor4f(0.f, 0.6f, 0.f, 1.f);
  drawGroundQuad(20.f);
  glTranslatef(0, 1.f, 0);
  glColor4f(0.9f, 0.75f, 0.2f, 1.f);
  glPushMatrix(); glTranslatef(kBoxC[0], kBoxC[1], kBoxC[2]); drawColoredBox(kBoxH, kBoxH, kBoxH); glPopMatrix();

  glEnable(GL_STENCIL_TEST);
  glColorMask(0, 0, 0, 0); glDepthMask(GL_FALSE);
  glStencilFunc(GL_ALWAYS, 0, 0xFF);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glStencilOp(GL_KEEP, GL_KEEP, GL_INCR);
  drawShadowVolume();
  glCullFace(GL_FRONT);
  glStencilOp(GL_KEEP, GL_KEEP, GL_DECR);
  drawShadowVolume();
  glDisable(GL_CULL_FACE);
  glColorMask(1, 1, 1, 1);
  glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glStencilFunc(GL_NOTEQUAL, 0, 0xFF); glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
  glDepthFunc(GL_LEQUAL);
  glColor4f(0, 0, 0, 0.5f);
  glTranslatef(0, -1.f, 0); drawGroundQuad(20.f); glTranslatef(0, 1.f, 0);
  glDisable(GL_BLEND); glDisable(GL_STENCIL_TEST);
  glDepthFunc(GL_LESS); glDepthMask(GL_TRUE);

  if (!g_asserted) {
    g_asserted = true;
    int mismFbo = 0, mismLeft = 0, maxFbo = 0, maxLeft = 0;
    for (size_t i = 0; i < fboPix.size(); i++) {
      int df = abs((int)fboPix[i] - (int)rightPix[i]); if (df) { mismFbo++; if (df > maxFbo) maxFbo = df; }
      int dl = abs((int)leftPix[i] - (int)rightPix[i]); if (dl) { mismLeft++; if (dl > maxLeft) maxLeft = dl; }
    }
    bool solidOk = solidPix[0] == 51 && solidPix[1] == 102 && solidPix[2] == 153;
    static std::vector<uint8_t> shPix((size_t)kShW * kShH * 4);
    glReadPixels(kShX, kShY, kShW, kShH, GL_RGBA, GL_UNSIGNED_BYTE, shPix.data());
    { uint8_t tiny[16 * 16 * 4] = {};
      glReadPixels(440, 170, 16, 16, GL_RGBA, GL_UNSIGNED_BYTE, tiny);   // bpr=256, tightly packed
      int tnz = 0; for (int i = 0; i < 16 * 16; i++) if (tiny[i * 4] || tiny[i * 4 + 1] || tiny[i * 4 + 2]) tnz++;
      char tb[128]; snprintf(tb, sizeof tb, "16x16 sub-read nonZero=%d/256 first=(%d,%d,%d) mid=(%d,%d,%d)", tnz,
                            tiny[0], tiny[1], tiny[2], tiny[(8 * 16 + 8) * 4], tiny[(8 * 16 + 8) * 4 + 1], tiny[(8 * 16 + 8) * 4 + 2]);
      setStatus(tb); }
    { static uint8_t wide[380 * 20 * 4] = {};
      glReadPixels(40, 310, 380, 20, GL_RGBA, GL_UNSIGNED_BYTE, wide);   // solid blue band: every texel identical
      int wnz = 0; for (int i = 0; i < 380 * 20; i++) if (wide[i * 4] || wide[i * 4 + 1] || wide[i * 4 + 2]) wnz++;
      char tb[160]; snprintf(tb, sizeof tb, "solid 380x20 read nonZero=%d/7600 first=(%d,%d,%d) mid=(%d,%d,%d)", wnz,
                             wide[0], wide[1], wide[2], wide[(10 * 380 + 190) * 4], wide[(10 * 380 + 190) * 4 + 1], wide[(10 * 380 + 190) * 4 + 2]);
      setStatus(tb); }
    { // discriminator: read back an UPLOADED texture (never rendered into)
      static uint8_t up[64 * 64 * 4] = {};
      glBindFramebuffer(GL_FRAMEBUFFER, g_smallFbo);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_checker, 0);
      glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, up);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_smallTex, 0);
      glBindFramebuffer(GL_FRAMEBUFFER, g_bigFbo);
      int unz = 0; for (int i = 0; i < 64 * 64; i++) if (up[i * 4] || up[i * 4 + 1] || up[i * 4 + 2]) unz++;
      char tb[160]; snprintf(tb, sizeof tb, "uploaded-tex 64x64 read nonZero=%d/4096 first=(%d,%d,%d) mid=(%d,%d,%d)", unz,
                             up[0], up[1], up[2], up[(32 * 64 + 32) * 4], up[(32 * 64 + 32) * 4 + 1], up[(32 * 64 + 32) * 4 + 2]);
      setStatus(tb); }
    size_t nz = 0; int nzx0 = 9999, nzy0 = 9999, nzx1 = -1, nzy1 = -1;
    for (int yy = 0; yy < kShH; yy++) for (int xx = 0; xx < kShW; xx++) {
      const uint8_t* p = &shPix[((size_t)yy * kShW + xx) * 4];
      if (p[0] || p[1] || p[2]) { nz++; nzx0 = std::min(nzx0, xx); nzy0 = std::min(nzy0, yy); nzx1 = std::max(nzx1, xx); nzy1 = std::max(nzy1, yy); }
    }
    { // centre of the ground plane, read straight from the strip (GL y 170, x 480)
      const uint8_t* c = &shPix[((size_t)(kShH / 2) * kShW + kShW / 2) * 4];
      char dbg[400];
      const uint8_t* r0 = &shPix[0];
      snprintf(dbg, sizeof dbg,
               "shadow strip nonZeroPx=%zu/%d bbox=(%d,%d)-(%d,%d) centre=(%d,%d,%d) row0[0..16)=%02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x row1[0..8)=%02x%02x%02x%02x %02x%02x%02x%02x",
               nz, kShW * kShH, nzx0, nzy0, nzx1, nzy1, c[0], c[1], c[2],
               r0[0], r0[1], r0[2], r0[3], r0[4], r0[5], r0[6], r0[7], r0[8], r0[9], r0[10], r0[11], r0[12], r0[13], r0[14], r0[15],
               shPix[(size_t)kShW * 4 + 0], shPix[(size_t)kShW * 4 + 1], shPix[(size_t)kShW * 4 + 2], shPix[(size_t)kShW * 4 + 3],
               shPix[(size_t)kShW * 4 + 4], shPix[(size_t)kShW * 4 + 5], shPix[(size_t)kShW * 4 + 6], shPix[(size_t)kShW * 4 + 7]);
      setStatus(dbg);
    }
    int pass = 0, total = 0, shadowN = 0, litN = 0;
    char detail[400] = "";
    size_t dl = strlen(detail);
    for (float x = -5.f; x <= 5.01f; x += 1.f) for (float z = -4.f; z <= 3.01f; z += 1.f) {
      float p[3] = {x, -1.f, z};
      float clip[4]; M4 pv = mul(g_proj, g_mv); xform(pv, p, clip);
      if (clip[3] <= 0.01f) continue;
      float nx = clip[0] / clip[3], ny = clip[1] / clip[3];
      int sx = kShX + (int)((nx * 0.5f + 0.5f) * kShW);
      int sy = kShY + (int)((ny * 0.5f + 0.5f) * kShH);
      if (sx < kShX + 2 || sx >= kShX + kShW - 2 || sy < kShY + 2 || sy >= kShY + kShH - 2) continue;
      int xx = sx - kShX, yy = sy - kShY;
      const uint8_t* px = &shPix[((size_t)yy * kShW + xx) * 4];
      bool expShadow = pointInShadow(x, z);
      bool gotShadow = px[1] < 115;   // ground green 153 lit, ~76 in shadow
      bool ok = (expShadow == gotShadow);
      if (expShadow) shadowN++; else litN++;
      total++; if (ok) pass++;
      if (!ok && dl < sizeof(detail) - 80) {
        dl += snprintf(detail + dl, sizeof(detail) - dl, " (%g,%g:exp%d got(%d,%d,%d))", x, z, expShadow ? 1 : 0, px[0], px[1], px[2]);
      }
    }
    char b[800];
    snprintf(b, sizeof b,
             "T3 GATE fbo_roundtrip: mism=%d maxdiff=%d | direct-vs-fbo-display: mism=%d maxdiff=%d | solid_readback: %s (%d,%d,%d) | shadow samples %d/%d (shadow=%d lit=%d)%s | pipes=%d uncaptured=%d glErr=0x%x",
             mismFbo, maxFbo, mismLeft, maxLeft, solidOk ? "PASS" : "FAIL", solidPix[0], solidPix[1], solidPix[2],
             pass, total, shadowN, litN, detail,
             glwPipelineCount(), glwUncapturedErrorCount(), (unsigned)glGetError());
    setStatus(b);
  }

  // ---- display the big FBO to the screen (single surface submit per frame)
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, W, H);
  glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, W, 0, H, -1, 1);
  glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  glDisable(GL_DEPTH_TEST);
  glBindTexture(GL_TEXTURE_2D, g_bigTex); glEnable(GL_TEXTURE_2D);
  glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
  glColor4f(1, 1, 1, 1);
  drawScreenQuad(W, H, true);
  glEnable(GL_DEPTH_TEST);
  glwEndFrame();
}

int main() {
  glwSetStatusCallback([](const char* m) { setStatus(m); });
  if (!glwInit("#canvas")) { setStatus("glwInit failed"); return 1; }
  emscripten_set_main_loop(frame, 0, 1);
  return 0;
}
