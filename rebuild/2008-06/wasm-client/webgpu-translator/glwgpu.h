// glwgpu.h — T1 minimal GL-like -> Dawn/WebGPU translator (slice 2 of the
// WebGPU conversion). Global gl* names/constants are used so Ogre 1.4.5 GL RS
// call patterns read unchanged; this header must NOT be included together
// with a real GL header. When integrating beside Ogre+gl4es this needs a
// namespace/prefix pass (T5). See README.md for coverage + deferred items.
#pragma once
#include <cstdint>
#include <functional>

typedef unsigned int GLuint;
typedef unsigned int GLbitfield;
typedef int GLint;
typedef unsigned char GLboolean;
typedef float GLfloat;
typedef unsigned char GLubyte;
typedef unsigned short GLushort;
typedef unsigned int GLenum;
typedef void GLvoid;
typedef int GLsizei;
typedef double GLdouble;
typedef intptr_t GLintptr;
typedef intptr_t GLsizeiptr;

enum : GLenum {
  GL_NO_ERROR=0, GL_INVALID_ENUM=0x0500, GL_INVALID_VALUE=0x0501,
  GL_INVALID_OPERATION=0x0502, GL_STACK_OVERFLOW=0x0503, GL_STACK_UNDERFLOW=0x0504,
  GL_FALSE=0, GL_TRUE=1,
  GL_POINTS=0x0000, GL_LINES=0x0001, GL_LINE_LOOP=0x0002, GL_LINE_STRIP=0x0003,
  GL_TRIANGLES=0x0004, GL_TRIANGLE_STRIP=0x0005, GL_TRIANGLE_FAN=0x0006, GL_QUADS=0x0007,
  GL_BYTE=0x1400, GL_UNSIGNED_BYTE=0x1401, GL_SHORT=0x1402, GL_UNSIGNED_SHORT=0x1403,
  GL_INT=0x1404, GL_UNSIGNED_INT=0x1405, GL_FLOAT=0x1406,
  GL_RGB=0x1907, GL_RGBA=0x1908, GL_ALPHA=0x1906, GL_LUMINANCE=0x1909,
  GL_NEVER=0x0200, GL_LESS=0x0201, GL_EQUAL=0x0202, GL_LEQUAL=0x0203,
  GL_GREATER=0x0204, GL_NOTEQUAL=0x0205, GL_GEQUAL=0x0206, GL_ALWAYS=0x0207,
  GL_ZERO=0, GL_ONE=1, GL_SRC_COLOR=0x0300, GL_ONE_MINUS_SRC_COLOR=0x0301,
  GL_SRC_ALPHA=0x0302, GL_ONE_MINUS_SRC_ALPHA=0x0303, GL_DST_ALPHA=0x0304,
  GL_ONE_MINUS_DST_ALPHA=0x0305, GL_DST_COLOR=0x0306, GL_ONE_MINUS_DST_COLOR=0x0307,
  GL_SRC_ALPHA_SATURATE=0x0308, GL_CONSTANT_COLOR=0x8001, GL_ONE_MINUS_CONSTANT_COLOR=0x8002,
  GL_CONSTANT_ALPHA=0x8003, GL_ONE_MINUS_CONSTANT_ALPHA=0x8004,
  GL_FUNC_ADD=0x8006, GL_MIN=0x8007, GL_MAX=0x8008, GL_FUNC_SUBTRACT=0x800A, GL_FUNC_REVERSE_SUBTRACT=0x800B,
  GL_FRONT_LEFT=0x0400, GL_FRONT_RIGHT=0x0401, GL_BACK_LEFT=0x0402, GL_BACK_RIGHT=0x0403,
  GL_FRONT=0x0404, GL_BACK=0x0405, GL_LEFT=0x0406, GL_RIGHT=0x0407, GL_FRONT_AND_BACK=0x0408,
  GL_CW=0x0900, GL_CCW=0x0901,
  GL_COLOR_BUFFER_BIT=0x00004000, GL_DEPTH_BUFFER_BIT=0x00000100, GL_STENCIL_BUFFER_BIT=0x00000400,
  GL_MODELVIEW=0x1700, GL_PROJECTION=0x1701, GL_TEXTURE=0x1702,
  GL_POINT_SMOOTH=0x0B10, GL_LINE_SMOOTH=0x0B20, GL_POLYGON_SMOOTH=0x0B41,
  GL_POINT_SIZE=0x0B11, GL_LINE_WIDTH=0x0B70, GL_DEPTH_TEST=0x0B71,
  GL_CULL_FACE=0x0B44, GL_LIGHTING=0x0B50, GL_COLOR_MATERIAL=0x0B57,
  GL_FOG=0x0B60, GL_ALPHA_TEST=0x0BC0, GL_BLEND=0x0BE2, GL_SCISSOR_TEST=0x0C11,
  GL_STENCIL_TEST=0x0B90, GL_TEXTURE_2D=0x0DE1, GL_DITHER=0x0BD0,
  GL_POLYGON_OFFSET_POINT=0x2A01, GL_POLYGON_OFFSET_LINE=0x2A02, GL_POLYGON_OFFSET_FILL=0x8037,
  GL_NORMALIZE=0x0BA1, GL_RESCALE_NORMAL=0x803A,
  GL_LIGHT0=0x4000, GL_LIGHT1=0x4001, GL_LIGHT2=0x4002, GL_LIGHT3=0x4003,
  GL_LIGHT4=0x4004, GL_LIGHT5=0x4005, GL_LIGHT6=0x4006, GL_LIGHT7=0x4007,
  GL_TEXTURE0=0x84C0, GL_TEXTURE1=0x84C1, GL_TEXTURE2=0x84C2, GL_TEXTURE3=0x84C3,
  // T2: texenv combine (GL 1.3 / EXT_texture_env_combine — the path Ogre
  // 1.4.5 GL RS _setTextureBlendMode actually emits; values verified against
  // sysroot GL/gl.h)
  GL_COMBINE=0x8570, GL_COMBINE_RGB=0x8571, GL_COMBINE_ALPHA=0x8572,
  GL_RGB_SCALE=0x8573, GL_ADD_SIGNED=0x8574, GL_INTERPOLATE=0x8575, GL_CONSTANT=0x8576,
  GL_PRIMARY_COLOR=0x8577, GL_PREVIOUS=0x8578,
  GL_SOURCE0_RGB=0x8580, GL_SOURCE1_RGB=0x8581, GL_SOURCE2_RGB=0x8582,
  GL_SOURCE0_ALPHA=0x8588, GL_SOURCE1_ALPHA=0x8589, GL_SOURCE2_ALPHA=0x858A,
  GL_OPERAND0_RGB=0x8590, GL_OPERAND1_RGB=0x8591, GL_OPERAND2_RGB=0x8592,
  GL_OPERAND0_ALPHA=0x8598, GL_OPERAND1_ALPHA=0x8599, GL_OPERAND2_ALPHA=0x859A,
  GL_RGB_BIAS=0x0D1B, GL_ALPHA_SCALE=0x0D1C, GL_ALPHA_BIAS=0x0D1D,
  GL_SUBTRACT=0x84E7, GL_DOT3_RGB=0x86AE, GL_DOT3_RGBA=0x86AF,
  // T2: TexGen modes
  GL_NORMAL_MAP=0x8511, GL_REFLECTION_MAP=0x8512,
  // T2: fog
  GL_EXP=0x0800, GL_EXP2=0x0801, GL_FOG_DENSITY=0x0B62, GL_FOG_START=0x0B63,
  GL_FOG_END=0x0B64, GL_FOG_MODE=0x0B65, GL_FOG_COLOR=0x0B66,
  // T2: light attenuation/spot
  GL_SPOT_DIRECTION=0x1204, GL_SPOT_EXPONENT=0x1205, GL_SPOT_CUTOFF=0x1206,
  GL_CONSTANT_ATTENUATION=0x1207, GL_LINEAR_ATTENUATION=0x1208, GL_QUADRATIC_ATTENUATION=0x1209,
  GL_AMBIENT_AND_DIFFUSE=0x1602,
  // T2: NV register combiners (subset; values from sysroot glext.h)
  GL_REGISTER_COMBINERS_NV=0x8522, GL_VARIABLE_A_NV=0x8523, GL_VARIABLE_B_NV=0x8524,
  GL_VARIABLE_C_NV=0x8525, GL_VARIABLE_D_NV=0x8526, GL_VARIABLE_E_NV=0x8527,
  GL_VARIABLE_F_NV=0x8528, GL_VARIABLE_G_NV=0x8529,
  GL_CONSTANT_COLOR0_NV=0x852A, GL_CONSTANT_COLOR1_NV=0x852B,
  GL_PRIMARY_COLOR_NV=0x852C, GL_SECONDARY_COLOR_NV=0x852D,
  GL_SPARE0_NV=0x852E, GL_SPARE1_NV=0x852F, GL_DISCARD_NV=0x8530, GL_E_TIMES_F_NV=0x8531,
  GL_UNSIGNED_IDENTITY_NV=0x8536, GL_UNSIGNED_INVERT_NV=0x8537, GL_EXPAND_NORMAL_NV=0x8538,
  GL_EXPAND_NEGATE_NV=0x8539, GL_HALF_BIAS_NORMAL_NV=0x853A,
  GL_SIGNED_IDENTITY_NV=0x853C, GL_SIGNED_NEGATE_NV=0x853D,
  GL_SCALE_BY_TWO_NV=0x853E, GL_SCALE_BY_FOUR_NV=0x853F, GL_SCALE_BY_ONE_HALF_NV=0x8540,
  GL_BIAS_BY_NEGATIVE_ONE_HALF_NV=0x8541, GL_BIAS_BY_POSITIVE_ONE_HALF_NV=0x8542,
  GL_SCALE_BY_X_NV=0x8543, GL_BIAS_BY_X_NV=0x8544,
  GL_COMBINER_AB_DOT_PRODUCT_NV=0x8545, GL_COMBINER_CD_DOT_PRODUCT_NV=0x8546,
  GL_COMBINER_MUX_SUM_NV=0x8547, GL_NUM_GENERAL_COMBINERS_NV=0x854E,
  GL_COMBINER0_NV=0x8550, GL_COMBINER1_NV=0x8551,
  GL_PRIMITIVE_RESTART_NV=0x8558,
  GL_ARRAY_BUFFER=0x8892, GL_ELEMENT_ARRAY_BUFFER=0x8893,
  GL_STATIC_DRAW=0x88E4, GL_DYNAMIC_DRAW=0x88E8, GL_STREAM_DRAW=0x88E0,
  GL_VERTEX_ARRAY=0x8074, GL_NORMAL_ARRAY=0x8075, GL_COLOR_ARRAY=0x8076, GL_TEXTURE_COORD_ARRAY=0x8078,
  GL_TEXTURE_ENV=0x2300, GL_TEXTURE_ENV_MODE=0x2200, GL_TEXTURE_ENV_COLOR=0x2201,
  GL_MODULATE=0x2100, GL_DECAL=0x2101, GL_BLEND_ENUM=0x0BE2, GL_REPLACE=0x1E01, GL_ADD=0x0104,
  GL_TEXTURE_GEN_S=0x0C60, GL_TEXTURE_GEN_T=0x0C61, GL_TEXTURE_GEN_R=0x0C62, GL_TEXTURE_GEN_Q=0x0C63,
  GL_S=0x2000, GL_T=0x2001, GL_R=0x2002, GL_Q=0x2003, GL_TEXTURE_GEN_MODE=0x2500,
  GL_EYE_LINEAR=0x2400, GL_OBJECT_LINEAR=0x2401, GL_SPHERE_MAP=0x2402,
  GL_EYE_PLANE=0x2502, GL_OBJECT_PLANE=0x2501,
  GL_NEAREST=0x2600, GL_LINEAR=0x2601,
  GL_NEAREST_MIPMAP_NEAREST=0x2700, GL_LINEAR_MIPMAP_NEAREST=0x2701,
  GL_NEAREST_MIPMAP_LINEAR=0x2702, GL_LINEAR_MIPMAP_LINEAR=0x2703,
  GL_TEXTURE_MAG_FILTER=0x2800, GL_TEXTURE_MIN_FILTER=0x2801,
  GL_TEXTURE_WRAP_S=0x2802, GL_TEXTURE_WRAP_T=0x2803,
  GL_TEXTURE_WRAP_R=0x2804, GL_REPEAT=0x2901, GL_CLAMP=0x2900,
  GL_CLAMP_TO_EDGE=0x812F, GL_CLAMP_TO_BORDER=0x812D, GL_MIRRORED_REPEAT=0x8370,
  GL_GENERATE_MIPMAP=0x8191,
  GL_UNPACK_ALIGNMENT=0x0CF5, GL_UNPACK_ROW_LENGTH=0x0CF2,
  GL_POSITION=0x1203, GL_AMBIENT=0x1200, GL_DIFFUSE=0x1201, GL_SPECULAR=0x1202,
  GL_EMISSION=0x1600, GL_SHININESS=0x1601,
  GL_LIGHT_MODEL_AMBIENT=0x0B53, GL_LIGHT_MODEL_TWO_SIDE=0x0B52, GL_LIGHT_MODEL_LOCAL_VIEWER=0x0B51,
  GL_LIGHT_MODEL_COLOR_CONTROL=0x81F8, GL_SEPARATE_SPECULAR_COLOR=0x81FA, GL_SINGLE_COLOR=0x81FB,
  GL_FLAT=0x1D00, GL_SMOOTH=0x1D01,
  GL_CURRENT_COLOR=0x0B00,
  GL_MAX_TEXTURE_UNITS=0x84E0, // query unsupported in T1 (returns 2)
  // T3: framebuffer objects
  GL_FRAMEBUFFER=0x8D40, GL_READ_FRAMEBUFFER=0x8CA8, GL_DRAW_FRAMEBUFFER=0x8CA9,
  GL_RENDERBUFFER=0x8D41,
  GL_COLOR_ATTACHMENT0=0x8CE0, GL_DEPTH_ATTACHMENT=0x8D00, GL_STENCIL_ATTACHMENT=0x8D20,
  GL_DEPTH_STENCIL_ATTACHMENT=0x821A,
  GL_FRAMEBUFFER_COMPLETE=0x8CD5, GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT=0x8CD6,
  GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT=0x8CD7, GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS=0x8CD9,
  GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER=0x8CDB, GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER=0x8CDC,
  GL_FRAMEBUFFER_UNSUPPORTED=0x8CDD,
  GL_DEPTH_COMPONENT=0x1902, GL_DEPTH_COMPONENT16=0x81A5, GL_DEPTH_COMPONENT24=0x81A6,
  GL_DEPTH24_STENCIL8=0x88F0, GL_STENCIL_INDEX8=0x8D48,
  // T3: stencil
  GL_KEEP=0x1E00, GL_INCR=0x1E02, GL_DECR=0x1E03, GL_INVERT=0x150A,
  GL_INCR_WRAP=0x8507, GL_DECR_WRAP=0x8508,
  GL_STENCIL_FUNC=0x0B92, GL_STENCIL_REF=0x0B97, GL_STENCIL_VALUE_MASK=0x0B93,
  GL_STENCIL_WRITEMASK=0x0B98, GL_STENCIL_FAIL=0x0B94, GL_STENCIL_PASS_DEPTH_FAIL=0x0B95,
  GL_STENCIL_PASS_DEPTH_PASS=0x0B96, GL_STENCIL_BACK_FUNC=0x8800, GL_STENCIL_BACK_REF=0x8CA3,
  GL_STENCIL_BACK_VALUE_MASK=0x8CA4, GL_STENCIL_BACK_WRITEMASK=0x8CA5,
  GL_STENCIL_BACK_FAIL=0x8801, GL_STENCIL_BACK_PASS_DEPTH_FAIL=0x8802,
  GL_STENCIL_BACK_PASS_DEPTH_PASS=0x8803, GL_STENCIL_CLEAR_VALUE=0x0B91,
  // T3: readback
  GL_PACK_ALIGNMENT=0x0D05, GL_PACK_ROW_LENGTH=0x0D02,
  // T5: queries
  GL_VENDOR=0x1F00, GL_RENDERER=0x1F01, GL_VERSION_STR=0x1F02, GL_EXTENSIONS=0x1F03,
  GL_SHADING_LANGUAGE_VERSION=0x8B8C, GL_MAX_TEXTURE_SIZE=0x0D33, GL_VIEWPORT=0x0BA2,
  GL_SCISSOR_BOX=0x0C10, GL_MAX_VIEWPORT_DIMS=0x0D3A,
  GL_STENCIL_BITS=0x0D57, GL_DEPTH_BITS=0x0D56, GL_MAX_LIGHTS=0x0D31,
  GL_MAX_TEXTURE_IMAGE_UNITS=0x8872, GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS=0x8B4D,
  GL_MAX_VERTEX_ATTRIBS=0x8869, GL_MAX_MODELVIEW_STACK_DEPTH=0x0D36,
  GL_MAX_PROJECTION_STACK_DEPTH=0x0D38, GL_MAX_TEXTURE_STACK_DEPTH=0x0D39,
  GL_MODELVIEW_MATRIX=0x0BA6, GL_PROJECTION_MATRIX=0x0BA7, GL_TEXTURE_MATRIX=0x0BA8,
  GL_SUBPIXEL_BITS=0x0D50, GL_RED_BITS=0x0D52, GL_GREEN_BITS=0x0D53, GL_BLUE_BITS=0x0D54,
  GL_ALPHA_BITS=0x0D55, GL_MAX_ELEMENTS_VERTICES=0x80E8, GL_MAX_ELEMENTS_INDICES=0x80E9,
  GL_ALIASED_LINE_WIDTH_RANGE=0x846E, GL_SMOOTH_LINE_WIDTH_RANGE=0x0B22,
  GL_MAX_CLIENT_ATTRIB_STACK_DEPTH=0x0D3B, GL_ATTRIB_STACK_DEPTH=0x0BB0,
  GL_POLYGON_MODE=0x0B40, GL_MAX_ATTRIB_STACK_DEPTH=0x0D35,
  GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT=0x84FF, GL_TEXTURE_MAX_ANISOTROPY_EXT=0x84FF,
  GL_LUMINANCE_ALPHA=0x190A,
  GL_UNSIGNED_SHORT_5_6_5=0x8363, GL_UNSIGNED_SHORT_4_4_4_4=0x8033, GL_UNSIGNED_SHORT_5_5_5_1=0x8034,
  GL_BGRA=0x80E1, GL_UNSIGNED_INT_8_8_8_8=0x8035, GL_UNSIGNED_INT_8_8_8_8_REV=0x8367,
  GL_RENDERBUFFER_WIDTH=0x8D42, GL_RENDERBUFFER_HEIGHT=0x8D43, GL_RENDERBUFFER_INTERNAL_FORMAT=0x8D44,
  GL_TEXTURE_WIDTH=0x1000, GL_TEXTURE_HEIGHT=0x1001, GL_TEXTURE_INTERNAL_FORMAT=0x1003, GL_TEXTURE_BORDER=0x1005,
  GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE=0x8CD0, GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME=0x8CD1,
  // T5b: texture params / caps the engine actually sends (from xr_webgpu.log)
  GL_TEXTURE_MAX_LEVEL=0x813D, GL_TEXTURE_PRIORITY=0x8072, GL_BASE_LEVEL=0x813C,
  GL_MAX_TEXTURE_COORDS=0x8B4C, GL_GENERATE_MIPMAP_SGIS=0x8191,
  GL_CLIP_PLANE0=0x3000, GL_CLIP_PLANE1=0x3001, GL_CLIP_PLANE2=0x3002,
  GL_CLIP_PLANE3=0x3003, GL_CLIP_PLANE4=0x3004, GL_CLIP_PLANE5=0x3005,
  GL_UNPACK_SKIP_PIXELS=0x0CF0, GL_UNPACK_SKIP_ROWS=0x0CF1,
};
static const int GLW_MAX_TEXTURE_UNITS = 8;
static const int GLW_MAX_LIGHTS = 8;

