// t5_gl4es_shim.cpp — T5 bridge names for the WebGPU engine build.
//
// The Ogre GL archive is compiled with gl4es's GL/gl.h force-included and
// -DMANGLE(x)=gl4es_gl##x, so its GL calls reference gl4es_glXxx symbols.
// Instead of rebuilding the whole archive we provide those names here:
//  * functions glwgpu implements are forwarded (exact GL signatures),
//  * functions not yet implemented are honest logged stubs (never silent).
// The app's own archive can be rebuilt without the mangling later; this shim
// keeps the T5 bring-up linkable meanwhile.
#include "glwgpu.h"
#include <cstdio>
#include <cstring>

static void shimLog(const char* what) {
  static const char* seen[64]; static int n = 0;
  for (int i = 0; i < n; i++) if (!strcmp(seen[i], what)) return;
  if (n < 64) seen[n++] = what;
  printf("[t5-shim] unsupported: %s\n", what);
}

// ---------------------------------------------------------------- forwards
extern "C" {
void gl4es_glAlphaFunc(GLenum f, GLfloat ref) { glAlphaFunc(f, ref); }
void gl4es_glBindTexture(GLenum t, GLuint i) { glBindTexture(t, i); }
void gl4es_glBlendFunc(GLenum s, GLenum d) { glBlendFunc(s, d); }
void gl4es_glBlendColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { glBlendColor(r, g, b, a); }
void gl4es_glClipPlane(GLenum p, const GLdouble* e) { glClipPlane(p, e); }
void gl4es_glClear(GLenum m) { glClear(m); }
void gl4es_glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { glClearColor(r, g, b, a); }
void gl4es_glClearDepth(double d) { glClearDepth((GLfloat)d); }
void gl4es_glClearStencil(GLint v) { glClearStencil(v); }
void gl4es_glColor3fv(const GLfloat* v) { GLfloat c[4] = {v[0], v[1], v[2], 1.f}; glColor4fv(c); }
void gl4es_glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { glColor4f(r, g, b, a); }
void gl4es_glColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a) { glColorMask(r, g, b, a); }
void gl4es_glColorMaterial(GLenum face, GLenum mode) { glColorMaterial(face, mode); }
void gl4es_glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* p) { glColorPointer(size, type, stride, p); }
void gl4es_glCopyTexSubImage2D(GLenum t, GLint lv, GLint xo, GLint yo, GLint x, GLint y, GLsizei w, GLsizei h) { glCopyTexSubImage2D(t, lv, xo, yo, x, y, w, h); }
void gl4es_glCullFace(GLenum m) { glCullFace(m); }
void gl4es_glDeleteTextures(GLsizei n, const GLuint* ids) { glDeleteTextures(n, ids); }
void gl4es_glDepthFunc(GLenum f) { glDepthFunc(f); }
void gl4es_glDepthMask(GLboolean m) { glDepthMask(m); }
void gl4es_glDisable(GLenum c) { glDisable(c); }
void gl4es_glDisableClientState(GLenum a) { glDisableClientState(a); }
void gl4es_glDrawArrays(GLenum m, GLint f, GLsizei c) { glDrawArrays(m, f, c); }
void gl4es_glDrawElements(GLenum m, GLsizei c, GLenum t, const GLvoid* i) { glDrawElements(m, c, t, i); }
void gl4es_glEnable(GLenum c) { glEnable(c); }
void gl4es_glEnableClientState(GLenum a) { glEnableClientState(a); }
void gl4es_glFogf(GLenum p, GLfloat v) { glFogf(p, v); }
void gl4es_glFogfv(GLenum p, const GLfloat* v) { glFogfv(p, v); }
void gl4es_glFogi(GLenum p, GLint v) { glFogi(p, v); }
void gl4es_glGenTextures(GLsizei n, GLuint* ids) { glGenTextures(n, ids); }
GLenum gl4es_glGetError() { return glGetError(); }
void gl4es_glGetFloatv(GLenum p, GLfloat* v) { glGetFloatv(p, v); }
void gl4es_glGetIntegerv(GLenum p, GLint* v) { glGetIntegerv(p, v); }
const GLubyte* gl4es_glGetString(GLenum n) { return glGetString(n); }
GLboolean gl4es_glIsEnabled(GLenum c) { return glIsEnabled(c); }
void gl4es_glLightf(GLenum l, GLenum p, GLfloat v) { glLightf(l, p, v); }
void gl4es_glLightfv(GLenum l, GLenum p, const GLfloat* v) { glLightfv(l, p, v); }
void gl4es_glLightModelfv(GLenum p, const GLfloat* v) { glLightModelfv(p, v); }
void gl4es_glLightModeli(GLenum p, GLint v) { glLightModeli(p, v); }
void gl4es_glLoadIdentity() { glLoadIdentity(); }
void gl4es_glLoadMatrixf(const GLfloat* m) { glLoadMatrixf(m); }
void gl4es_glMaterialf(GLenum f, GLenum p, GLfloat v) { glMaterialf(f, p, v); }
void gl4es_glMaterialfv(GLenum f, GLenum p, const GLfloat* v) { glMaterialfv(f, p, v); }
void gl4es_glMatrixMode(GLenum m) { glMatrixMode(m); }
void gl4es_glMultMatrixf(const GLfloat* m) { glMultMatrixf(m); }
void gl4es_glNormalPointer(GLenum t, GLsizei st, const GLvoid* p) { glNormalPointer(t, st, p); }
void gl4es_glPixelStorei(GLenum p, GLint v) { glPixelStorei(p, v); }
void gl4es_glPolygonOffset(GLfloat f, GLfloat u) { glPolygonOffset(f, u); }
void gl4es_glPopMatrix() { glPopMatrix(); }
void gl4es_glPushMatrix() { glPushMatrix(); }
void gl4es_glReadPixels(GLint x, GLint y, GLsizei w, GLsizei h, GLenum f, GLenum t, GLvoid* p) { glReadPixels(x, y, w, h, f, t, p); }
void gl4es_glScissor(GLint x, GLint y, GLsizei w, GLsizei h) { glScissor(x, y, w, h); }
void gl4es_glShadeModel(GLenum m) { glShadeModel(m); }
void gl4es_glStencilFunc(GLenum f, GLint r, GLuint m) { glStencilFunc(f, r, m); }
void gl4es_glStencilMask(GLuint m) { glStencilMask(m); }
void gl4es_glStencilOp(GLenum a, GLenum b, GLenum c) { glStencilOp(a, b, c); }
void gl4es_glTexCoordPointer(GLint s, GLenum t, GLsizei st, const GLvoid* p) { glTexCoordPointer(s, t, st, p); }
void gl4es_glTexEnvf(GLenum t, GLenum p, GLfloat v) { glTexEnvf(t, p, v); }
void gl4es_glTexEnvfv(GLenum t, GLenum p, const GLfloat* v) { glTexEnvfv(t, p, v); }
void gl4es_glTexEnvi(GLenum t, GLenum p, GLint v) { glTexEnvi(t, p, v); }
void gl4es_glTexGenfv(GLenum c, GLenum p, const GLfloat* v) { glTexGenfv(c, p, v); }
void gl4es_glTexGeni(GLenum c, GLenum p, GLint v) { glTexGeni(c, p, v); }
void gl4es_glTexImage2D(GLenum t, GLint l, GLint i, GLsizei w, GLsizei h, GLint b, GLenum f, GLenum ty, const GLvoid* p) { glTexImage2D(t, l, i, w, h, b, f, ty, p); }
void gl4es_glTexParameterf(GLenum t, GLenum p, GLfloat v) { glTexParameteri(t, p, (GLint)v); }
void gl4es_glTexParameterfv(GLenum t, GLenum p, const GLfloat* v) { glTexParameteri(t, p, (GLint)v[0]); }
void gl4es_glTexParameteri(GLenum t, GLenum p, GLint v) { glTexParameteri(t, p, v); }
void gl4es_glTexSubImage2D(GLenum t, GLint l, GLint x, GLint y, GLsizei w, GLsizei h, GLenum f, GLenum ty, const GLvoid* p) { glTexSubImage2D(t, l, x, y, w, h, f, ty, p); }
void gl4es_glVertexPointer(GLint s, GLenum t, GLsizei st, const GLvoid* p) { glVertexPointer(s, t, st, p); }
void gl4es_glViewport(GLint x, GLint y, GLsizei w, GLsizei h) { glViewport(x, y, w, h); }
void* gl4es_GetProcAddress(const char* name) { return glwGetProcAddress(name); }
// gl4esinit API still referenced elsewhere in the engine: glwgpu sizes the
// canvas itself and presents implicitly at submit, so these are no-ops.
void set_getmainfbsize(void (*)(int*, int*)) {}
void gl4es_pre_swap() {}
void gl4es_post_swap() {}