// ---- host plumbing (not GL): init/pump/frame. Canvas resize is polled each
// glwBeginFrame (like the spike); presentation is implicit at submit.
bool glwInit(const char* canvasSelector);          // async adapter/device
bool glwReady();                                    // device + surface ready
bool glwFailed();
int  glwUncapturedErrorCount();
void glwSetStatusCallback(std::function<void(const char*)> fn); // default: printf
// Returns false if no surface texture this frame (skip scene). On true, a
// render pass will be begun lazily at first draw / glwEndFrame.
bool glwBeginFrame();
void glwEndFrame();
void glwPumpEvents();                               // wgpuInstanceProcessEvents

// ---- GL subset (see README coverage table)
GLenum glGetError();
void glViewport(GLint x, GLint y, GLint w, GLint h);
void glScissor(GLint x, GLint y, GLint w, GLint h);
void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
void glClear(GLenum mask);
void glClearDepth(GLfloat d); // stored; WebGPU depth clear clamped [0,1]
void glColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a);
void glDepthMask(GLboolean m);
void glDepthFunc(GLenum f);
void glBlendFunc(GLenum sf, GLenum df);
void glBlendFuncSeparate(GLenum sRGB, GLenum dRGB, GLenum sA, GLenum dA);
void glBlendEquation(GLenum m);
void glBlendEquationSeparate(GLenum mRGB, GLenum mA);
void glAlphaFunc(GLenum f, GLfloat ref);
void glPolygonOffset(GLfloat factor, GLfloat units);
void glFrontFace(GLenum m);
void glCullFace(GLenum m);
void glShadeModel(GLenum m);
void glEnable(GLenum cap);
void glDisable(GLenum cap);
GLboolean glIsEnabled(GLenum cap);

void glMatrixMode(GLenum m);
void glPushMatrix();
void glPopMatrix();
void glLoadIdentity();
void glLoadMatrixf(const GLfloat* m);
void glMultMatrixf(const GLfloat* m);
void glFrustum(GLdouble l, GLdouble r, GLdouble b, GLdouble t, GLdouble n, GLdouble f);
void glOrtho(GLdouble l, GLdouble r, GLdouble b, GLdouble t, GLdouble n, GLdouble f);
void glRotatef(GLfloat angleDeg, GLfloat x, GLfloat y, GLfloat z);
void glTranslatef(GLfloat x, GLfloat y, GLfloat z);
void glScalef(GLfloat x, GLfloat y, GLfloat z);

void glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
void glColor4fv(const GLfloat* v);
void glLightfv(GLenum light, GLenum pname, const GLfloat* p);
void glLightf(GLenum light, GLenum pname, GLfloat p);
void glMaterialfv(GLenum face, GLenum pname, const GLfloat* p);
void glMaterialf(GLenum face, GLenum pname, GLfloat p);
void glLightModelfv(GLenum pname, const GLfloat* p);
void glLightModeli(GLenum pname, GLint p);

void glGenTextures(GLsizei n, GLuint* ids);
void glDeleteTextures(GLsizei n, const GLuint* ids);
void glBindTexture(GLenum target, GLuint id);
void glActiveTexture(GLenum unit);
void glTexImage2D(GLenum target, GLint level, GLint internalFormat, GLsizei w, GLsizei h,
                  GLint border, GLenum format, GLenum type, const GLvoid* pixels);