// ---------------------------------------------------------------- real gaps (logged stubs)
void gl4es_glBegin(GLenum) { shimLog("glBegin (immediate mode)"); }
void gl4es_glEnd() { shimLog("glEnd (immediate mode)"); }
void gl4es_glVertex2f(GLfloat, GLfloat) { shimLog("glVertex2f (immediate mode)"); }
void gl4es_glTexCoord3f(GLfloat, GLfloat, GLfloat) { shimLog("glTexCoord3f (immediate mode)"); }
void gl4es_glCopyTexSubImage1D(GLenum, GLint, GLint, GLint, GLint, GLsizei) { shimLog("glCopyTexSubImage1D"); }
void gl4es_glDrawBuffer(GLenum) { shimLog("glDrawBuffer"); }
void gl4es_glReadBuffer(GLenum) { shimLog("glReadBuffer"); }
void gl4es_glGetTexImage(GLenum, GLint, GLenum, GLenum, GLvoid*) { shimLog("glGetTexImage"); }
void gl4es_glGetTexLevelParameteriv(GLenum t, GLint l, GLenum p, GLint* v) { glGetTexLevelParameteriv(t, l, p, v); }
void gl4es_glGetTexParameterfv(GLenum, GLenum, GLfloat* p) { shimLog("glGetTexParameterfv"); if (p) p[0] = 0; }
void gl4es_glPointSize(GLfloat) { shimLog("glPointSize (points drawn at 1px)"); }
void gl4es_glPolygonMode(GLenum, GLenum) { shimLog("glPolygonMode (fill only)"); }
void gl4es_glPushAttrib(GLbitfield m) { glPushAttrib(m); }
void gl4es_glPopAttrib() { glPopAttrib(); }
void gl4es_glTexImage1D(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, const GLvoid*) { shimLog("glTexImage1D"); }
void gl4es_glTexSubImage1D(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, const GLvoid*) { shimLog("glTexSubImage1D"); }
// display lists: no recording; calls are no-ops (logged once each)
GLuint gl4es_glGenLists(GLsizei) { shimLog("glGenLists (display lists)"); return 0; }
void gl4es_glNewList(GLuint, GLenum) { shimLog("glNewList (display lists)"); }
void gl4es_glEndList() { shimLog("glEndList (display lists)"); }
void gl4es_glCallList(GLuint) { shimLog("glCallList (display lists)"); }
void gl4es_glDeleteLists(GLuint, GLsizei) { shimLog("glDeleteLists (display lists)"); }
} // extern "C"