void glTexSubImage2D(GLenum target, GLint level, GLint x, GLint y, GLsizei w, GLsizei h,
                     GLenum format, GLenum type, const GLvoid* pixels);
void glTexParameteri(GLenum target, GLenum pname, GLint p);
void glTexEnvi(GLenum target, GLenum pname, GLint p);
void glTexEnvfv(GLenum target, GLenum pname, const GLfloat* p);
void glGenerateMipmap(GLenum target);
void glGenMipmaps(GLenum target); // EXT-style alias used by spec; same op
void glPixelStorei(GLenum pname, GLint p);

void glGenBuffers(GLsizei n, GLuint* ids);
void glDeleteBuffers(GLsizei n, const GLuint* ids);
void glBindBuffer(GLenum target, GLuint id);
void glBufferData(GLenum target, GLsizeiptr size, const GLvoid* data, GLenum usage);
void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid* data);

void glEnableClientState(GLenum a);
void glDisableClientState(GLenum a);
void glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* ptr);
void glNormalPointer(GLenum type, GLsizei stride, const GLvoid* ptr);
void glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* ptr);
void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid* ptr);
void glDrawArrays(GLenum mode, GLint first, GLsizei count);
void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid* indices);

// ---- T2 additions
void glTexEnvf(GLenum target, GLenum pname, GLfloat p);
void glTexGenf(GLenum coord, GLenum pname, GLfloat p);
void glTexGeni(GLenum coord, GLenum pname, GLint p);
void glTexGenfv(GLenum coord, GLenum pname, const GLfloat* p);
void glFogf(GLenum pname, GLfloat p);
void glFogi(GLenum pname, GLint p);
void glFogfv(GLenum pname, const GLfloat* p);
void glColorMaterial(GLenum face, GLenum mode);
void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const GLvoid* indices);
// NV register combiners (subset — see README; unsupported combos log+error)
void glCombinerInputNV(GLenum stage, GLenum abg, GLenum src, GLenum mapping,
                       GLenum componentUsage, GLenum bias, GLenum scale);
void glCombinerOutputNV(GLenum stage, GLenum abOut, GLenum cdOut, GLenum abDot,
                        GLenum abDisc, GLenum cdDisc, GLenum cdDot, GLenum cdMux,
                        GLenum bias, GLenum scale);
void glFinalCombinerInputNV(GLenum stage, GLenum abg, GLenum src, GLenum mapping,
                            GLenum componentUsage, GLenum bias, GLenum scale);
void glCombinerParameteriNV(GLenum pname, GLint p);
void glCombinerStageParameterfNV(GLenum stage, GLenum pname, GLfloat p);
void glCombinerParameterfvNV(GLenum pname, const GLfloat* p);
int glwPipelineCount(); // distinct pipelines created (cache size) — T2 metric

// ---- T3 additions: framebuffers / renderbuffers / stencil / readback
void glGenFramebuffers(GLsizei n, GLuint* ids);
void glDeleteFramebuffers(GLsizei n, const GLuint* ids);
void glBindFramebuffer(GLenum target, GLuint id);
void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
void glGenRenderbuffers(GLsizei n, GLuint* ids);
void glDeleteRenderbuffers(GLsizei n, const GLuint* ids);
void glBindRenderbuffer(GLenum target, GLuint id);
void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei w, GLsizei h);
void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
GLenum glCheckFramebufferStatus(GLenum target);
void glBlitFramebuffer(GLint sx0, GLint sy0, GLint sx1, GLint sy1,
                      GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLenum mask, GLenum filter);
void glStencilFunc(GLenum func, GLint ref, GLuint mask);
void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask);
void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass);
void glStencilOpSeparate(GLenum face, GLenum fail, GLenum zfail, GLenum zpass);
void glStencilMask(GLuint mask);
void glStencilMaskSeparate(GLenum face, GLuint mask);
void glClearStencil(GLint v);
// Synchronous readback: ends+submits the current pass, copies, maps (pumped
// busy-wait) and fills `pixels`. RGBA/UNSIGNED_BYTE only; GL bottom-left origin
// honoured (rows flipped vs WebGPU). GL_PACK_ALIGNMENT honoured.
void glReadPixels(GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type, GLvoid* pixels);
void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoff, GLint yoff,
                        GLint x, GLint y, GLsizei w, GLsizei h);
// T5: FBO query/is entry points Ogre's GL RS calls through GLEW.
GLboolean glIsFramebuffer(GLuint fbo);
GLboolean glIsRenderbuffer(GLuint rb);
void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint* p);
void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint* p);
// ---- T5: integration with Ogre (GLSupport::getProcAddress lookup)
// Returns the translator's implementation for a GL entry-point name, or null.
// GLW_WEBGPU builds of BrowserGL4ESSupport.cpp call this instead of
// gl4es_GetProcAddress. Extern-C so the name survives C++ mangling.
extern "C" void* glwGetProcAddress(const char* name);
// Query subset Ogre's init needs (gl4es normally provides these).
const GLubyte* glGetString(GLenum name);
void glGetIntegerv(GLenum pname, GLint* p);
// T5: Ogre's GLTexture::_createSurfaceList queries the level dimensions after
// upload; without it every texture looks zero-sized and Ogre throws.
void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint* p);
void glGetFloatv(GLenum pname, GLfloat* p);
void glGetBooleanv(GLenum pname, GLboolean* p);
void glFinish();
void glFlush();
void glHint(GLenum target, GLenum mode);
// Attribute stack: saves/restores the whole translator state (the mask is
// accepted but not fine-grained; Ogre uses it for push/pop pairs only).
void glPushAttrib(GLbitfield mask);
void glPopAttrib();
// T5: immediate mode (Ogre's 2D/font and overlay paths) + client texture unit.
void glBegin(GLenum mode);
void glEnd();
void glVertex2f(GLfloat x, GLfloat y);
void glVertex2i(GLint x, GLint y);
void glVertex3f(GLfloat x, GLfloat y, GLfloat z);
void glVertex3fv(const GLfloat* v);
void glTexCoord2f(GLfloat s, GLfloat t);
void glTexCoord3f(GLfloat s, GLfloat t, GLfloat r);
void glMultiTexCoord2f(GLenum unit, GLfloat s, GLfloat t);
void glMultiTexCoord2fv(GLenum unit, const GLfloat* v);
void glColor3f(GLfloat r, GLfloat g, GLfloat b);
void glNormal3f(GLfloat x, GLfloat y, GLfloat z);
void glWindowPos2i(GLint x, GLint y);
void glWindowPos2d(GLdouble x, GLdouble y);
void glClientActiveTexture(GLenum unit);
void glClipPlane(GLenum plane, const GLdouble* equation);
void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
