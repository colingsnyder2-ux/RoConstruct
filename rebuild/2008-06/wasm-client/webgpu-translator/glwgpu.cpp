// glwgpu.cpp — T1 GL-subset -> Dawn translator implementation. See glwgpu.h
// and README.md for coverage/deferrals. Patterns reused from webgpu-spike:
// AllowSpontaneous futures + wgpuInstanceProcessEvents pumping, chained
// WGSL/surface structs, depthSlice=UNDEFINED, no wgpuSurfacePresent.
#include "glwgpu.h"

#include <webgpu/webgpu.h>
#include <emscripten.h>
#include <emscripten/html5.h>

#include <algorithm>
#include <tuple>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

// Host plumbing (defined after the anonymous namespace): lazy swap-chain acquire.
bool acquireSurfaceTexture();

namespace {

// ------------------------------------------------------------ status / errors
std::function<void(const char*)> g_statusFn =
    [](const char* m) { printf("[glwgpu] %s\n", m); };
void statusf(const char* fmt, ...) {
  char b[1024]; va_list ap; va_start(ap, fmt);
  vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
  if (g_statusFn) g_statusFn(b);
}
struct FailState { GLenum err = GL_NO_ERROR; };
FailState& FS() { static FailState s; return s; }
void setErr(GLenum code, const char* msg) {
  FS().err = code;
  // Rate-limit identical messages: engine error paths (unsupported caps,
  // combine sources) fire per draw and printf+console dominated frame time.
  static std::unordered_map<std::string,int> seen;
  int n = ++seen[msg];
  if (n>3 && (n%1000)!=0) return;
  statusf("gl-error 0x%04x: %s", code, msg);
}
bool unsupported(const char* what) {
  char b[256]; snprintf(b, sizeof b, "unsupported (T1): %s", what);
  setErr(GL_INVALID_ENUM, b); return false;
}

// ------------------------------------------------------------ math (col-major)
struct Mat4 { float m[16]; };
Mat4 identityM() { Mat4 r{}; r.m[0]=r.m[5]=r.m[10]=r.m[15]=1.f; return r; }
Mat4 mulM(const Mat4& a, const Mat4& b) { // a*b
  Mat4 r{};
  for (int c=0;c<4;c++) for (int row=0;row<4;row++) {
    float s=0; for (int k=0;k<4;k++) s += a.m[k*4+row]*b.m[c*4+k];
    r.m[c*4+row]=s;
  }
  return r;
}
void xform(const Mat4& M, const float v[4], float o[4]) {
  for (int r=0;r<4;r++) { float s=0; for (int c=0;c<4;c++) s+=M.m[c*4+r]*v[c]; o[r]=s; }
}
// GL clip z in [-1,1] -> REVERSED WebGPU depth [0,1]: z' = 0.5*w - 0.5*z
// (row op). Reversed-Z gives Depth24Plus float far better precision at
// grazing far depths than the direct mapping (shadow-volume acne bands
// along plate edges were precision flips there). Depth funcs/clear/bias
// are inverted to match (see mapDepthFuncRev).
Mat4 toWebGPUProj(const Mat4& p) {
  Mat4 r=p;
  for (int c=0;c<4;c++) r.m[c*4+2] = 0.5f*p.m[c*4+3] - 0.5f*p.m[c*4+2];
  return r;
}
void normalMatrixOf(const Mat4& mv, float out16[16]) {
  // Inverse-transpose of upper 3x3, embedded in a col-major mat4.
  // Work row-major: mf[r*3+c] = M[r][c]. inv = adjugate/det (row-major flat).
  // inverse-transpose IT[r][c] = inv[c][r]; col-major out[c*4+r] = IT[r][c] = inv[c*3+r].
  float mf[9];
  for (int c=0;c<3;c++) for (int r=0;r<3;r++) mf[r*3+c]=mv.m[c*4+r];
  float det = mf[0]*(mf[4]*mf[8]-mf[5]*mf[7]) - mf[1]*(mf[3]*mf[8]-mf[5]*mf[6])
            + mf[2]*(mf[3]*mf[7]-mf[4]*mf[6]);
  float inv[9];
  if (fabsf(det) < 1e-12f) { memcpy(inv, mf, sizeof mf); }
  else {
    float f = 1.f/det;
    inv[0]=(mf[4]*mf[8]-mf[5]*mf[7])*f; inv[1]=(mf[2]*mf[7]-mf[1]*mf[8])*f; inv[2]=(mf[1]*mf[5]-mf[2]*mf[4])*f;
    inv[3]=(mf[5]*mf[6]-mf[3]*mf[8])*f; inv[4]=(mf[0]*mf[8]-mf[2]*mf[6])*f; inv[5]=(mf[2]*mf[3]-mf[0]*mf[5])*f;
    inv[6]=(mf[3]*mf[7]-mf[4]*mf[6])*f; inv[7]=(mf[1]*mf[6]-mf[0]*mf[7])*f; inv[8]=(mf[0]*mf[4]-mf[1]*mf[3])*f;
  }
  memset(out16, 0, 64);
  for (int c=0;c<3;c++) for (int r=0;r<3;r++) out16[c*4+r] = inv[c*3+r];
  out16[15]=1.f;
}

// ------------------------------------------------------------ state
struct Light {
  float posEye[4] = {0,0,1,0};        // eye space (GL: modelview at glLightfv time)
  float ambient[4] = {0,0,0,1};
  float diffuse[4] = {0,0,0,1};
  float specular[4] = {0,0,0,1};
  float kc=1.f, kl=0.f, kq=0.f;       // T2 attenuation
  float spotDirEye[4] = {0,0,-1,0};   // eye space dir (w=0), transformed at set time
  float spotExp=0.f, spotCutCos= -1.f; // cos(cutoff); -1 => >=90deg i.e. no cone test path1
  bool enabled = false;
};
// T2 texgen per coord (S,T,R,Q = 0..3)
struct TexGenCoord {
  bool enabled=false; GLenum mode=GL_EYE_LINEAR;
  float eyePlane[4]={0,0,0,0}, objPlane[4]={0,0,0,0};
};
struct TexUnit {
  bool enabled2D = false;
  GLenum envMode = GL_MODULATE;
  float envColor[4] = {0,0,0,1};
  GLuint bound = 0;
  // T2 GL_COMBINE (defaults per GL spec: RGB REPLACE? spec defaults:
  // COMBINE_RGB=MODULATE? Actually default TEXTURE_ENV_MODE=MODULATE; for
  // COMBINE defaults: COMBINE_RGB=GL_MODULATE, COMBINE_ALPHA=GL_MODULATE,
  // SOURCE0=PREVIOUS? (GL defaults: ARG0=PREVIOUS? we set MODULATE-friendly:
  // SRC0=PREVIOUS, SRC1=TEXTURE, OPERANDS=SRC_COLOR/SRC_ALPHA, scales=1,bias=0)
  GLenum combRGB=GL_MODULATE, combAlpha=GL_MODULATE;
  GLenum srcRGB[3]={GL_PREVIOUS,GL_TEXTURE,GL_CONSTANT};
  GLenum srcAlpha[3]={GL_PREVIOUS,GL_TEXTURE,GL_CONSTANT};
  GLenum opRGB[3]={GL_SRC_COLOR,GL_SRC_COLOR,GL_SRC_ALPHA};
  GLenum opAlpha[3]={GL_SRC_ALPHA,GL_SRC_ALPHA,GL_SRC_ALPHA};
  float rgbScale=1.f, alphaScale=1.f, rgbBias=0.f, alphaBias=0.f;
  TexGenCoord tg[4];
  TexUnit(){ // GL texgen plane defaults: eye=(identity rows) obj same (documented assumption; Ogre sets explicitly where it matters)
    float I[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    for(int i=0;i<4;i++){ memcpy(tg[i].eyePlane,I[i],16); memcpy(tg[i].objPlane,I[i],16); }
  }
};
// T2 fog state
struct FogState {
  bool enabled=false; GLenum mode=GL_EXP; float color[4]={0,0,0,0};
  float density=1.f, start=0.f, end=1.f;
};
// T2 NV combiner subset storage
struct NVInput { GLenum src=GL_DISCARD_NV; GLenum mapping=GL_UNSIGNED_IDENTITY_NV;
  GLenum component=GL_RGB; GLenum bias=0; GLenum scale=0; float scaleX=1.f, biasX=0.f; bool set=false; }; // scale/bias 0 sentinel = x1 / +0
struct NVStageIn { NVInput in[3]; GLenum abDot=GL_FALSE, abDisc=GL_FALSE, cdDisc=GL_TRUE,
  cdDot=GL_FALSE, cdMux=GL_FALSE; float biasX=0.f, scaleX=1.f; };
struct NVState {
  bool enabled=false;
  NVStageIn st[2]; NVInput finRGB[2], finAlpha[2]; // final combiner A/B
  float constColor[2][4]={{1,1,1,1},{0,0,0,1}};
  int numStages=1;
  NVState(){ // defaults: stage passthrough-ish (previous) — only used when enabled
    for(int s=0;s<2;s++){ st[s].in[0].src=GL_PREVIOUS; st[s].in[0].set=true; }
    finRGB[0].src=GL_PREVIOUS; finAlpha[0].src=GL_PREVIOUS;
  }
};
struct MatStack { std::vector<Mat4> st; size_t cap; };
struct Attrib {
  bool enabled = false; int size = 4; GLenum type = GL_FLOAT;
  int stride = 0;                 // bytes, 0=tight
  const void* clientPtr = nullptr;
  GLuint buffer = 0;              // VBO captured at *Pointer call (0=client)
  uint64_t offset = 0;            // byte offset into buffer
};
struct State {
  // raster/misc
  GLint vpX=0, vpY=0; GLsizei vpW=0, vpH=0; bool vpSet=false;
  GLint scX=0, scY=0; GLsizei scW=0, scH=0;
  float clearColor[4] = {0,0,0,0}; float clearDepth = 1.f; GLint clearStencil = 0;
  bool colorMaskR=true,colorMaskG=true,colorMaskB=true,colorMaskA=true;
  bool depthMask=true; GLenum depthFunc = GL_LESS;
  bool capDepthTest=false, capCull=false, capLighting=false, capBlend=false,
       capAlphaTest=false, capNormalize=false, capPolyOffsetFill=false, capScissor=false;
  // T3: stencil state (front/back separately, as GL)
  bool capStencil=false;
  GLenum stFunc[2]={GL_ALWAYS,GL_ALWAYS};
  GLint  stRef[2]={0,0};
  GLuint stReadMask[2]={0xFFFFFFFFu,0xFFFFFFFFu}, stWriteMask[2]={0xFFFFFFFFu,0xFFFFFFFFu};
  GLenum stFail[2]={GL_KEEP,GL_KEEP}, stDpFail[2]={GL_KEEP,GL_KEEP}, stDpPass[2]={GL_KEEP,GL_KEEP};
  GLint packAlign=4, packRowLength=0;
  // T3: currently bound framebuffers (0 = default); draw = render target,
  // read = glReadPixels/glBlitFramebuffer/glCopyTexSubImage2D source.
  GLuint boundFbo=0, readFbo=0;
  // T5: immediate mode (Ogre 2D/font paths) + client texture unit + raster pos.
  bool imActive=false; GLenum imMode=0;
  std::vector<float> imPos, imCol, imNrm;
  std::vector<float> imUV[GLW_MAX_TEXTURE_UNITS];
  float curUV[GLW_MAX_TEXTURE_UNITS][3] = {{0,0,0},{0,0,0},{0,0,0},{0,0,0}};
  float curNrm[3] = {0,0,1};
  int clientActiveUnit = 0;
  GLfloat rasterPos[4] = {0,0,0,1};
  GLenum blendSrcRGB=GL_ONE, blendDstRGB=GL_ZERO, blendSrcA=GL_ONE, blendDstA=GL_ZERO;
  float blendConst[4] = {0,0,0,1};
  float clipPlane[6][4] = {{0,0,-1,0},{0,0,-1,0},{0,0,-1,0},{0,0,-1,0},{0,0,-1,0},{0,0,-1,0}}; // GL default plane equation
  bool capClip[6] = {false,false,false,false,false,false};
  GLint unpackRowLength = 0, unpackSkipPixels = 0, unpackSkipRows = 0;
  GLenum blendEqRGB=GL_FUNC_ADD, blendEqA=GL_FUNC_ADD;
  GLenum alphaFunc = GL_GREATER; float alphaRef = 0.f;
  float polyFactor=0.f, polyUnits=0.f;
  GLenum frontFace = GL_CCW, cullFace = GL_BACK;
  GLenum shade = GL_SMOOTH;
  // color/lighting
  float curColor[4] = {1,1,1,1};
  Light lights[GLW_MAX_LIGHTS];
  float matAmbient[4]={0.2f,0.2f,0.2f,1}, matDiffuse[4]={0.8f,0.8f,0.8f,1},
        matSpecular[4]={0,0,0,1}, matEmission[4]={0,0,0,1}; float shininess=0.f;
  float modelAmbient[4]={0.2f,0.2f,0.2f,1};
  // matrices: 0 MV, 1 PROJ, 2..5 TEXTURE per unit (T2 per-unit stacks)
  MatStack stacks[2+GLW_MAX_TEXTURE_UNITS] = {{{identityM()},32},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8},{{identityM()},8}};
  int curStackMode = 0; // 0 MV 1 PROJ 2 TEX(active unit)
  // T2
  FogState fog;
  bool capColorMaterial=false; GLenum colorMaterialMode=GL_AMBIENT_AND_DIFFUSE;
  bool capLocalViewer=false; // GL default: viewer at infinity (V=(0,0,1) in eye space)
  bool sepSpec=false; // GL_LIGHT_MODEL_COLOR_CONTROL == GL_SEPARATE_SPECULAR_COLOR (Ogre sets it; gl4es splits spec to secondary color)
  NVState nv;
  // textures
  TexUnit units[GLW_MAX_TEXTURE_UNITS];
  int activeUnit = 0;
  GLint unpackAlign = 4;
  // attribs: 0 pos 1 normal 2 color 3+u texcoord of unit u (loc == index)
  Attrib att[3+GLW_MAX_TEXTURE_UNITS];
  GLuint boundArrayBuf = 0, boundElemBuf = 0;
  // frame
  bool inFrame=false; GLenum frameClearMask=0;
  State() {
    lights[0].diffuse[0]=lights[0].diffuse[1]=lights[0].diffuse[2]=1.f;
    lights[0].specular[0]=lights[0].specular[1]=lights[0].specular[2]=1.f;
  }
};
State& S() { static State s; return s; }
MatStack& curStackObj() {
  State& s=S(); int idx = s.curStackMode==0?0 : s.curStackMode==1?1 : 2+s.activeUnit;
  return s.stacks[idx];
}
Mat4& curMat() { return curStackObj().st.back(); }
Mat4& texMatOf(int u) { return S().stacks[2+u].st.back(); }

// ------------------------------------------------------------ objects
struct TexLevel { int w=0,h=0; std::vector<uint8_t> rgba; };
struct TexObj {
  int w=0,h=0; std::map<int,TexLevel> levels;
  GLenum wrapS=GL_REPEAT, wrapT=GL_REPEAT, mag=GL_LINEAR, minf=GL_NEAREST_MIPMAP_LINEAR;
  bool genMipParam=false, wantMips=false, mipsStale=false; // mipsStale: GPU mip chain must be regenerated from level 0 at next upload
  int maxLevelParam=1000000, baseLevelParam=0;
  float maxAniso=1.f;
  WGPUTexture gpu=nullptr; WGPUTextureView view=nullptr; WGPUSampler sampler=nullptr;
  int gpuW=0,gpuH=0,gpuMips=0; bool samplerDirty=true, gpuDirty=true;
  // T3: GPU texture holds rendered content (FBO/blit target) — never overwrite
  // it with the stale CPU shadow. Cleared by any CPU-side image update.
  bool gpuAuthoritative=false;
  // T3: texture is a depth (depth24plus-stencil8) texture, not RGBA8.
  bool isDepth=false;
};
struct BufObj { std::vector<uint8_t> shadow; WGPUBuffer gpu=nullptr; };
// T3: framebuffer / renderbuffer objects (GL-style logical attachments; the
// GPU textures are materialised lazily at pass begin).
struct RbObj { GLenum fmt=0; int w=0, h=0; };
struct FboObj {
  GLuint colorTex=0, depthTex=0, depthRb=0;   // stencil shares the depth attachment
  int w=0, h=0;
  WGPUTexture gpuDepth=nullptr; WGPUTextureView gpuDepthView=nullptr;
  int gpuDepthW=0, gpuDepthH=0;
};
std::map<GLuint,TexObj>& texMap() { static std::map<GLuint,TexObj> m; return m; }
std::map<GLuint,BufObj>& bufMap() { static std::map<GLuint,BufObj> m; return m; }
std::map<GLuint,FboObj>& fboMap() { static std::map<GLuint,FboObj> m; return m; }
std::map<GLuint,RbObj>& rbMap() { static std::map<GLuint,RbObj> m; return m; }
GLuint g_nextTex=1, g_nextBuf=1, g_nextFbo=1, g_nextRb=1;

// ------------------------------------------------------------ wgpu globals
WGPUInstance g_inst=nullptr; WGPUSurface g_surf=nullptr; WGPUAdapter g_adapt=nullptr;
WGPUDevice g_dev=nullptr; WGPUQueue g_queue=nullptr;
WGPUTextureFormat g_surfFmt = WGPUTextureFormat_Undefined;
// T3: depth24plus-stencil8 everywhere (same 24-bit depth precision as the T1
// Depth24Plus; adds the stencil aspect the shadow-volume passes need).
const WGPUTextureFormat kDepthFmt = WGPUTextureFormat_Depth24PlusStencil8;
bool g_ready=false, g_failed=false;
int g_uncaptured=0;
std::string g_selector = "#canvas";
WGPUTexture g_depthTex=nullptr; WGPUTextureView g_depthView=nullptr;
uint32_t g_depthW=0, g_depthH=0; // depth texture's own size (callers mutate g_canvasW before ensureDepth)
uint32_t g_canvasW=0, g_canvasH=0;
WGPUBindGroupLayout g_bgl=nullptr; WGPUPipelineLayout g_pl=nullptr;
WGPUTexture g_dummyTex=nullptr; WGPUTextureView g_dummyView=nullptr; WGPUSampler g_dummySamp=nullptr;
// frame encoder/pass + per-frame resources released after submit
WGPUCommandEncoder g_enc=nullptr; WGPURenderPassEncoder g_pass=nullptr;
// PERF: last-set pass state (reset in ensurePass when a pass begins) to skip
// redundant encoder calls on consecutive same-state draws.
WGPURenderPipeline g_lastPipe=nullptr;
WGPUBuffer g_lastSlotBuf[3+40]={}; int g_lastSlotCount=0;
WGPUBuffer g_lastIdxBuf=nullptr; WGPUIndexFormat g_lastIdxFmt=WGPUIndexFormat_Undefined; uint64_t g_lastIdxOff=~0ull;
uint32_t g_lastStencilRef=0xFFFFFFFFu;
// a released WGPUBuffer's address can be reused by the next createBuffer: drop buffer trackers
void vbTrackReset() { g_lastSlotCount=0; g_lastIdxBuf=nullptr; g_lastIdxOff=~0ull; }
float g_lastBlendConst[4]={0,0,0,0}; bool g_blendConstValid=false; // SetBlendConstant is per-draw validation-expensive; set only on change (was ~500ms/12s profile)
WGPUTexture g_frameTex=nullptr; WGPUTextureView g_frameView=nullptr;
std::vector<WGPUBuffer> g_frameBufs; std::vector<WGPUBindGroup> g_frameBGs;
std::unordered_map<uint64_t,WGPURenderPipeline> g_pipeCache;
std::unordered_map<uint64_t,std::string> g_shaderCache;
std::unordered_map<uint64_t,WGPUBindGroup> g_bgCache; // cleared when any texture view/sampler is recreated
WGPUBindGroup g_lastBg=nullptr; uint32_t g_lastDynOff=0; // PERF: skip SetBindGroup when bg+offset unchanged (reset per pass + on clear: pointer reuse)
void bgCacheClear() { for (auto&kv:g_bgCache) wgpuBindGroupRelease(kv.second); g_bgCache.clear(); g_lastBg=nullptr; }

EM_JS(void, jsCanvasSize, (const char* sel, uint32_t* w, uint32_t* h), {
  // The engine owns canvas sizing (BrowserWindow::resize ->
  // emscripten_set_canvas_element_size with the rbxCanvasCss size in CSS px,
  // which sets both backing store and CSS size). Report the backing store
  // as-is: forcing clientWidth*dpr here made the surface larger than the
  // engine viewport on DPR>1 displays (image shrunk into a corner), and
  // mutating c.width fought the engine/postfx sizing on every frame.
  const c = document.querySelector(UTF8ToString(sel));
  if (!c) { HEAPU32[w>>2]=960; HEAPU32[h>>2]=640; return; }
  HEAPU32[w>>2]=Math.max(1,c.width||960); HEAPU32[h>>2]=Math.max(1,c.height||640);
});

void configureSurface(uint32_t w, uint32_t h) {
  if (!w||!h||!g_dev) return;
  WGPUTextureUsage usage = WGPUTextureUsage_RenderAttachment;
  // T3: glReadPixels/glBlitFramebuffer may source the default framebuffer.
  if (g_adapt && g_surf) {
    WGPUSurfaceCapabilities caps{};
    if (wgpuSurfaceGetCapabilities(g_surf,g_adapt,&caps)==WGPUStatus_Success) {
      if (caps.usages & WGPUTextureUsage_CopySrc) usage |= WGPUTextureUsage_CopySrc;
      wgpuSurfaceCapabilitiesFreeMembers(caps);
    }
  }
  WGPUSurfaceConfiguration cfg = WGPU_SURFACE_CONFIGURATION_INIT;
  cfg.device=g_dev; cfg.format=g_surfFmt; cfg.usage=usage;
  cfg.width=w; cfg.height=h; cfg.alphaMode=WGPUCompositeAlphaMode_Auto;
  cfg.presentMode=WGPUPresentMode_Fifo;
  wgpuSurfaceConfigure(g_surf,&cfg);
}
void ensureDepth(uint32_t w, uint32_t h) {
  if (g_depthTex && g_depthW==w && g_depthH==h) return;
  if (g_depthView) wgpuTextureViewRelease(g_depthView);
  if (g_depthTex) { wgpuTextureDestroy(g_depthTex); wgpuTextureRelease(g_depthTex); }
  WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
  td.label = WGPUStringView{"glwgpu-depth", WGPU_STRLEN};
  td.usage = WGPUTextureUsage_RenderAttachment; td.dimension = WGPUTextureDimension_2D;
  td.size = WGPUExtent3D{w,h,1}; td.format = kDepthFmt; td.mipLevelCount=1; td.sampleCount=1;
  g_depthTex = wgpuDeviceCreateTexture(g_dev,&td);
  g_depthView = wgpuTextureCreateView(g_depthTex,nullptr);
  g_depthW=w; g_depthH=h;
}

void onDeviceReady() {
  g_queue = wgpuDeviceGetQueue(g_dev);
  WGPUSurfaceCapabilities caps{};
  if (wgpuSurfaceGetCapabilities(g_surf,g_adapt,&caps)!=WGPUStatus_Success || caps.formatCount==0) {
    statusf("GetCapabilities failed"); g_failed=true; return;
  }
  // MUST prefer the non-sRGB unorm format for 1:1 parity with the WebGL1
  // drawing buffer (an *UnormSrgb canvas would gamma-shift every mid-tone in
  // hardware). Enum check (this header): BGRA8Unorm=0x1B=27, BGRA8UnormSrgb=28.
  // NOTE: the T0 spike README mislabels enum 27 as Srgb; 27 is non-sRGB, so
  // T1 already ran non-sRGB by accident (formats[0]). Now explicit + logged.
  g_surfFmt = caps.formats[0];
  for (size_t i=0;i<caps.formatCount;i++)
    if (caps.formats[i]==WGPUTextureFormat_BGRA8Unorm) { g_surfFmt=caps.formats[i]; break; }
  statusf("surface format enum=%d %s (count=%zu)%s", (int)g_surfFmt,
          g_surfFmt==WGPUTextureFormat_BGRA8Unorm?"BGRA8Unorm(non-sRGB)":
          g_surfFmt==WGPUTextureFormat_BGRA8UnormSrgb?"BGRA8UnormSrgb(WARN)":"other",
          caps.formatCount, g_surfFmt==WGPUTextureFormat_BGRA8UnormSrgb?" WARNING srgb surface":"");
  wgpuSurfaceCapabilitiesFreeMembers(caps);
  uint32_t w=960,h=640; jsCanvasSize(g_selector.c_str(),&w,&h);
  g_canvasW=w; g_canvasH=h; // ensureDepth compares against this
  configureSurface(w,h); ensureDepth(w,h);
  // canonical bind-group layout (T2, GLW_MAX_TEXTURE_UNITS units): 0 uniform,
  // then per unit texture/sampler pairs at bindings 1+2u / 2+2u. Unused slots
  // get the dummy.
  WGPUBindGroupLayoutEntry e[1+2*GLW_MAX_TEXTURE_UNITS]{};
  e[0].binding=0; e[0].visibility=WGPUShaderStage_Vertex|WGPUShaderStage_Fragment;
  e[0].buffer.type=WGPUBufferBindingType_Uniform;
  e[0].buffer.hasDynamicOffset=1; // per-draw uniform arena offsets (bind-group cache hits across draws)
  e[0].buffer.minBindingSize=2560; // == kUniformFloats*4 (defined below)
  for (int i=0;i<GLW_MAX_TEXTURE_UNITS;i++) {
    e[1+i*2].binding=1+i*2; e[1+i*2].visibility=WGPUShaderStage_Fragment;
    e[1+i*2].texture.sampleType=WGPUTextureSampleType_Float;
    e[1+i*2].texture.viewDimension=WGPUTextureViewDimension_2D;
    e[2+i*2].binding=2+i*2; e[2+i*2].visibility=WGPUShaderStage_Fragment;
    e[2+i*2].sampler.type=WGPUSamplerBindingType_Filtering;
  }
  WGPUBindGroupLayoutDescriptor bd = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
  bd.label=WGPUStringView{"glwgpu-bgl",WGPU_STRLEN}; bd.entryCount=1+2*GLW_MAX_TEXTURE_UNITS; bd.entries=e;
  g_bgl = wgpuDeviceCreateBindGroupLayout(g_dev,&bd);
  const WGPUBindGroupLayout lays[1]={g_bgl};
  WGPUPipelineLayoutDescriptor pd = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
  pd.label=WGPUStringView{"glwgpu-pl",WGPU_STRLEN}; pd.bindGroupLayoutCount=1; pd.bindGroupLayouts=lays;
  g_pl = wgpuDeviceCreatePipelineLayout(g_dev,&pd);
  // dummy 1x1 white texture+sampler for unbound/unused slots
  {
    WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
    td.usage=WGPUTextureUsage_TextureBinding|WGPUTextureUsage_CopyDst;
    td.dimension=WGPUTextureDimension_2D; td.size=WGPUExtent3D{1,1,1};
    td.format=WGPUTextureFormat_RGBA8Unorm; td.mipLevelCount=1; td.sampleCount=1;
    g_dummyTex = wgpuDeviceCreateTexture(g_dev,&td);
    uint8_t px[4]={255,255,255,255};
    WGPUTexelCopyTextureInfo dst{}; dst.texture=g_dummyTex; dst.aspect=WGPUTextureAspect_All;
    WGPUTexelCopyBufferLayout lay{}; lay.bytesPerRow=256; lay.rowsPerImage=1;
    WGPUExtent3D ws{1,1,1};
    // bytesPerRow min 256: pad row
    std::vector<uint8_t> padded(256,0); memcpy(padded.data(),px,4);
    wgpuQueueWriteTexture(g_queue,&dst,padded.data(),padded.size(),&lay,&ws);
    g_dummyView = wgpuTextureCreateView(g_dummyTex,nullptr);
    WGPUSamplerDescriptor sd = WGPU_SAMPLER_DESCRIPTOR_INIT;
    sd.addressModeU=sd.addressModeV=sd.addressModeW=WGPUAddressMode_ClampToEdge;
    sd.magFilter=WGPUFilterMode_Linear; sd.minFilter=WGPUFilterMode_Linear;
    sd.mipmapFilter=WGPUMipmapFilterMode_Nearest;
    g_dummySamp = wgpuDeviceCreateSampler(g_dev,&sd);
  }
  g_ready=true; statusf("ready");
}

void onReqAdapter(WGPURequestAdapterStatus st, WGPUAdapter ad, WGPUStringView msg, void*, void*) {
  if (st!=WGPURequestAdapterStatus_Success||!ad) {
    statusf("requestAdapter failed status=%d msg=%.*s",(int)st,(int)msg.length,msg.data?msg.data:"");
    g_failed=true; return;
  }
  g_adapt=ad;
  { // Surface adapter identity in logs: a CPU (SwiftShader) fallback here is
    // the difference between hardware rasterization and ~10x slower software
    // raster contending with translator CPU work. Requested HighPerformance
    // with forceFallbackAdapter=false (INIT default) above, so anything but
    // Discrete/Integrated GPU means the platform offered no hardware device.
    WGPUAdapterInfo ai=WGPU_ADAPTER_INFO_INIT;
    if (wgpuAdapterGetInfo(ad,&ai)==WGPUStatus_Success) {
      auto sv=[](WGPUStringView s, char* buf, size_t cap){ size_t n=s.data&&s.length?s.length:0; if(n>=cap)n=cap-1; if(s.data&&n)memcpy(buf,s.data,n); buf[n]=0; };
      char ven[64]={0}, arc[64]={0}, dev[128]={0};
      sv(ai.vendor,ven,sizeof(ven)); sv(ai.architecture,arc,sizeof(arc)); sv(ai.device,dev,sizeof(dev));
      statusf("adapter type=%d backend=%d vendorID=0x%x deviceID=0x%x vendor=%s arch=%s device=%s",
        (int)ai.adapterType,(int)ai.backendType,ai.vendorID,ai.deviceID,ven,arc,dev);
      if (ai.adapterType==WGPUAdapterType_CPU)
        statusf("WARNING: CPU (software) WebGPU adapter - hardware GPU unavailable, expect low fps");
    } else statusf("adapterGetInfo failed");
  }
  WGPUDeviceDescriptor dd = WGPU_DEVICE_DESCRIPTOR_INIT;
  dd.label=WGPUStringView{"glwgpu-device",WGPU_STRLEN};
  dd.uncapturedErrorCallbackInfo.callback =
    [](WGPUDevice const*, WGPUErrorType t, WGPUStringView m, void*, void*) {
      // Rate-limit: a single invalid pipeline otherwise spams one error per
      // draw (thousands/sec, tanking fps and burying the root-cause message).
      int n = ++g_uncaptured;
      if (n>5 && (n%1000)!=0) return;
      char b[1024]; snprintf(b,sizeof b,"UNCAUGHT device error type=%d: %.*s",(int)t,(int)m.length,m.data?m.data:"");
      if (g_statusFn) g_statusFn(b);
    };
  dd.deviceLostCallbackInfo.mode=WGPUCallbackMode_AllowSpontaneous;
  dd.deviceLostCallbackInfo.callback =
    [](WGPUDevice const*, WGPUDeviceLostReason r, WGPUStringView m, void*, void*) {
      char b[1024]; snprintf(b,sizeof b,"device lost reason=%d: %.*s",(int)r,(int)m.length,m.data?m.data:"");
      if (g_statusFn) g_statusFn(b); g_failed=true;
    };
  WGPURequestDeviceCallbackInfo cb = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
  cb.mode=WGPUCallbackMode_AllowSpontaneous;
  cb.callback=[](WGPURequestDeviceStatus s2, WGPUDevice d, WGPUStringView m, void*, void*) {
    if (s2!=WGPURequestDeviceStatus_Success||!d) {
      statusf("requestDevice failed status=%d msg=%.*s",(int)s2,(int)m.length,m.data?m.data:"");
      g_failed=true; return;
    }
    g_dev=d; onDeviceReady();
  };
  wgpuAdapterRequestDevice(ad,&dd,cb);
}

// ------------------------------------------------------------ textures (GPU)
TexObj* getTex(GLuint id) { auto&m=texMap(); auto it=m.find(id); return it==m.end()?nullptr:&it->second; }
TexObj& activeTexObj() {
  GLuint id=S().units[S().activeUnit].bound;
  if (!id) { id=g_nextTex++; texMap()[id]=TexObj{}; S().units[S().activeUnit].bound=id; }
  auto&m=texMap(); if (!m.count(id)) m[id]=TexObj{};
  return m[id];
}
// PERF: samplers are content-keyed and never released (bounded by distinct GL param
// combos), so t.sampler is a borrowed handle and sampler changes need no bgCacheClear.
std::unordered_map<uint64_t,WGPUSampler> g_sampCache;
WGPUSampler ensureSampler(TexObj& t) {
  if (t.sampler && !t.samplerDirty) return t.sampler;
  auto addr=[](GLenum w){ if(w==GL_CLAMP||w==GL_CLAMP_TO_EDGE||w==GL_CLAMP_TO_BORDER) return WGPUAddressMode_ClampToEdge;
    if(w==GL_MIRRORED_REPEAT) return WGPUAddressMode_MirrorRepeat; return WGPUAddressMode_Repeat; };
  WGPUFilterMode mag = t.mag==GL_NEAREST?WGPUFilterMode_Nearest:WGPUFilterMode_Linear;
  WGPUFilterMode minf=WGPUFilterMode_Nearest; WGPUMipmapFilterMode mip=WGPUMipmapFilterMode_Nearest;
  bool mips=(t.minf>=GL_NEAREST_MIPMAP_NEAREST&&t.minf<=GL_LINEAR_MIPMAP_LINEAR);
  if (t.minf==GL_LINEAR) minf=WGPUFilterMode_Linear;
  else if (t.minf==GL_NEAREST) minf=WGPUFilterMode_Nearest;
  else { minf = (t.minf==GL_LINEAR_MIPMAP_NEAREST||t.minf==GL_LINEAR_MIPMAP_LINEAR)?WGPUFilterMode_Linear:WGPUFilterMode_Nearest;
         mip = (t.minf==GL_NEAREST_MIPMAP_LINEAR||t.minf==GL_LINEAR_MIPMAP_LINEAR)?WGPUMipmapFilterMode_Linear:WGPUMipmapFilterMode_Nearest; }
  WGPUSamplerDescriptor sd=WGPU_SAMPLER_DESCRIPTOR_INIT;
  sd.addressModeU=addr(t.wrapS); sd.addressModeV=addr(t.wrapT); sd.addressModeW=WGPUAddressMode_Repeat;
  sd.magFilter=mag; sd.minFilter=minf; sd.mipmapFilter=mip;
  sd.lodMinClamp=0.f; sd.lodMaxClamp=mips?(float)std::min(t.maxLevelParam,31):0.f;
  sd.maxAnisotropy = mips ? (uint16_t)std::max(1.0f, std::min(16.f, t.maxAniso)) : 1;
  uint64_t sk=(uint64_t)sd.addressModeU | (uint64_t)sd.addressModeV<<4 | (uint64_t)sd.magFilter<<8 |
      (uint64_t)sd.minFilter<<12 | (uint64_t)sd.mipmapFilter<<16 | (uint64_t)sd.maxAnisotropy<<20 | (uint64_t)(uint32_t)sd.lodMaxClamp<<40;
  auto sit=g_sampCache.find(sk);
  if (sit!=g_sampCache.end()) t.sampler=sit->second;
  else { t.sampler=wgpuDeviceCreateSampler(g_dev,&sd); g_sampCache[sk]=t.sampler; }
  t.samplerDirty=false;
  return t.sampler;
}
int fullChain(int w,int h){ int n=1,m=std::max(w,h); while(m>1){m>>=1;n++;} return n; }
uint32_t align256(uint32_t v){ return (v+255u)&~255u; }
// GPU mip generation: 2x2 box downsample blits (textureLoad taps) replacing
// the former CPU genMipChain loop. Levels with CPU data are written as-is;
// missing levels are blitted from the previous level in one encoder.
static WGPURenderPipeline g_mipPipe=nullptr; static WGPUBindGroupLayout g_mipBgl=nullptr; static bool g_mipInit=false, g_mipInitFailed=false;
static bool ensureMipBlit() {
  if (g_mipInit) return !g_mipInitFailed;
  g_mipInit=true;
  const char* wgsl =
    "@group(0) @binding(0) var srcTex: texture_2d<f32>;\n"
    "@vertex fn vsMain(@builtin(vertex_index) vi: u32) -> @builtin(position) vec4<f32> {\n"
    "  var p = array<vec2<f32>,3>(vec2<f32>(-1.0,-1.0), vec2<f32>(3.0,-1.0), vec2<f32>(-1.0,3.0));\n"
    "  return vec4<f32>(p[vi], 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fsMain(@builtin(position) pos: vec4<f32>) -> @location(0) vec4<f32> {\n"
    "  let dims = textureDimensions(srcTex);\n"
    "  let base = vec2<i32>(pos.xy) * 2;\n"
    "  var acc = vec4<i32>(0);\n"
    "  for (var dy: i32 = 0; dy < 2; dy++) { for (var dx: i32 = 0; dx < 2; dx++) {\n"
    "    let c = clamp(base + vec2<i32>(dx, dy), vec2<i32>(0), vec2<i32>(dims) - vec2<i32>(1));\n"
    "    acc += vec4<i32>(round(textureLoad(srcTex, c, 0) * 255.0));\n"
    "  } }\n"
    "  let avg = (acc + vec4<i32>(2)) / vec4<i32>(4);\n" // integer round-half-up, matching gl4es/ANGLE mip generation (float averaging shifted Thrillville grass by +-2/channel)
    "  return vec4<f32>(avg) / 255.0;\n"
    "}\n";
  WGPUBindGroupLayoutEntry e[1]{};
  e[0].binding=0; e[0].visibility=WGPUShaderStage_Fragment;
  e[0].texture.sampleType=WGPUTextureSampleType_Float; e[0].texture.viewDimension=WGPUTextureViewDimension_2D;
  WGPUBindGroupLayoutDescriptor bd=WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
  bd.label=WGPUStringView{"glwgpu-mip-bgl",WGPU_STRLEN}; bd.entryCount=1; bd.entries=e;
  g_mipBgl=wgpuDeviceCreateBindGroupLayout(g_dev,&bd);
  WGPUPipelineLayoutDescriptor pd=WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
  pd.label=WGPUStringView{"glwgpu-mip-pl",WGPU_STRLEN}; pd.bindGroupLayoutCount=1; { WGPUBindGroupLayout lays[1]={g_mipBgl}; pd.bindGroupLayouts=lays;
    WGPUPipelineLayout pl=wgpuDeviceCreatePipelineLayout(g_dev,&pd);
    WGPUShaderSourceWGSL wsrc=WGPU_SHADER_SOURCE_WGSL_INIT;
    wsrc.code=WGPUStringView{wgsl, WGPU_STRLEN};
    WGPUShaderModuleDescriptor smd=WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    smd.label=WGPUStringView{"glwgpu-mip-shader",WGPU_STRLEN}; smd.nextInChain=&wsrc.chain;
    WGPUShaderModule mod=wgpuDeviceCreateShaderModule(g_dev,&smd);
    WGPURenderPipelineDescriptor rd=WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    rd.label=WGPUStringView{"glwgpu-mip-pipe",WGPU_STRLEN}; rd.layout=pl;
    rd.vertex.module=mod; rd.vertex.entryPoint=WGPUStringView{"vsMain",WGPU_STRLEN};
    rd.primitive.topology=WGPUPrimitiveTopology_TriangleList; rd.primitive.cullMode=WGPUCullMode_None;
    rd.multisample.count=1; rd.multisample.mask=0xFFFFFFFFu;
    WGPUColorTargetState tgt{}; tgt.format=WGPUTextureFormat_RGBA8Unorm; tgt.writeMask=WGPUColorWriteMask_All; tgt.blend=nullptr;
    WGPUFragmentState fs{}; fs.module=mod; fs.entryPoint=WGPUStringView{"fsMain",WGPU_STRLEN};
    fs.targetCount=1; fs.targets=&tgt; rd.fragment=&fs;
    g_mipPipe=wgpuDeviceCreateRenderPipeline(g_dev,&rd);
    wgpuShaderModuleRelease(mod);
    if (pl) wgpuPipelineLayoutRelease(pl);
  }
  if (!g_mipPipe) { g_mipInitFailed=true; return false; }
  return true;
}
static void genMipsGPU(TexObj& t, int mips) {
  if (mips<=1 || t.isDepth || !t.gpu) return;
  if (!ensureMipBlit()) return;
  WGPUCommandEncoder enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
  if (!enc) return;
  for (int lvl=1;lvl<mips;lvl++) {
    if (t.levels.count(lvl)) continue; // CPU level written by upload loop (queued before this submit)
    WGPUTextureViewDescriptor svd=WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    svd.format=WGPUTextureFormat_RGBA8Unorm; svd.dimension=WGPUTextureViewDimension_2D; svd.aspect=WGPUTextureAspect_All;
    svd.baseMipLevel=(uint32_t)(lvl-1); svd.mipLevelCount=1;
    WGPUTextureView sv=wgpuTextureCreateView(t.gpu,&svd);
    WGPUTextureViewDescriptor dvd=WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    dvd.format=WGPUTextureFormat_RGBA8Unorm; dvd.dimension=WGPUTextureViewDimension_2D; dvd.aspect=WGPUTextureAspect_All;
    dvd.baseMipLevel=(uint32_t)lvl; dvd.mipLevelCount=1;
    WGPUTextureView dv=wgpuTextureCreateView(t.gpu,&dvd);
    WGPUBindGroupEntry be{}; be.binding=0; be.textureView=sv;
    WGPUBindGroupDescriptor bgd=WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    bgd.layout=g_mipBgl; bgd.entryCount=1; bgd.entries=&be;
    WGPUBindGroup bg=wgpuDeviceCreateBindGroup(g_dev,&bgd);
    WGPURenderPassColorAttachment col{}; col.view=dv; col.depthSlice=WGPU_DEPTH_SLICE_UNDEFINED; col.loadOp=WGPULoadOp_Clear; col.storeOp=WGPUStoreOp_Store;
    col.clearValue=WGPUColor{0,0,0,0};
    WGPURenderPassDescriptor rp=WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    rp.label=WGPUStringView{"glwgpu-mip-pass",WGPU_STRLEN}; rp.colorAttachmentCount=1; rp.colorAttachments=&col;
    WGPURenderPassEncoder pass=wgpuCommandEncoderBeginRenderPass(enc,&rp);
    wgpuRenderPassEncoderSetPipeline(pass,g_mipPipe);
    wgpuRenderPassEncoderSetBindGroup(pass,0,bg,0,nullptr);
    wgpuRenderPassEncoderDraw(pass,3,1,0,0);
    wgpuRenderPassEncoderEnd(pass); wgpuRenderPassEncoderRelease(pass);
    wgpuBindGroupRelease(bg); wgpuTextureViewRelease(sv); wgpuTextureViewRelease(dv);
  }
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(enc,nullptr); wgpuCommandEncoderRelease(enc);
  wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
}
void uploadTexture(TexObj& t) {
  // Hot-path fast exit: view+sampler exist and neither image nor sampler params changed
  // (TexImage/TexSubImage set gpuDirty; every TexParameteri sets samplerDirty).
  if (t.view && t.gpu && !t.gpuDirty && !t.samplerDirty) return;
  ensureSampler(t);
  auto it0=t.levels.find(0);
  if (it0==t.levels.end()||it0->second.w<=0) { if(t.view){wgpuTextureViewRelease(t.view);bgCacheClear();} t.view=nullptr; t.gpuDirty=true; return; }
  // Mipmapped min filter with an incomplete chain samples undefined (black)
  // levels in WebGPU where WebGL/gl4es would generate them: fill the CPU
  // chain first if the app uploaded only level 0 (or a partial chain).
  bool mipFilter = (t.minf>=GL_NEAREST_MIPMAP_NEAREST&&t.minf<=GL_LINEAR_MIPMAP_LINEAR);
  int fc0 = fullChain(t.w,t.h);
  int haveMax=0; for (auto&kv:t.levels) haveMax=std::max(haveMax,kv.first);
  if (mipFilter && fc0>1 && (haveMax+1)<fc0 && t.baseLevelParam==0 && t.maxLevelParam>0) {
    t.wantMips=true; t.mipsStale=true; // generated on GPU in the upload loop below
  }
  int maxLevel=0; for (auto&kv:t.levels) maxLevel=std::max(maxLevel,kv.first);
  int mips = t.wantMips ? fullChain(t.w,t.h) : std::min(maxLevel+1, fullChain(t.w,t.h));
  if (t.maxLevelParam<1000000) mips=std::min(mips, std::max(1,t.maxLevelParam+1));
  bool recreate = (!t.gpu || t.gpuW!=t.w || t.gpuH!=t.h || t.gpuMips!=mips);
  if (recreate) {
    bgCacheClear(); // cached bind groups reference the old view
    if (t.view){wgpuTextureViewRelease(t.view);t.view=nullptr;}
    if (t.gpu){wgpuTextureDestroy(t.gpu);wgpuTextureRelease(t.gpu);t.gpu=nullptr;}
    WGPUTextureDescriptor td=WGPU_TEXTURE_DESCRIPTOR_INIT;
    td.label=WGPUStringView{"glwgpu-tex",WGPU_STRLEN};
    // T3: always request render/copy usages so a texture can become an FBO
    // attachment (or blit source) later without recreation.
    td.usage=WGPUTextureUsage_TextureBinding|WGPUTextureUsage_CopyDst|
             WGPUTextureUsage_RenderAttachment|WGPUTextureUsage_CopySrc;
    td.dimension=WGPUTextureDimension_2D; td.size=WGPUExtent3D{(uint32_t)t.w,(uint32_t)t.h,1};
    td.format=t.isDepth?kDepthFmt:WGPUTextureFormat_RGBA8Unorm; td.mipLevelCount=(uint32_t)mips; td.sampleCount=1;
    t.gpu=wgpuDeviceCreateTexture(g_dev,&td);
    t.view=wgpuTextureCreateView(t.gpu,nullptr);
    t.gpuW=t.w; t.gpuH=t.h; t.gpuMips=mips;
  }
  // PERF: only (re)write texels when the texture was just (re)created or its
  // CPU content changed (TexImage/TexSubImage/genMipChain set gpuDirty).
  // Writing every level on every draw dominated frame time on real GPUs
  // (~90% of frame in queue.writeTexture, profiled live).
  if (!recreate && !t.gpuDirty) return;
  if (t.gpuAuthoritative) { t.gpuDirty=false; return; }   // rendered content: never overwrite from shadow
  if (t.isDepth) { t.gpuDirty=false; return; }            // depth textures hold rendered content only
  for (auto&kv:t.levels) {
    int lvl=kv.first; if (lvl>=mips) continue;
    TexLevel& L=kv.second;
    int ew=std::max(1,t.w>>lvl), eh=std::max(1,t.h>>lvl);
    if (L.w>ew||L.h>eh) { statusf("tex level %d dims %dx%d exceed mip %dx%d, skipped",lvl,L.w,L.h,ew,eh); continue; }
    uint32_t rowBytes=(uint32_t)L.w*4; uint32_t bpr=align256(rowBytes);
    WGPUTexelCopyTextureInfo dst{}; dst.texture=t.gpu; dst.mipLevel=(uint32_t)lvl;
    dst.origin=WGPUOrigin3D{0,0,0}; dst.aspect=WGPUTextureAspect_All;
    WGPUTexelCopyBufferLayout lay{}; lay.offset=0; lay.bytesPerRow=bpr; lay.rowsPerImage=(uint32_t)L.h;
    WGPUExtent3D ws{(uint32_t)L.w,(uint32_t)L.h,1};
    if (bpr==rowBytes) wgpuQueueWriteTexture(g_queue,&dst,L.rgba.data(),L.rgba.size(),&lay,&ws);
    else {
      std::vector<uint8_t> pad((size_t)bpr*L.h,0);
      for (int y=0;y<L.h;y++) memcpy(pad.data()+(size_t)y*bpr, L.rgba.data()+(size_t)y*rowBytes, rowBytes);
      wgpuQueueWriteTexture(g_queue,&dst,pad.data(),pad.size(),&lay,&ws);
    }
  }
  if ((recreate || t.mipsStale) && mips>1) genMipsGPU(t,mips);
  t.mipsStale=false;
  t.gpuDirty=false;
}
int srcStride(int w,int bpp){ int a=S().unpackAlign; if(a<=0)a=1; int rb=w*bpp; return ((rb+a-1)/a)*a; }
bool convertRows(TexLevel& L,int ox,int oy,int w,int h,GLenum format,GLenum type,const GLvoid* pixels,bool sub) {
  // T5: the font/2D paths use the legacy formats too (ALPHA/LUMINANCE[_ALPHA])
  // plus the packed 16-bit types. Sampling semantics follow the WebGL1 spec
  // exactly (ALPHA expands to (0,0,0,A); LUMINANCE to (L,L,L,255)).
  bool okType = type==GL_UNSIGNED_BYTE || type==GL_UNSIGNED_SHORT_5_6_5 ||
                type==GL_UNSIGNED_SHORT_4_4_4_4 || type==GL_UNSIGNED_SHORT_5_5_5_1 ||
                type==GL_UNSIGNED_INT_8_8_8_8 || type==GL_UNSIGNED_INT_8_8_8_8_REV;
  if (!okType) { char b[96]; snprintf(b,sizeof b,"texel type 0x%x (format 0x%x) unsupported (UBYTE/565/4444/5551/8888)",(unsigned)type,(unsigned)format); setErr(GL_INVALID_ENUM,b); return false; }
  bool packed16 = type==GL_UNSIGNED_SHORT_5_6_5 || type==GL_UNSIGNED_SHORT_4_4_4_4 || type==GL_UNSIGNED_SHORT_5_5_5_1;
  bool packed32 = type==GL_UNSIGNED_INT_8_8_8_8 || type==GL_UNSIGNED_INT_8_8_8_8_REV;
  bool packed = packed16 || packed32;
  if (packed16 && format!=GL_RGBA && format!=GL_RGB) { setErr(GL_INVALID_ENUM,"packed16 texel type needs RGBA/RGB format"); return false; }
  if (packed32 && format!=GL_RGBA && format!=GL_BGRA) { setErr(GL_INVALID_ENUM,"packed32 texel type needs RGBA/BGRA format"); return false; }
  if (format==GL_BGRA && type!=GL_UNSIGNED_BYTE && !packed32) { setErr(GL_INVALID_ENUM,"BGRA needs UBYTE or 8888 type"); return false; }
  int bpp = packed32?4: packed16?2: format==GL_RGBA?4: format==GL_RGB?3: format==GL_BGRA?4: format==GL_LUMINANCE_ALPHA?2: 1;
  int stride=srcStride(w,bpp);
  if (S().unpackRowLength>0) { int a=S().unpackAlign; if(a<=0)a=1; int rb=S().unpackRowLength*bpp; stride=((rb+a-1)/a)*a; }
  const uint8_t* src=(const uint8_t*)pixels;
  if (src) src += (size_t)S().unpackSkipRows*stride + (size_t)S().unpackSkipPixels*bpp;
  for (int y=0;y<h;y++) {
    for (int x=0;x<w;x++) {
      const uint8_t* sp = src ? src + (size_t)y*stride + (size_t)x*bpp : nullptr;
      uint8_t* dp=&L.rgba[((size_t)(oy+y)*L.w+(ox+x))*4];
      if (!sp) { dp[0]=dp[1]=dp[2]=dp[3]=0; continue; }
      if (packed32) {
        // Little-endian memory bytes depend on format order + REV:
        //   BGRA+REV: B G R A   RGBA+REV: R G B A   RGBA: A B G R   BGRA: A R G B
        if (format==GL_BGRA) { dp[0]=sp[2]; dp[1]=sp[1]; dp[2]=sp[0]; dp[3]=sp[3]; }
        else if (type==GL_UNSIGNED_INT_8_8_8_8_REV) { memcpy(dp,sp,4); }
        else { dp[0]=sp[3]; dp[1]=sp[2]; dp[2]=sp[1]; dp[3]=sp[0]; }
      } else if (packed16) {
        uint16_t v=(uint16_t)(sp[0]|(sp[1]<<8));
        if (type==GL_UNSIGNED_SHORT_5_6_5) {
          auto e5=[](uint32_t c){ return (uint8_t)((c<<3)|(c>>2)); };
          auto e6=[](uint32_t c){ return (uint8_t)((c<<2)|(c>>4)); };
          dp[0]=e5((v>>11)&31); dp[1]=e6((v>>5)&63); dp[2]=e5(v&31); dp[3]=255;
        } else if (type==GL_UNSIGNED_SHORT_4_4_4_4) {
          auto e4=[](uint32_t c){ return (uint8_t)(c*17); };
          dp[0]=e4((v>>12)&15); dp[1]=e4((v>>8)&15); dp[2]=e4((v>>4)&15); dp[3]=e4(v&15);
        } else { // 5_5_5_1
          auto e5=[](uint32_t c){ return (uint8_t)((c<<3)|(c>>2)); };
          dp[0]=e5((v>>11)&31); dp[1]=e5((v>>6)&31); dp[2]=e5((v>>1)&31); dp[3]=(v&1)?255:0;
        }
      } else if (format==GL_RGBA) memcpy(dp,sp,4);
      else if (format==GL_RGB) { dp[0]=sp[0];dp[1]=sp[1];dp[2]=sp[2];dp[3]=255; }
      else if (format==GL_ALPHA) { dp[0]=dp[1]=dp[2]=0; dp[3]=sp[0]; }
      else if (format==GL_LUMINANCE) { dp[0]=dp[1]=dp[2]=sp[0]; dp[3]=255; }
      else if (format==GL_LUMINANCE_ALPHA) { dp[0]=dp[1]=dp[2]=sp[0]; dp[3]=sp[1]; }
      else if (format==GL_BGRA) { dp[0]=sp[2]; dp[1]=sp[1]; dp[2]=sp[0]; dp[3]=sp[3]; }
      else { setErr(GL_INVALID_ENUM,"tex format unsupported"); return false; }
    }
  }
  return true;
}

// ------------------------------------------------------------ buffers
static uint32_t g_bufGen=0; static GLuint g_bufCacheId=0; static BufObj* g_bufCachePtr=nullptr; static uint32_t g_bufCacheGen=0xFFFFFFFFu;
BufObj* getBuf(GLuint id){ // PERF: 1-entry memo (consecutive attribs/draws reuse buffers); gen validated vs map mutations
  if (id==g_bufCacheId && g_bufCachePtr && g_bufCacheGen==g_bufGen) return g_bufCachePtr;
  auto&m=bufMap(); auto it=m.find(id); if (it==m.end()) { g_bufCachePtr=nullptr; return nullptr; }
  g_bufCacheId=id; g_bufCachePtr=&it->second; g_bufCacheGen=g_bufGen; return g_bufCachePtr;
}
WGPUBuffer ensureGpuBuf(BufObj& b) {
  if (b.gpu) return b.gpu;
  if (b.shadow.empty()) return nullptr;
  // WebGPU: queue.writeBuffer needs a 4-byte-multiple size, so the GPU buffer
  // is rounded up and the tail zero-padded (GL buffers have no alignment rule).
  size_t sz=b.shadow.size(), asz=(sz+3)&~(size_t)3;
  WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT;
  bd.label=WGPUStringView{"glwgpu-buf",WGPU_STRLEN};
  bd.usage=WGPUBufferUsage_Vertex|WGPUBufferUsage_Index|WGPUBufferUsage_CopyDst;
  bd.size=asz; bd.mappedAtCreation=WGPU_FALSE;
  b.gpu=wgpuDeviceCreateBuffer(g_dev,&bd);
  if (sz==asz) wgpuQueueWriteBuffer(g_queue,b.gpu,0,b.shadow.data(),sz);
  else { std::vector<uint8_t> tmp(asz,0); memcpy(tmp.data(),b.shadow.data(),sz); wgpuQueueWriteBuffer(g_queue,b.gpu,0,tmp.data(),asz); }
  return b.gpu;
}
WGPUBuffer makeScratch(const void* data,size_t bytes,WGPUBufferUsage u,const char* label) {
  WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT;
  size_t asz=((bytes?bytes:1)+3)&~(size_t)3;
  bd.label=WGPUStringView{label,WGPU_STRLEN};
  bd.usage=u|WGPUBufferUsage_CopyDst; bd.size=asz; bd.mappedAtCreation=WGPU_FALSE;
  WGPUBuffer b=wgpuDeviceCreateBuffer(g_dev,&bd);
  if (bytes) {
    if ((bytes&3)==0) wgpuQueueWriteBuffer(g_queue,b,0,data,bytes);
    else { std::vector<uint8_t> tmp(asz,0); memcpy(tmp.data(),data,bytes); wgpuQueueWriteBuffer(g_queue,b,0,tmp.data(),asz); }
  }
  g_frameBufs.push_back(b); return b;
}
// Pooled scratch for client-array spans: contents are rewritten every call
// (changing vertex data stays correct), but each within-frame reuse of the
// same key gets a DISTINCT buffer (the engine rebuilds vertex arrays into
// reused C++ buffers between draws within a frame), cycling slots across
// frames. Queue ordering makes cross-frame slot reuse safe.
uint32_t g_frameSerial = 1;
struct SpanSlot { std::vector<WGPUBuffer> bufs; std::vector<uint64_t> hashes; std::vector<char> claimed; uint32_t frame=0; };
static std::unordered_map<uint64_t,SpanSlot> g_spanPool;
static uint64_t fnv1a(const void* data,size_t bytes) {
  // Internal cache keys only (no persistence across builds): 4 independent
  // FNV streams on 32B blocks for large spans (ILP vs the serial multiply
  // chain; measured span hashing is ~5ms/frame in Thrillville).
  const uint8_t* p=(const uint8_t*)data; size_t i=0;
  uint64_t h=1469598103934665603ull ^ (uint64_t)bytes*0x9E3779B97F4A7C15ull;
  if (bytes>=128) {
    uint64_t a=h, b=h^0xA0761D6478BD642Full, c=h^0xE7037ED1A0B428DBull, d=h^0x8EB44AF1941A1C1Bull;
    for (; i+32<=bytes; i+=32) {
      uint64_t v0,v1,v2,v3; memcpy(&v0,p+i,8); memcpy(&v1,p+i+8,8); memcpy(&v2,p+i+16,8); memcpy(&v3,p+i+24,8);
      a^=v0; a*=1099511628211ull; a^=a>>29;
      b^=v1; b*=1099511628211ull; b^=b>>29;
      c^=v2; c*=1099511628211ull; c^=c>>29;
      d^=v3; d*=1099511628211ull; d^=d>>29;
    }
    h=a*1099511628211ull ^ c; h*=1099511628211ull; h^=b; h*=1099511628211ull; h^=d; h*=1099511628211ull; h^=h>>29;
  }
  for (; i+8<=bytes; i+=8) { uint64_t v; memcpy(&v,p+i,8); h^=v; h*=1099511628211ull; h^=h>>29; }
  for (; i<bytes; i++) { h^=p[i]; h*=1099511628211ull; }
  return h;
}
// Hash-matched slot reuse: a slot whose stored content hash equals this
// draw's hash is reused with NO rewrite, regardless of draw order (transparent
// sorting shifts order frame-to-frame, which defeated sequential slot
// assignment and forced rewrites of static geometry every frame). Identical
// contents shared read-only within a frame is safe; queue ordering protects
// cross-frame overwrite of unclaimed slots.
WGPUBuffer makeScratchPooled(const void* data,size_t bytes,WGPUBufferUsage u,const char* label,uint64_t key) {
  auto& e = g_spanPool[key];
  if (e.frame!=g_frameSerial) { e.frame=g_frameSerial; e.claimed.assign(e.bufs.size(),0); }
  if (!bytes) return makeScratch(data,bytes,u,label);
  size_t asz=((bytes?bytes:1)+3)&~(size_t)3;
  uint64_t h = fnv1a(data,bytes);
  for (size_t si=0;si<e.bufs.size();si++) if (e.hashes[si]==h) { e.claimed[si]=1; return e.bufs[si]; }
  int slot=-1;
  for (size_t si=0;si<e.claimed.size();si++) if (!e.claimed[si]) { slot=(int)si; break; }
  WGPUBuffer b;
  if (slot<0) {
    if (e.bufs.size()>=128) return makeScratch(data,bytes,u,label);
    WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT;
    bd.label=WGPUStringView{label,WGPU_STRLEN};
    bd.usage=u|WGPUBufferUsage_CopyDst; bd.size=asz; bd.mappedAtCreation=WGPU_FALSE;
    b=wgpuDeviceCreateBuffer(g_dev,&bd);
    e.bufs.push_back(b); e.hashes.push_back(h); e.claimed.push_back(1);
  } else {
    b=e.bufs[slot]; e.claimed[slot]=1; e.hashes[slot]=h;
  }
  if ((bytes&3)==0) wgpuQueueWriteBuffer(g_queue,b,0,data,bytes);
  else { std::vector<uint8_t> tmp(asz,0); memcpy(tmp.data(),data,bytes); wgpuQueueWriteBuffer(g_queue,b,0,tmp.data(),asz); }
  return b;
}

// Content-addressed cache for generated/client index buffers: identical
// index contents -> same GPU buffer, written once. Safe to share across
// draws/frames because the bytes for a given key never change.
static std::unordered_map<uint64_t,WGPUBuffer> g_idxCache;
WGPUBuffer makeScratchCached(const void* data,size_t bytes,WGPUBufferUsage u,const char* label) {
  // NOTE: no pointer-keyed hash cache here: generated index vectors are
  // heap-reused between calls within a frame (same ptr+size, different
  // contents), which would return the wrong mesh's index buffer.
  uint64_t hh = bytes ? fnv1a(data,bytes) : 0; // fnv seed already mixes byte count
  auto it=g_idxCache.find(hh);
  if (it!=g_idxCache.end()) return it->second;
  if (g_idxCache.size()>4096) { for (auto&kv:g_idxCache) wgpuBufferRelease(kv.second); g_idxCache.clear(); vbTrackReset(); }
  WGPUBuffer b=makeScratch(data,bytes,u,label);
  g_frameBufs.pop_back(); // cached for reuse: don't release at frame end
  g_idxCache[hh]=b;
  return b;
}

// Uniform arena staging: per-draw uniform blocks are appended here and
// uploaded with ONE queue.writeBuffer per flush (frame end / mid-frame
// submit), instead of one writeBuffer call per draw.
static WGPUBuffer g_uniArena = nullptr;
static std::vector<float> g_uniCpu;
// Shadow-volume ring (see flushOneVol): staged per g_enc submit, uploaded by volRingUpload().
static WGPUBuffer g_volRingVB=nullptr, g_volRingIB=nullptr; static size_t g_volRingVCap=0, g_volRingICap=0; // caps in 4-byte elements
static std::vector<float> g_volStageV; static std::vector<uint32_t> g_volStageI;
static void volRingUpload() {
  if (!g_volStageV.empty()) wgpuQueueWriteBuffer(g_queue,g_volRingVB,0,g_volStageV.data(),g_volStageV.size()*4);
  if (!g_volStageI.empty()) wgpuQueueWriteBuffer(g_queue,g_volRingIB,0,g_volStageI.data(),g_volStageI.size()*4);
  g_volStageV.clear(); g_volStageI.clear();
}
static WGPUBuffer volRingMake(size_t elems,WGPUBufferUsage u,const char* label) {
  WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT; bd.label=WGPUStringView{label,WGPU_STRLEN};
  bd.usage=u|WGPUBufferUsage_CopyDst; bd.size=(uint64_t)elems*4; bd.mappedAtCreation=WGPU_FALSE;
  return wgpuDeviceCreateBuffer(g_dev,&bd);
}
static void volRingReserve(size_t nf,size_t ni) {
  if (g_volRingVB && g_volStageV.size()+nf<=g_volRingVCap && g_volStageI.size()+ni<=g_volRingICap) return;
  if (g_volRingVB) { volRingUpload(); g_frameBufs.push_back(g_volRingVB); g_frameBufs.push_back(g_volRingIB); }
  g_volRingVCap=std::max(g_volRingVCap*2,std::max(nf,(size_t)1<<16));
  g_volRingICap=std::max(g_volRingICap*2,std::max(ni,(size_t)1<<16));
  g_volRingVB=volRingMake(g_volRingVCap,WGPUBufferUsage_Vertex,"glwgpu-volring");
  g_volRingIB=volRingMake(g_volRingICap,WGPUBufferUsage_Index,"glwgpu-volring-idx");
}
static void flushUniforms() {
  if (!g_uniArena || g_uniCpu.empty()) return;
  wgpuQueueWriteBuffer(g_queue,g_uniArena,0,g_uniCpu.data(),g_uniCpu.size()*4);
  g_uniCpu.clear();
}

// ------------------------------------------------------------ WGSL generation
struct ShaderKey {
  bool lighting=false; int lightMask=0; bool hasNormal=false, hasColor=false;
  bool texUsed[GLW_MAX_TEXTURE_UNITS]={}; bool hasTexAttrib[GLW_MAX_TEXTURE_UNITS]={};
  GLenum envMode[GLW_MAX_TEXTURE_UNITS]={GL_MODULATE,GL_MODULATE,GL_MODULATE,GL_MODULATE,GL_MODULATE,GL_MODULATE,GL_MODULATE,GL_MODULATE};
  // texgen packed per unit: 4 coords x 3 bits (0 none,1 eyeLin,2 objLin,3 sphere,4 normal,5 refl)
  int texgenCode[GLW_MAX_TEXTURE_UNITS]={};
  int clipMask=0;
  bool flat=false, fogOn=false, sepSpec=false; int cmMode=0; // cmMode: tracked bits 1=amb 2=diff 4=spec 8=emis
  bool nvOn=false;
  uint64_t combHash=1469598103934665603ull, nvHash=1469598103934665603ull; // combine/NV config fingerprints
  bool alphaTest=false; GLenum alphaFunc=GL_GREATER;
  // 64-bit fingerprint of the whole shader key (was a ~1KB built string per
  // draw; string building+hashing was a top per-draw cost).
  uint64_t hash64() const {
    uint64_t h=1469598103934665603ull;
    auto mix=[&](uint64_t v){ h^=v; h*=1099511628211ull; };
    mix(lighting?1:0); mix((uint64_t)lightMask); mix(hasNormal?1:0); mix(hasColor?1:0);
    for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){
      mix(texUsed[u]?1:0); mix(hasTexAttrib[u]?1:0);
      mix((uint64_t)texgenCode[u]); mix((uint64_t)envMode[u]);
    }
    mix(flat?1:0); mix(fogOn?1:0); mix(sepSpec?1:0); mix((uint64_t)cmMode); mix(nvOn?1:0);
    mix(alphaTest?1:0); mix((uint64_t)alphaFunc); mix((uint64_t)clipMask);
    mix(combHash); mix(nvHash);
    return h;
  }
  std::string str() const { char b[32]; snprintf(b,sizeof b,"%llx",(unsigned long long)hash64()); return b; }
};
std::string genWGSL(const ShaderKey& k) {
  // Uniform layout (float offsets) — MUST match fillUniforms():
  //  0 mvp,16 modelView,32 normalMat,48 texMat0..3 (48,64,80,96),
  //  112 primaryColor,116 globalAmbient,120 matAmbient,124 matDiffuse,128 matSpecular,132 matEmission,
  //  136 envColor0..3, 152 texScaleBias0..3 (rgbScale,rgbBias,aScale,aBias),
  //  168 fogColor,172 fogParams(mode,density,start,end),
  //  176 lightPos[8],208 lightAmbient,240 lightDiffuse,272 lightSpecular,
  //  304 lightAtten[8](kc,kl,kq,spotExp),336 lightSpot[8](dir.xyz,cosCutoff),
  //  368 params(shininess,alphaRef,normalizeFlag,fogOnFlag),372 nvConst0,376 nvConst1,
  //  380 texGenPlanes[16] vec4 array (unit*4+coord), 444.. units 4-7 appended:
  //  444 texMat4..7 (444,460,476,492), 508 envColor4..7, 524 texScaleBias4..7,
  //  540 texGenPlanesHi[16] ((unit-4)*4+coord), 604 clipPlanes[6] (eye space), total 640 floats
  std::string s=R"WGSL(struct Uniforms {
  mvp: mat4x4<f32>, modelView: mat4x4<f32>, normalMat: mat4x4<f32>,
  texMat0: mat4x4<f32>, texMat1: mat4x4<f32>, texMat2: mat4x4<f32>, texMat3: mat4x4<f32>,
  primaryColor: vec4<f32>, globalAmbient: vec4<f32>,
  matAmbient: vec4<f32>, matDiffuse: vec4<f32>, matSpecular: vec4<f32>, matEmission: vec4<f32>,
  envColor0: vec4<f32>, envColor1: vec4<f32>, envColor2: vec4<f32>, envColor3: vec4<f32>,
  texScaleBias0: vec4<f32>, texScaleBias1: vec4<f32>, texScaleBias2: vec4<f32>, texScaleBias3: vec4<f32>,
  fogColor: vec4<f32>, fogParams: vec4<f32>,
  lightPos: array<vec4<f32>, 8>, lightAmbient: array<vec4<f32>, 8>,
  lightDiffuse: array<vec4<f32>, 8>, lightSpecular: array<vec4<f32>, 8>,
  lightAtten: array<vec4<f32>, 8>, lightSpot: array<vec4<f32>, 8>,
  params: vec4<f32>, nvConst0: vec4<f32>, nvConst1: vec4<f32>,
  texGenPlanes: array<vec4<f32>, 16>,
  texMat4: mat4x4<f32>, texMat5: mat4x4<f32>, texMat6: mat4x4<f32>, texMat7: mat4x4<f32>,
  envColor4: vec4<f32>, envColor5: vec4<f32>, envColor6: vec4<f32>, envColor7: vec4<f32>,
  texScaleBias4: vec4<f32>, texScaleBias5: vec4<f32>, texScaleBias6: vec4<f32>, texScaleBias7: vec4<f32>,
  texGenPlanesHi: array<vec4<f32>, 16>,
  clipPlanes: array<vec4<f32>, 6>,
  zBias: vec4<f32>,
};
@group(0) @binding(0) var<uniform> u: Uniforms;
)WGSL";
  for (int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if (k.texUsed[u2]) {
    char tb[160]; snprintf(tb,sizeof tb,"@group(0) @binding(%d) var t%d: texture_2d<f32>;\n@group(0) @binding(%d) var s%d: sampler;\n",1+u2*2,u2,2+u2*2,u2); s+=tb;
  }
  auto texgenCodeOf=[&](int u2,int c){ return (k.texgenCode[u2]>>(c*3))&7; };
  bool needNormal = (k.lighting && !k.flat) || k.hasNormal;
  bool texgenNeedsNormal=false;
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) for(int c=0;c<4;c++){ int m=texgenCodeOf(u2,c); if(m>=3) texgenNeedsNormal=true; }
  if (texgenNeedsNormal) needNormal=true;
  bool flatLighting = k.flat && k.lighting;
  // ---- VSIn
  s+="struct VSIn {\n  @location(0) pos: vec3<f32>,\n";
  if (k.hasNormal) s+="  @location(1) normal: vec3<f32>,\n";
  if (k.hasColor) s+="  @location(2) color: vec4<f32>,\n";
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if (k.hasTexAttrib[u2]) { char lb[64]; snprintf(lb,sizeof lb,"  @location(%d) uvA%d: vec2<f32>,\n",3+u2,u2); s+=lb; }
  s+="};\n";
  // ---- VSOut locations: 0 col, then uv per used unit, then eyePos (flat), fogAmt (fog)
  int loc=1; int uvLoc[GLW_MAX_TEXTURE_UNITS]; for(int q=0;q<GLW_MAX_TEXTURE_UNITS;q++) uvLoc[q]=-1;
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(k.texUsed[u2]) uvLoc[u2]=loc++;
  int eyeLoc = (flatLighting||k.clipMask) ? loc++ : -1;
  int fogLoc = k.fogOn ? loc++ : -1;
  int secLoc = (k.sepSpec && k.lighting && !flatLighting) ? loc++ : -1; // secondary specular varying (gl4es SecColor)
  s+="struct VSOut {\n  @builtin(position) clip: vec4<f32>,\n  @location(0) col: vec4<f32>,\n";
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(uvLoc[u2]>=0){ char lb[64]; snprintf(lb,sizeof lb,"  @location(%d) uv%d: vec2<f32>,\n",uvLoc[u2],u2); s+=lb; }
  if (eyeLoc>=0) s+="  @location("+std::to_string(eyeLoc)+") eyePos: vec3<f32>,\n";
  if (fogLoc>=0) s+="  @location("+std::to_string(fogLoc)+") fogAmt: f32,\n";
  if (secLoc>=0) s+="  @location("+std::to_string(secLoc)+") sec: vec3<f32>,\n";
  s+="};\n";
  // material source expressions (COLOR_MATERIAL tracking)
  std::string prod = k.hasColor ? "prim.rgb" : "u.primaryColor.rgb";
  std::string ambM = (k.cmMode&1) ? prod : "u.matAmbient.rgb";
  std::string difM = k.hasColor ? "prim.rgb" : ((k.cmMode&2) ? prod : "u.matDiffuse.rgb");
  std::string specM = (k.cmMode&4) ? prod : "u.matSpecular.rgb";
  std::string emisM = (k.cmMode&8) ? prod : "u.matEmission.rgb";
  auto lightingBody=[&](const std::string& Nexpr, const std::string& eyeExpr)->std::string{
    std::string b;
    b+="  var sum = "+emisM+" + "+ambM+" * u.globalAmbient.rgb;\n";
    if (k.sepSpec) b+="  var secSum = vec3<f32>(0.0);\n"; // SEPARATE_SPECULAR: spec goes to secondary, added after texenv (gl4es fpe)
    b+="  let Vv = select(vec3<f32>(0.0, 0.0, 1.0), normalize(-("+eyeExpr+")), u.params.w > 0.5);\n";
    char lb[4096];
    for (int i=0;i<GLW_MAX_LIGHTS;i++) if (k.lightMask&(1<<i)) {
      snprintf(lb,sizeof lb,
        "  { let lp = u.lightPos[%d]; let la = u.lightAtten[%d]; var L: vec3<f32>; var attF = 1.0; var spotF = 1.0;"
        " if (lp.w == 0.0) { L = normalize(lp.xyz); }"
        " else { let toL = lp.xyz - (%s); let dist = length(toL); L = toL / dist;"
        " attF = 1.0 / (la.x + la.y * dist + la.z * dist * dist);"
        " if (u.lightSpot[%d].w > -1.5) { let cosA = dot(normalize((%s) - lp.xyz), normalize(u.lightSpot[%d].xyz));"
        " if (cosA < u.lightSpot[%d].w) { spotF = 0.0; } else { spotF = pow(max(cosA, 0.0), la.w); } } }"
        " let ndl = max(dot(%s, L), 0.0);"
        " let Hv = normalize(L + Vv);"
        " let ndh = dot(%s, Hv); let sp = select(0.0, pow(ndh, u.params.x), ndl > 0.0 && ndh > 0.0);"
        " sum += (u.lightAmbient[%d].rgb * %s"
        " + u.lightDiffuse[%d].rgb * (%s) * ndl"
        " + u.lightSpecular[%d].rgb * (%s) * sp) * mix(1.0, attF * spotF, step(0.5, lp.w)); }\n",
        i, i, eyeExpr.c_str(), i, eyeExpr.c_str(), i, i,
        Nexpr.c_str(), Nexpr.c_str(),
        i, ambM.c_str(), i, difM.c_str(), i, specM.c_str());
      if (k.sepSpec) {
        // rebuild this light's tail with spec routed to secSum (gl4es: Color += att*(aa+dd); SecColor += att*ss)
        snprintf(lb,sizeof lb,
          "  { let lp = u.lightPos[%d]; let la = u.lightAtten[%d]; var L: vec3<f32>; var attF = 1.0; var spotF = 1.0;"
          " if (lp.w == 0.0) { L = normalize(lp.xyz); }"
          " else { let toL = lp.xyz - (%s); let dist = length(toL); L = toL / dist;"
          " attF = 1.0 / (la.x + la.y * dist + la.z * dist * dist);"
          " if (u.lightSpot[%d].w > -1.5) { let cosA = dot(normalize((%s) - lp.xyz), normalize(u.lightSpot[%d].xyz));"
          " if (cosA < u.lightSpot[%d].w) { spotF = 0.0; } else { spotF = pow(max(cosA, 0.0), la.w); } } }"
          " let ndl = max(dot(%s, L), 0.0);"
          " let Hv = normalize(L + Vv);"
          " let ndh = dot(%s, Hv); let sp = select(0.0, pow(ndh, u.params.x), ndl > 0.0 && ndh > 0.0);"
          " sum += (u.lightAmbient[%d].rgb * %s + u.lightDiffuse[%d].rgb * (%s) * ndl) * mix(1.0, attF * spotF, step(0.5, lp.w));"
          " secSum += u.lightSpecular[%d].rgb * (%s) * sp * mix(1.0, attF * spotF, step(0.5, lp.w)); }\n",
          i, i, eyeExpr.c_str(), i, eyeExpr.c_str(), i, i,
          Nexpr.c_str(), Nexpr.c_str(),
          i, ambM.c_str(), i, difM.c_str(), i, specM.c_str());
        b+=lb;
      }
      if (!k.sepSpec) b+=lb;
    }
    return b;
  };
  s+="@vertex\nfn vsMain(in: VSIn) -> VSOut {\n  var out: VSOut;\n";
  s+="  let eyePos = u.modelView * vec4<f32>(in.pos, 1.0);\n";
  s+="  out.clip = u.mvp * vec4<f32>(in.pos, 1.0);\n  out.clip.z = out.clip.z * (1.0 - u.zBias.y);\n";
  s+= k.hasColor ? "  let prim = in.color;\n" : "  let prim = u.primaryColor;\n";
  if (needNormal) {
    s+="  var N = vec3<f32>(0.0, 0.0, 1.0);\n";
    if (k.hasNormal) {
      s+="  N = (u.normalMat * vec4<f32>(in.normal, 0.0)).xyz;\n";
      s+="  if (u.params.z > 0.5) { N = normalize(N); }\n";
    }
  }
  if (flatLighting) {
    s+="  out.col = prim;\n";
    if (eyeLoc>=0) s+="  out.eyePos = eyePos.xyz;\n";
  } else if (k.lighting) {
    s+= lightingBody("N","eyePos.xyz");
    std::string outA = k.hasColor ? "prim.a * u.matDiffuse.a" : "u.matDiffuse.a";
    if ((k.cmMode&2) && !k.hasColor) outA = "prim.a";
    s+="  out.col = vec4<f32>(clamp(sum, vec3<f32>(0.0), vec3<f32>(1.0)), "+outA+");\n"; // gl4es fpe_shader.c:574 clamps vertex Color.rgb to [0,1]
    if (secLoc>=0) s+="  out.sec = clamp(secSum, vec3<f32>(0.0), vec3<f32>(1.0));\n"; // gl4es SecColor clamped at fpe_shader.c:581
  } else {
    s+="  out.col = prim;\n";
  }
  if (!flatLighting && eyeLoc>=0) s+="  out.eyePos = eyePos.xyz;\n";
  // texcoords per used unit (texgen + texture matrix + projective divide)
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(k.texUsed[u2]) {
    char lb[1024];
    bool anyGen=false; for(int c=0;c<4;c++) if(texgenCodeOf(u2,c)) anyGen=true;
    if (!anyGen && !k.hasTexAttrib[u2]) {
      snprintf(lb,sizeof lb,"  out.uv%d = vec2<f32>(0.0);\n",u2); s+=lb; continue;
    }
    s+=std::string("  var tc")+char('0'+u2)+" = vec4<f32>(";
    if (k.hasTexAttrib[u2]) { snprintf(lb,sizeof lb,"in.uvA%d, 0.0, 1.0",u2); s+=lb; }
    else s+="0.0, 0.0, 0.0, 1.0";
    s+=");\n";
    if (texgenNeedsNormal) {
      // sphere/reflection helpers computed lazily once per unit that needs them
    }
    for(int c=0;c<4;c++) {
      int m=texgenCodeOf(u2,c);
      if(!m) continue;
      const char* comp[4]={"x","y","z","w"};
      if (m==1||m==2) {
        snprintf(lb,sizeof lb,"  tc%d.%s = dot(u.%s[%d], %s);\n",u2,comp[c],u2<4?"texGenPlanes":"texGenPlanesHi",u2<4?u2*4+c:(u2-4)*4+c,
                 m==1?"vec4<f32>(eyePos.xyz, 1.0)":"vec4<f32>(in.pos, 1.0)");
        s+=lb;
      } else if (m==3 && c<2) { // SPHERE_MAP S/T
        snprintf(lb,sizeof lb,
          "  { let eN = normalize(N); let eP = normalize(eyePos.xyz);"
          " let rr = eP - 2.0 * eN * dot(eN, eP);"
          " let mm = 2.0 * sqrt(rr.x*rr.x + rr.y*rr.y + (rr.z + 1.0)*(rr.z + 1.0));"
          " tc%d.%s = rr.%s / mm + 0.5; }\n", u2, comp[c], comp[c]);
        s+=lb;
      } else if (m==4 && c<3) { // NORMAL_MAP
        snprintf(lb,sizeof lb,"  tc%d.%s = normalize(N).%s;\n",u2,comp[c],comp[c]); s+=lb;
      } else if (m==5 && c<3) { // REFLECTION_MAP
        snprintf(lb,sizeof lb,
          "  { let eN = normalize(N); let eP = normalize(eyePos.xyz);"
          " let rr = eP - 2.0 * eN * dot(eN, eP); tc%d.%s = rr.%s; }\n", u2, comp[c], comp[c]);
        s+=lb;
      }
    }
    snprintf(lb,sizeof lb,"  tc%d = u.texMat%d * tc%d;\n",u2,u2,u2); s+=lb;
    if (texgenCodeOf(u2,3)==1||texgenCodeOf(u2,3)==2) { // projective divide when Q texgen'd (linear)
      snprintf(lb,sizeof lb,"  out.uv%d = select(tc%d.xy, tc%d.xy / tc%d.w, abs(tc%d.w) > 1e-9);\n",u2,u2,u2,u2,u2); s+=lb;
    } else {
      snprintf(lb,sizeof lb,"  out.uv%d = tc%d.xy;\n",u2,u2); s+=lb;
    }
  }
  if (k.fogOn) {
    s+="  { let depth = -eyePos.z; var vis = 1.0;\n";
    s+="    if (u.fogParams.x < 0.5) { let dn = u.fogParams.w - u.fogParams.z; vis = select(1.0, clamp((u.fogParams.w - depth) / dn, 0.0, 1.0), abs(dn) > 1e-9); }\n";
    s+="    else if (u.fogParams.x < 1.5) { vis = exp(-u.fogParams.y * depth); }\n";
    s+="    else { let t2 = u.fogParams.y * depth; vis = exp(-t2 * t2); }\n";
    s+="    out.fogAmt = 1.0 - vis; }\n";
  }
  s+="  return out;\n}\n";
  // ---- fragment input struct (adds front_facing when flat)
  std::string fsIn = flatLighting ? "FSIn" : "VSOut";
  if (flatLighting) {
    s+="struct FSIn {\n  @builtin(front_facing) front: bool,\n  @location(0) col: vec4<f32>,\n";
    for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(uvLoc[u2]>=0){ char lb[64]; snprintf(lb,sizeof lb,"  @location(%d) uv%d: vec2<f32>,\n",uvLoc[u2],u2); s+=lb; }
    if (eyeLoc>=0) s+="  @location("+std::to_string(eyeLoc)+") eyePos: vec3<f32>,\n";
    if (fogLoc>=0) s+="  @location("+std::to_string(fogLoc)+") fogAmt: f32,\n";
    s+="};\n";
  }
  s+="@fragment\nfn fsMain(in: "+fsIn+") -> @location(0) vec4<f32> {\n";
  if (k.clipMask) {
    for(int i=0;i<6;i++) if(k.clipMask&(1<<i)){
      char lb[128]; snprintf(lb,sizeof lb,"  if (dot(in.eyePos, u.clipPlanes[%d].xyz) + u.clipPlanes[%d].w < 0.0) { discard; }\n",i,i); s+=lb;
    }
  }
  s+="  let primCol = in.col;\n";
  if (flatLighting) {
    // WebGPU framebuffer y is down: cross(dpdy,dpdx) faces the viewer for front faces.
    s+="  var N = normalize(cross(dpdy(in.eyePos), dpdx(in.eyePos)));\n";
    s+="  if (!in.front) { N = -N; }\n";
    // prim for material-source expressions: fragment uses in.col via primCol; adapt: declare prim alias
    s+="  let prim = in.col;\n";
    s+= lightingBody("N","in.eyePos");
    std::string outA = k.hasColor ? "prim.a * u.matDiffuse.a" : "u.matDiffuse.a";
    if ((k.cmMode&2) && !k.hasColor) outA = "prim.a";
    s+="  var acc = vec4<f32>(clamp(sum, vec3<f32>(0.0), vec3<f32>(1.0)), "+outA+");\n";
  } else {
    s+="  var acc = in.col;\n";
  }
  // per-unit texture samples (needed by both texenv and NV paths)
  for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(k.texUsed[u2]) {
    char lb[256]; snprintf(lb,sizeof lb,"  let tx%d = textureSample(t%d, s%d, in.uv%d);\n",u2,u2,u2,u2); s+=lb;
  }
  if (k.nvOn) {
    // ---- NV register combiner subset evaluation (see README)
    auto nvInputRGB=[&](int inpIdx, bool isFinal, int stage, const std::string& prevVar)->std::string{
      (void)inpIdx;(void)isFinal;(void)stage;(void)prevVar; return std::string();
    }; (void)nvInputRGB;
    // Build using stored config via combStr-independent direct state access is NOT
    // available here (generator sees ShaderKey only) — NV config is encoded in
    // k.nvStr? No: generator reads global S().nv directly (same TU, generation
    // happens at pipeline creation with current state; cache key includes nvStr
    // so a different config never reuses this shader). Acceptable for T2 subset.
    const NVState& nv = S().nv;
    auto srcVec=[&](GLenum src, const std::string& prevV)->std::string{
      switch(src){
        case GL_PREVIOUS: return prevV;
        case GL_PRIMARY_COLOR_NV: case GL_PRIMARY_COLOR: return "primCol";
        case GL_CONSTANT_COLOR0_NV: return "u.nvConst0";
        case GL_CONSTANT_COLOR1_NV: return "u.nvConst1";
        case GL_TEXTURE0: return "tx0";
        case GL_TEXTURE1: return "tx1";
        case GL_TEXTURE2: return "tx2";
        case GL_TEXTURE3: return "tx3";
        case GL_SPARE0_NV: return "spare0";
        case GL_SPARE1_NV: return "spare1";
        case GL_SECONDARY_COLOR_NV: return "vec4<f32>(0.0)";
        default: return prevV; // DISCARD handled by caller
      }
    };
    auto mapVec=[&](const std::string& v, GLenum mp)->std::string{
      switch(mp){
        case GL_UNSIGNED_INVERT_NV: return "(1.0 - ("+v+"))";
        case GL_EXPAND_NORMAL_NV: return "(("+v+") * 2.0 - 1.0)";
        case GL_EXPAND_NEGATE_NV: return "(1.0 - ("+v+") * 2.0)";
        case GL_HALF_BIAS_NORMAL_NV: return "(("+v+") * 0.5 + 0.5)";
        case GL_SIGNED_IDENTITY_NV: return "(("+v+") * 2.0 - 1.0)";
        case GL_SIGNED_NEGATE_NV: return "(1.0 - ("+v+") * 2.0)";
        default: return v; // UNSIGNED_IDENTITY
      }
    };
    auto biasScale=[&](const NVInput& inp, const std::string& v)->std::string{
      float b=0, sc=1;
      switch(inp.bias){ case GL_BIAS_BY_NEGATIVE_ONE_HALF_NV: b=-0.5f; break;
        case GL_BIAS_BY_POSITIVE_ONE_HALF_NV: b=0.5f; break;
        case GL_BIAS_BY_X_NV: b=inp.biasX; break; default: break; }
      switch(inp.scale){ case GL_SCALE_BY_ONE_HALF_NV: sc=0.5f; break;
        case GL_SCALE_BY_TWO_NV: sc=2.f; break; case GL_SCALE_BY_FOUR_NV: sc=4.f; break;
        case GL_SCALE_BY_X_NV: sc=inp.scaleX; break; default: break; }
      char bb[64]; snprintf(bb,sizeof bb," * %.9g + %.9g",sc,b);
      return "("+v+bb+")";
    };
    s+="  var spare0 = vec4<f32>(0.0);\n  var spare1 = vec4<f32>(0.0);\n";
    s+="  var nvPrev = primCol;\n";
    const int nstages = nv.numStages;
    char lb[1024];
    for(int st=0; st<nstages && st<2; st++) {
      const NVStageIn& sg = nv.st[st];
      // RGB: outRGB = A*B (AB product; subset: abDot false, cdDisc true or E*F sum)
      std::string A3="vec3<f32>(0.0)", B3="vec3<f32>(0.0)", C3="vec3<f32>(0.0)", D3="vec3<f32>(0.0)";
      std::string A1="0.0", B1="0.0", C1="0.0", D1="0.0";
      const GLenum varEnum[7]={GL_VARIABLE_A_NV,GL_VARIABLE_B_NV,GL_VARIABLE_C_NV,GL_VARIABLE_D_NV,GL_VARIABLE_E_NV,GL_VARIABLE_F_NV,GL_VARIABLE_G_NV};
      (void)varEnum;
      for(int vi=0;vi<3;vi++) {
        const NVInput& inp = sg.in[vi];
        std::string vv = biasScale(inp, mapVec(srcVec(inp.src,"nvPrev"), inp.mapping));
        std::string* dst3 = (vi==0?&A3:vi==1?&B3:&C3);
        std::string* dst1 = (vi==0?&A1:vi==1?&B1:&C1);
        *dst3 = vv+".rgb"; *dst1 = vv+".a"; // subset: inputs feed RGB+alpha (componentUsage ignored, documented)
      }
      std::string spareVar = st==0?"spare0":"spare1";
      snprintf(lb,sizeof lb,"  { let abRGB = (%s) * (%s); let abA = (%s) * (%s);\n",A3.c_str(),B3.c_str(),A1.c_str(),B1.c_str()); s+=lb;
      // E*F term (variables E=idx4,F=idx5 stored beyond in[3]? we only stored A..D in in[3] with G? see below)
      s+="    "+spareVar+" = vec4<f32>(abRGB, abA); }\n";
      s+="  nvPrev = "+spareVar+";\n";
      (void)C3;(void)D3;(void)C1;(void)D1;
    }
    // final combiner: RGB A op B (discard-aware), Alpha A op B
    {
      const NVInput& fa=nv.finRGB[0]; const NVInput& fb=nv.finRGB[1];
      auto finVec=[&](const NVInput& inp)->std::string{
        std::string vv=biasScale(inp,mapVec(srcVec(inp.src,"nvPrev"),inp.mapping));
        return vv;
      };
      std::string rA="vec3<f32>(0.0)", rB="vec3<f32>(0.0)"; bool hasA=false,hasB=false;
      if (fa.src!=GL_DISCARD_NV){ rA=finVec(fa)+".rgb"; hasA=true; }
      if (fb.src!=GL_DISCARD_NV){ rB=finVec(fb)+".rgb"; hasB=true; }
      std::string expr = !hasA?rB : !hasB?rA : "("+rA+") * ("+rB+")";
      snprintf(lb,sizeof lb,"  let finRGB = %s;\n",expr.c_str()); s+=lb;
      const NVInput& aa=nv.finAlpha[0]; const NVInput& ab=nv.finAlpha[1];
      std::string aA="0.0", aB="0.0"; bool ha=false,hb=false;
      if (aa.src!=GL_DISCARD_NV){ aA=finVec(aa)+".a"; ha=true; }
      if (ab.src!=GL_DISCARD_NV){ aB=finVec(ab)+".a"; hb=true; }
      std::string exprA = !ha?aB : !hb?aA : "("+aA+") * ("+aB+")";
      snprintf(lb,sizeof lb,"  acc = vec4<f32>(finRGB, %s);\n",exprA.c_str()); s+=lb;
    }
  } else {
    // ---- per-unit TexEnv / GL_COMBINE stages
    const State& st8 = S(); // combine configs: generator reads current unit state;
                            // cache key (combStr) guarantees config match at creation.
    for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS;u2++) if(k.texUsed[u2]) {
      const TexUnit& tu = st8.units[u2];
      char lb[512];
      if (tu.envMode==GL_COMBINE) {
        auto argRGB=[&](int a)->std::string{
          std::string base;
          if (tu.srcRGB[a]>=(GLenum)GL_TEXTURE0 && tu.srcRGB[a]<(GLenum)(GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS)) { char b2[32]; snprintf(b2,sizeof b2,"tx%u",(unsigned)(tu.srcRGB[a]-GL_TEXTURE0)); base=b2; }
          else switch(tu.srcRGB[a]){ case GL_PREVIOUS: base="acc"; break;
            case GL_TEXTURE: { char b2[32]; snprintf(b2,sizeof b2,"tx%d",u2); base=b2; break; }
            case GL_CONSTANT: { char b2[32]; snprintf(b2,sizeof b2,"u.envColor%d",u2); base=b2; break; }
            case GL_PRIMARY_COLOR: base="primCol"; break;
            default: base="acc"; break; }
          switch(tu.opRGB[a]){ case GL_SRC_COLOR: return base+".rgb";
            case GL_ONE_MINUS_SRC_COLOR: return "(1.0 - "+base+".rgb)";
            case GL_SRC_ALPHA: return "vec3<f32>("+base+".a)";
            case GL_ONE_MINUS_SRC_ALPHA: return "vec3<f32>(1.0 - "+base+".a)";
            default: return base+".rgb"; }
        };
        auto argA=[&](int a)->std::string{
          std::string base;
          if (tu.srcAlpha[a]>=(GLenum)GL_TEXTURE0 && tu.srcAlpha[a]<(GLenum)(GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS)) { char b2[32]; snprintf(b2,sizeof b2,"tx%u",(unsigned)(tu.srcAlpha[a]-GL_TEXTURE0)); base=b2; }
          else switch(tu.srcAlpha[a]){ case GL_PREVIOUS: base="acc"; break;
            case GL_TEXTURE: { char b2[32]; snprintf(b2,sizeof b2,"tx%d",u2); base=b2; break; }
            case GL_CONSTANT: { char b2[32]; snprintf(b2,sizeof b2,"u.envColor%d",u2); base=b2; break; }
            case GL_PRIMARY_COLOR: base="primCol"; break;
            default: base="acc"; break; }
          switch(tu.opAlpha[a]){ case GL_SRC_ALPHA: return base+".a";
            case GL_ONE_MINUS_SRC_ALPHA: return "(1.0 - "+base+".a)";
            case GL_SRC_COLOR: return base+".r";
            case GL_ONE_MINUS_SRC_COLOR: return "(1.0 - "+base+".r)";
            default: return base+".a"; }
        };
        std::string a0=argRGB(0), a1=argRGB(1), a2=argRGB(2);
        std::string rgbExpr;
        switch(tu.combRGB){
          case GL_REPLACE: rgbExpr=a0; break;
          case GL_MODULATE: rgbExpr="("+a0+") * ("+a1+")"; break;
          case GL_ADD: rgbExpr="("+a0+") + ("+a1+")"; break;
          case GL_ADD_SIGNED: rgbExpr="("+a0+") + ("+a1+") - 0.5"; break;
          case GL_INTERPOLATE: rgbExpr="mix("+a0+", "+a1+", "+a2+")"; break;
          case GL_SUBTRACT: rgbExpr="("+a0+") - ("+a1+") + 0.5"; break;
          case GL_DOT3_RGB: case GL_DOT3_RGBA:
            rgbExpr="vec3<f32>(4.0 * dot(("+a0+") - 0.5, ("+a1+") - 0.5))"; break;
          default: rgbExpr="("+a0+") * ("+a1+")"; break;
        }
        std::string b0=argA(0), b1=argA(1), b2=argA(2);
        std::string aExpr;
        switch(tu.combAlpha){
          case GL_REPLACE: aExpr=b0; break;
          case GL_MODULATE: aExpr="("+b0+") * ("+b1+")"; break;
          case GL_ADD: aExpr="("+b0+") + ("+b1+")"; break;
          case GL_ADD_SIGNED: aExpr="("+b0+") + ("+b1+") - 0.5"; break;
          case GL_INTERPOLATE: aExpr="mix("+b0+", "+b1+", "+b2+")"; break;
          case GL_SUBTRACT: aExpr="("+b0+") - ("+b1+") + 0.5"; break;
          case GL_DOT3_RGBA: aExpr="("+b0+") * ("+b1+")"; break;
          case GL_DOT3_RGB: aExpr="("+b0+") * ("+b1+")"; break;
          default: aExpr="("+b0+") * ("+b1+")"; break;
        }
        snprintf(lb,sizeof lb,"u.texScaleBias%d",u2);
        s+="  { let crgb = clamp(("+rgbExpr+") * "+std::string(lb)+".x + "+std::string(lb)+".y, vec3<f32>(0.0), vec3<f32>(1.0));\n";
        { char cb2[64]; snprintf(cb2,sizeof cb2,"u.texScaleBias%d",u2);
          s+="  let ca = clamp(("+aExpr+") * "+std::string(cb2)+".z + "+std::string(cb2)+".w, 0.0, 1.0);\n"; }
        s+="    acc = vec4<f32>(crgb, ca); }\n";
      } else {
        std::string tx="tx"+std::to_string(u2);
        std::string ec="u.envColor"+std::to_string(u2);
        switch(tu.envMode){
          case GL_REPLACE: s+="  acc = "+tx+";\n"; break;
          case GL_DECAL: s+="  acc = vec4<f32>(mix(acc.rgb, "+tx+".rgb, "+tx+".a), acc.a);\n"; break;
          case GL_BLEND_ENUM: s+="  acc = vec4<f32>(mix(acc.rgb, "+ec+".rgb, "+tx+".a), mix(acc.a, "+ec+".a, "+tx+".a));\n"; break;
          case GL_ADD: s+="  acc = clamp(acc + "+tx+", vec4<f32>(0.0), vec4<f32>(1.0));\n"; break;
          default: s+="  acc = acc * "+tx+";\n"; break; // MODULATE
        }
      }
    }
  }
  if (k.sepSpec && k.lighting) {
    // gl4es: after texenv (and alpha test), fColor.rgb += SecColor; clamp. Specular is NOT texel-modulated in separate mode.
    if (flatLighting) s+="  acc = vec4<f32>(clamp(acc.rgb + clamp(secSum, vec3<f32>(0.0), vec3<f32>(1.0)), vec3<f32>(0.0), vec3<f32>(1.0)), acc.a);\n";
    else s+="  acc = vec4<f32>(clamp(acc.rgb + in.sec, vec3<f32>(0.0), vec3<f32>(1.0)), acc.a);\n";
  }
  if (k.fogOn) {
    s+="  acc = mix(acc, u.fogColor, in.fogAmt);\n";
  }
  if (k.alphaTest) {
    const char* ref="u.params.y";
    switch(k.alphaFunc) {
      case GL_GREATER: s+="  if (acc.a <= "+std::string(ref)+") { discard; }\n"; break;
      case GL_GEQUAL: s+="  if (acc.a < "+std::string(ref)+") { discard; }\n"; break;
      case GL_LESS: s+="  if (acc.a >= "+std::string(ref)+") { discard; }\n"; break;
      case GL_LEQUAL: s+="  if (acc.a > "+std::string(ref)+") { discard; }\n"; break;
      case GL_EQUAL: s+="  if (acc.a != "+std::string(ref)+") { discard; }\n"; break;
      case GL_NOTEQUAL: s+="  if (acc.a == "+std::string(ref)+") { discard; }\n"; break;
      case GL_NEVER: s+="  discard;\n"; break;
      case GL_ALWAYS: break;
      default: s+="  if (acc.a <= "+std::string(ref)+") { discard; }\n"; break;
    }
  }
  s+="  return acc;\n}\n";
  return s;
}

// ------------------------------------------------------------ pipeline helpers
bool mapBlendFactor(GLenum f, WGPUBlendFactor& o) {
  switch(f) {
    case GL_ZERO:o=WGPUBlendFactor_Zero;return true; case GL_ONE:o=WGPUBlendFactor_One;return true;
    case GL_SRC_COLOR:o=WGPUBlendFactor_Src;return true; case GL_ONE_MINUS_SRC_COLOR:o=WGPUBlendFactor_OneMinusSrc;return true;
    case GL_SRC_ALPHA:o=WGPUBlendFactor_SrcAlpha;return true; case GL_ONE_MINUS_SRC_ALPHA:o=WGPUBlendFactor_OneMinusSrcAlpha;return true;
    case GL_DST_ALPHA:o=WGPUBlendFactor_DstAlpha;return true; case GL_ONE_MINUS_DST_ALPHA:o=WGPUBlendFactor_OneMinusDstAlpha;return true;
    case GL_DST_COLOR:o=WGPUBlendFactor_Dst;return true; case GL_ONE_MINUS_DST_COLOR:o=WGPUBlendFactor_OneMinusDst;return true;
    case GL_SRC_ALPHA_SATURATE:o=WGPUBlendFactor_SrcAlphaSaturated;return true;
    case GL_CONSTANT_COLOR:o=WGPUBlendFactor_Constant;return true;
    case GL_ONE_MINUS_CONSTANT_COLOR:o=WGPUBlendFactor_OneMinusConstant;return true;
    case GL_CONSTANT_ALPHA:o=WGPUBlendFactor_Constant;return true;
    case GL_ONE_MINUS_CONSTANT_ALPHA:o=WGPUBlendFactor_OneMinusConstant;return true;
    default:return false;
  }
}
bool mapBlendOp(GLenum m, WGPUBlendOperation& o) {
  switch(m){case GL_FUNC_ADD:o=WGPUBlendOperation_Add;return true;case GL_FUNC_SUBTRACT:o=WGPUBlendOperation_Subtract;return true;
    case GL_FUNC_REVERSE_SUBTRACT:o=WGPUBlendOperation_ReverseSubtract;return true;case GL_MIN:o=WGPUBlendOperation_Min;return true;
    case GL_MAX:o=WGPUBlendOperation_Max;return true;default:return false;}
}
WGPUCompareFunction mapDepthFuncRev(GLenum f) { // for reversed-Z depth compares (NOT stencil)
  switch(f){case GL_NEVER:return WGPUCompareFunction_Never;case GL_LESS:return WGPUCompareFunction_Greater;
    case GL_EQUAL:return WGPUCompareFunction_Equal;case GL_LEQUAL:return WGPUCompareFunction_GreaterEqual;
    case GL_GREATER:return WGPUCompareFunction_Less;case GL_NOTEQUAL:return WGPUCompareFunction_NotEqual;
    case GL_GEQUAL:return WGPUCompareFunction_LessEqual;case GL_ALWAYS:return WGPUCompareFunction_Always;
    default:return WGPUCompareFunction_Greater;}
}
WGPUCompareFunction mapDepthFunc(GLenum f) {
  switch(f){case GL_NEVER:return WGPUCompareFunction_Never;case GL_LESS:return WGPUCompareFunction_Less;
    case GL_EQUAL:return WGPUCompareFunction_Equal;case GL_LEQUAL:return WGPUCompareFunction_LessEqual;
    case GL_GREATER:return WGPUCompareFunction_Greater;case GL_NOTEQUAL:return WGPUCompareFunction_NotEqual;
    case GL_GEQUAL:return WGPUCompareFunction_GreaterEqual;case GL_ALWAYS:return WGPUCompareFunction_Always;
    default:return WGPUCompareFunction_Less;}
}
// T3: GL stencil op -> WebGPU. GL's "front" face == WebGPU front face (both
// follow glFrontFace / primitive.frontFace).
WGPUStencilOperation mapStencilOp(GLenum o) {
  switch(o){
    case GL_KEEP: return WGPUStencilOperation_Keep;
    case GL_ZERO: return WGPUStencilOperation_Zero;
    case GL_REPLACE: return WGPUStencilOperation_Replace;
    case GL_INCR: return WGPUStencilOperation_IncrementClamp;
    case GL_DECR: return WGPUStencilOperation_DecrementClamp;
    case GL_INVERT: return WGPUStencilOperation_Invert;
    case GL_INCR_WRAP: return WGPUStencilOperation_IncrementWrap;
    case GL_DECR_WRAP: return WGPUStencilOperation_DecrementWrap;
    default: return WGPUStencilOperation_Keep;
  }
}
int typeSize(GLenum t){ switch(t){case GL_FLOAT:case GL_INT:case GL_UNSIGNED_INT:return 4;
  case GL_SHORT:case GL_UNSIGNED_SHORT:return 2;case GL_UNSIGNED_BYTE:case GL_BYTE:return 1;default:return 0;} }
WGPUVertexFormat attribFormat(int kind,int size,GLenum type) {
  if (type==GL_FLOAT) {
    if(size==1)return WGPUVertexFormat_Float32; if(size==2)return WGPUVertexFormat_Float32x2;
    if(size==3)return WGPUVertexFormat_Float32x3; if(size==4)return WGPUVertexFormat_Float32x4;
  }
  if (type==GL_UNSIGNED_BYTE&&kind==2&&size==4) return WGPUVertexFormat_Unorm8x4; // color only
  return (WGPUVertexFormat)0; // sentinel: enum 0 unused in this header
}
int effStride(const Attrib& a){ return a.stride?a.stride:a.size*typeSize(a.type); }

// ------------------------------------------------------------ pass begin
void flushVolBatch();
void endPass() {
  flushVolBatch();
  if(!g_pass) return;
  wgpuRenderPassEncoderEnd(g_pass); wgpuRenderPassEncoderRelease(g_pass); g_pass=nullptr;
}
// Current render target size (FBO colour texture or canvas) for GL->WebGPU
// viewport/scissor Y flips.
int targetHeight() {
  if (S().boundFbo) { auto it=fboMap().find(S().boundFbo); if (it!=fboMap().end()) { TexObj* t=getTex(it->second.colorTex); if (t&&t->h>0) return t->h; } }
  return (int)g_canvasH;
}
int targetWidth() {
  if (S().boundFbo) { auto it=fboMap().find(S().boundFbo); if (it!=fboMap().end()) { TexObj* t=getTex(it->second.colorTex); if (t&&t->w>0) return t->w; } }
  return (int)g_canvasW;
}
// GL viewport/scissor are dynamic state: a change after the pass began must be
// applied to the ACTIVE pass encoder (T3 gate caught this: all later draws in a
// frame were still clipped to the first viewport of the pass).
void applyViewportToPass() {
  if (!g_pass) return;
  int th = targetHeight();
  uint32_t vw=S().vpSet?(uint32_t)S().vpW:(uint32_t)(S().boundFbo?0:g_canvasW), vh=S().vpSet?(uint32_t)S().vpH:(uint32_t)(S().boundFbo?0:g_canvasH);
  if (vw==0||vh==0) { // default to the target size when GL default viewport is in effect
    vw = S().boundFbo ? (uint32_t)std::max(1,targetWidth()) : g_canvasW;
    vh = (uint32_t)std::max(1,th);
  }
  float vx=S().vpSet?(float)S().vpX:0.f, vy=S().vpSet?(float)S().vpY:0.f;
  if (S().vpSet) vy = (float)th - vy - (float)vh;
  wgpuRenderPassEncoderSetViewport(g_pass,vx,vy,(float)vw,(float)vh,0.f,1.f);
  if (S().capScissor) {
    // GL clips the scissor to the framebuffer; WebGPU rejects anything outside
    // the render area, so intersect before handing it over.
    int32_t sx=S().scX, sy=(int32_t)th - S().scY - S().scH;
    int32_t sw=S().scW, sh=S().scH;
    int32_t x0=std::max(0,sx), y0=std::max(0,sy);
    int32_t x1=std::min((int32_t)targetWidth(), sx+sw), y1=std::min(th, sy+sh);
    wgpuRenderPassEncoderSetScissorRect(g_pass,(uint32_t)x0,(uint32_t)y0,
      (uint32_t)std::max(0,x1-x0),(uint32_t)std::max(0,y1-y0));
  }
}
// T3: resolve the views a pass on the bound framebuffer renders into.
// Materialises the FBO depth attachment lazily. Returns false if incomplete.
bool resolveTargetViews(WGPUTextureView* cv,WGPUTextureView* dv,int* tw,int* th) {
  if (!S().boundFbo) {
    *cv=g_frameView; *dv=g_depthView; *tw=(int)g_canvasW; *th=(int)g_canvasH; return true;
  }
  auto it=fboMap().find(S().boundFbo);
  if (it==fboMap().end()) return false;
  FboObj& f=it->second;
  if (!f.colorTex) { statusf("FBO %u: no colour attachment", S().boundFbo); return false; }
  TexObj* ct=getTex(f.colorTex);
  if (!ct) { statusf("FBO %u: colour texture %u missing", S().boundFbo, f.colorTex); return false; }
  uploadTexture(*ct);
  if (!ct->view) { statusf("FBO %u: colour texture has no GPU view", S().boundFbo); return false; }
  ct->gpuAuthoritative=true;   // rendered into: don't re-upload the stale shadow
  f.w=ct->w; f.h=ct->h;
  if (!f.depthTex && !f.depthRb) { statusf("FBO %u: no depth attachment", S().boundFbo); return false; }
  if (f.gpuDepthW!=f.w || f.gpuDepthH!=f.h || !f.gpuDepthView) {
    if (f.gpuDepthView) wgpuTextureViewRelease(f.gpuDepthView);
    if (f.gpuDepth) { wgpuTextureDestroy(f.gpuDepth); wgpuTextureRelease(f.gpuDepth); }
    WGPUTextureDescriptor td=WGPU_TEXTURE_DESCRIPTOR_INIT;
    td.label=WGPUStringView{"glwgpu-fbo-depth",WGPU_STRLEN};
    td.usage=WGPUTextureUsage_RenderAttachment|WGPUTextureUsage_CopySrc;
    td.dimension=WGPUTextureDimension_2D; td.size=WGPUExtent3D{(uint32_t)f.w,(uint32_t)f.h,1};
    td.format=kDepthFmt; td.mipLevelCount=1; td.sampleCount=1;
    f.gpuDepth=wgpuDeviceCreateTexture(g_dev,&td);
    f.gpuDepthView=wgpuTextureCreateView(f.gpuDepth,nullptr);
    f.gpuDepthW=f.w; f.gpuDepthH=f.h;
  }
  *cv=ct->view; *dv=f.gpuDepthView; *tw=f.w; *th=f.h;
  return true;
}
void ensurePass() {
  if (g_pass||!g_enc) return;
  if (!S().boundFbo && !acquireSurfaceTexture()) { setErr(GL_INVALID_OPERATION,"surface texture unavailable"); return; }
  WGPUTextureView cv=g_frameView, dv=g_depthView; int tw=(int)g_canvasW, th=(int)g_canvasH;
  if (!resolveTargetViews(&cv,&dv,&tw,&th)) { setErr(GL_INVALID_OPERATION,"render target incomplete"); return; }
  WGPURenderPassColorAttachment col{};
  col.view=cv; col.depthSlice=WGPU_DEPTH_SLICE_UNDEFINED;
  GLenum mask=S().frameClearMask;
  bool clearC=(mask&GL_COLOR_BUFFER_BIT)!=0;
  bool clearD=(mask&GL_DEPTH_BUFFER_BIT)!=0;
  bool clearS=(mask&GL_STENCIL_BUFFER_BIT)!=0;
  col.loadOp=clearC?WGPULoadOp_Clear:WGPULoadOp_Load; col.storeOp=WGPUStoreOp_Store;
  col.clearValue=WGPUColor{S().clearColor[0],S().clearColor[1],S().clearColor[2],S().clearColor[3]};
  WGPURenderPassDepthStencilAttachment ds{};
  ds.view=dv;
  ds.depthLoadOp=clearD?WGPULoadOp_Clear:WGPULoadOp_Load; ds.depthStoreOp=WGPUStoreOp_Store;
  ds.depthClearValue=1.f-(S().clearDepth<0?0:S().clearDepth>1?1:S().clearDepth); // reversed-Z: GL far (1) -> 0
  // T3: the depth attachment is depth24plus-stencil8 (has a stencil aspect),
  // so stencil load/store are REQUIRED (Undefined is a validation error there;
  // the T1 rule was the reverse for a depth-only attachment).
  ds.stencilLoadOp=clearS?WGPULoadOp_Clear:WGPULoadOp_Load; ds.stencilStoreOp=WGPUStoreOp_Store;
  ds.stencilClearValue=(uint32_t)(S().clearStencil&0xFF);
  WGPURenderPassDescriptor rp=WGPU_RENDER_PASS_DESCRIPTOR_INIT;
  rp.label=WGPUStringView{"glwgpu-pass",WGPU_STRLEN};
  rp.colorAttachmentCount=1; rp.colorAttachments=&col; rp.depthStencilAttachment=&ds;
  g_pass=wgpuCommandEncoderBeginRenderPass(g_enc,&rp);
  g_blendConstValid=false;
  g_lastPipe=nullptr; g_lastSlotCount=0; g_lastIdxBuf=nullptr; g_lastIdxOff=~0ull; g_lastStencilRef=0xFFFFFFFFu; g_lastBg=nullptr;
  // WebGPU stencil reference is dynamic pass state; GL keeps one ref per face
  // (front used; back ref only meaningful with separate front/back funcs).
  wgpuRenderPassEncoderSetStencilReference(g_pass,(uint32_t)(S().stRef[0]&0xFF));
  S().frameClearMask=0;   // consumed by this pass
  (void)tw; (void)th;
  applyViewportToPass();
}
static const int kUniformFloats = 640; // 2560 B; layout per WGSL struct comment in genWGSL (texgen planes repacked stride 4)
void fillUniforms(float* f, bool needNormal=true, bool lighting=true) {
  memset(f,0,kUniformFloats*4);
  const Mat4& mv=S().stacks[0].st.back();
  const Mat4& pr=S().stacks[1].st.back();
  { // PERF: consecutive draws very often share MV/proj (same object); memoize
    // the matrix products (mulM + normalMatrixOf are the costly parts).
    static Mat4 s_mv,s_pr,s_mvp; static float s_nm[16]; static bool s_valid=false;
    if (!s_valid || memcmp(mv.m,s_mv.m,64)!=0 || memcmp(pr.m,s_pr.m,64)!=0) {
      s_mv=mv; s_pr=pr; s_mvp=mulM(toWebGPUProj(pr),mv);
      normalMatrixOf(mv,s_nm);
      s_valid=true;
    }
    memcpy(f+0,s_mvp.m,64); memcpy(f+16,mv.m,64);
    if (needNormal) memcpy(f+32,s_nm,64);
  }
  for (int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) memcpy(f+(u<4?48+u*16:444+(u-4)*16), texMatOf(u).m, 64);
  memcpy(f+112,S().curColor,16);
  memcpy(f+116,S().modelAmbient,16);
  memcpy(f+120,S().matAmbient,16); memcpy(f+124,S().matDiffuse,16);
  memcpy(f+128,S().matSpecular,16); memcpy(f+132,S().matEmission,16);
  for (int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) {
    memcpy(f+(u<4?136+u*4:508+(u-4)*4),S().units[u].envColor,16);
    float sb[4]={S().units[u].rgbScale,S().units[u].rgbBias,S().units[u].alphaScale,S().units[u].alphaBias};
    memcpy(f+(u<4?152+u*4:524+(u-4)*4),sb,16);
  }
  memcpy(f+168,S().fog.color,16);
  { float fp[4]={ S().fog.mode==GL_LINEAR?0.f:(S().fog.mode==GL_EXP?1.f:2.f),
                  S().fog.density,S().fog.start,S().fog.end };
    memcpy(f+172,fp,16); }
  for (int i=0;i<8 && lighting;i++) {
    if (!S().lights[i].enabled) continue; // PERF: shader reads only mask-enabled lights
    memcpy(f+176+i*4,S().lights[i].posEye,16);
    memcpy(f+208+i*4,S().lights[i].ambient,16);
    memcpy(f+240+i*4,S().lights[i].diffuse,16);
    memcpy(f+272+i*4,S().lights[i].specular,16);
    float at[4]={S().lights[i].kc,S().lights[i].kl,S().lights[i].kq,S().lights[i].spotExp};
    memcpy(f+304+i*4,at,16);
    float sp2[4]={S().lights[i].spotDirEye[0],S().lights[i].spotDirEye[1],S().lights[i].spotDirEye[2],S().lights[i].spotCutCos};
    memcpy(f+336+i*4,sp2,16);
  }
  f[368]=S().shininess; f[369]=S().alphaRef; f[370]=S().capNormalize?1.f:0.f;
  f[371]=S().capLocalViewer?1.f:0.f; // params.w = local-viewer flag (fogOnFlag was unused in WGSL)
  memcpy(f+372,S().nv.constColor[0],16); memcpy(f+376,S().nv.constColor[1],16);
  { bool anyTG=false; for(int u=0;u<GLW_MAX_TEXTURE_UNITS && !anyTG;u++) for(int c=0;c<4;c++) if(S().units[u].tg[c].enabled) anyTG=true;
    if (anyTG) for (int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) for (int c=0;c<4;c++) {
      const float* pl = (S().units[u].tg[c].mode==GL_OBJECT_LINEAR) ? S().units[u].tg[c].objPlane
                                                                 : S().units[u].tg[c].eyePlane;
      memcpy(f+(u<4?380+(u*4+c)*4:540+((u-4)*4+c)*4), pl, 16);
    } } // PERF: planes unread when no texgen enabled anywhere
  { bool anyClip=false; for(int i=0;i<6;i++) if(S().capClip[i]) anyClip=true;
    if (anyClip) for (int i=0;i<6;i++) {
      const float* o = S().clipPlane[i];
      float eye[4]={0,0,0,0};
      for(int r=0;r<4;r++) for(int c=0;c<4;c++) eye[r] += mv.m[c*4+r]*o[c];
      memcpy(f+604+i*4, eye, 16);
    } } // PERF: planes unread when no clip plane enabled
}

// draw core shared by DrawArrays/DrawElements (index conversion done by caller)
struct DrawAttribs { int first=0; }; // vertex offset base for client/VBO arrays
// Shadow-volume batching: Ogre issues one tiny indexed draw per caster per stencil
// pass (16 verts / 69 indices). Consecutive volume draws with equal depth/stencil
// state are merged: the first draw of a batch runs doDraw in capture mode (position
// attrib only, MV=identity) to resolve pipeline/bind group/uniform slot; later draws
// append eye-space verts. Colour writes are off, so only position/depth/stencil matter.
struct VolKey { GLenum st[8]; GLint ref[2]; GLuint rm[2], wm[2]; int cull; GLenum cf, ff, df; int dt, dm, po; float pu, pf; float pr[16]; GLuint fbo; int sc; };
struct VolBatch { std::vector<float> v; std::vector<uint32_t> idx; VolKey key{};
  WGPURenderPipeline pipe=nullptr; WGPUBindGroup bg=nullptr; uint32_t dyn=0, sr=0; bool active=false; };
// Ogre (no two-sided stencil) alternates incr/decr passes per caster, so up to 4 batches
// (zfail/zpass x incr/decr) are open at once and flushed in first-appearance order.
// Batched draws use INCR_WRAP/DECR_WRAP so per-pixel counts are order-independent
// (equivalent for the NOTEQUAL-0 receive test while fewer than 256 volumes overlap).
VolBatch g_vbs[4]; int g_vbN=0; VolBatch* g_vbCap=nullptr; bool g_volCapture=false, g_volCaptured=false;
void flushOneVol(VolBatch& g_vb) {
  if (!g_vb.active) return;
  g_vb.active=false;
  if (g_vb.idx.empty() || !g_pass && !S().inFrame) { g_vb.v.clear(); g_vb.idx.clear(); return; }
  volRingReserve(g_vb.v.size(),g_vb.idx.size());
  WGPUBuffer vb=g_volRingVB, ib=g_volRingIB;
  uint32_t firstIdx=(uint32_t)g_volStageI.size(); int32_t baseV=(int32_t)(g_volStageV.size()/3); // 3 floats/vertex (eye-space xyz)
  g_volStageV.insert(g_volStageV.end(),g_vb.v.begin(),g_vb.v.end());
  g_volStageI.insert(g_volStageI.end(),g_vb.idx.begin(),g_vb.idx.end());
  ensurePass();
  if (g_vb.pipe!=g_lastPipe) { wgpuRenderPassEncoderSetPipeline(g_pass,g_vb.pipe); g_lastPipe=g_vb.pipe; }
  if (g_vb.bg!=g_lastBg || g_vb.dyn!=g_lastDynOff) { wgpuRenderPassEncoderSetBindGroup(g_pass,0,g_vb.bg,1,&g_vb.dyn); g_lastBg=g_vb.bg; g_lastDynOff=g_vb.dyn; }
  if (g_vb.sr!=g_lastStencilRef) { wgpuRenderPassEncoderSetStencilReference(g_pass,g_vb.sr); g_lastStencilRef=g_vb.sr; }
  if (!(g_lastSlotCount>=1 && g_lastSlotBuf[0]==vb)) { wgpuRenderPassEncoderSetVertexBuffer(g_pass,0,vb,0,WGPU_WHOLE_SIZE);
    g_lastSlotBuf[0]=vb; if (g_lastSlotCount<1) g_lastSlotCount=1; }
  if (ib!=g_lastIdxBuf || g_lastIdxFmt!=WGPUIndexFormat_Uint32 || g_lastIdxOff!=0) {
    wgpuRenderPassEncoderSetIndexBuffer(g_pass,ib,WGPUIndexFormat_Uint32,0,WGPU_WHOLE_SIZE);
    g_lastIdxBuf=ib; g_lastIdxFmt=WGPUIndexFormat_Uint32; g_lastIdxOff=0; }
  wgpuRenderPassEncoderDrawIndexed(g_pass,(uint32_t)g_vb.idx.size(),1,firstIdx,baseV,0);
  g_vb.v.clear(); g_vb.idx.clear();
}
void flushVolBatch() {
  if (!g_vbN) return;
  int n=g_vbN; g_vbN=0;
  for (int i=0;i<n;i++) flushOneVol(g_vbs[i]);
}
void doDraw(GLenum mode, bool indexed, uint32_t indexCount, WGPUBuffer idxBuf,
            WGPUIndexFormat idxFmt, uint32_t idxOffset, uint32_t vertexCountHint, int first) {
  if (!S().inFrame||!g_ready) { setErr(GL_INVALID_OPERATION,"draw outside glwBeginFrame/glwEndFrame"); return; }
  if (!g_volCapture) flushVolBatch();
  State& s=S();
  // topology
  WGPUPrimitiveTopology topo=WGPUPrimitiveTopology_TriangleList; bool quads=false;
  switch(mode){case GL_TRIANGLES:topo=WGPUPrimitiveTopology_TriangleList;break;
    case GL_TRIANGLE_STRIP:topo=WGPUPrimitiveTopology_TriangleStrip;break;
    case GL_LINES:topo=WGPUPrimitiveTopology_LineList;break;
    case GL_LINE_STRIP:topo=WGPUPrimitiveTopology_LineStrip;break;
    case GL_POINTS:topo=WGPUPrimitiveTopology_PointList;break;
    case GL_QUADS:quads=true;topo=WGPUPrimitiveTopology_TriangleList;break;
    case GL_TRIANGLE_FAN: setErr(GL_INVALID_OPERATION,"GL_TRIANGLE_FAN unsupported in T1 (use TRIANGLES)"); return;
    default: setErr(GL_INVALID_ENUM,"bad draw mode"); return;}
  // shader key
  ShaderKey k; k.lighting=s.capLighting;
  if (k.lighting) for(int i=0;i<8;i++) if(s.lights[i].enabled) k.lightMask|=(1<<i);
  k.hasNormal=s.att[1].enabled; k.hasColor=s.att[2].enabled;
  k.flat=(s.shade==GL_FLAT); k.fogOn=s.fog.enabled; k.sepSpec=s.sepSpec;
  if (s.capColorMaterial) {
    switch(s.colorMaterialMode){ case GL_AMBIENT:k.cmMode=1;break; case GL_DIFFUSE:k.cmMode=2;break;
      case GL_SPECULAR:k.cmMode=4;break; case GL_EMISSION:k.cmMode=8;break;
      case GL_AMBIENT_AND_DIFFUSE:k.cmMode=3;break; default:break; }
  }
  k.nvOn=s.nv.enabled;
  for(int i=0;i<6;i++) if(s.capClip[i]) k.clipMask|=(1<<i);
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){
    k.texUsed[u]=s.units[u].enabled2D;
    k.hasTexAttrib[u]=k.texUsed[u]&&s.att[3+u].enabled;
    k.envMode[u]=s.units[u].envMode;
    int code=0;
    for(int c=0;c<4;c++) if(s.units[u].tg[c].enabled){
      int mc=1; switch(s.units[u].tg[c].mode){ case GL_OBJECT_LINEAR:mc=2;break;
        case GL_SPHERE_MAP:mc=3;break; case GL_NORMAL_MAP:mc=4;break;
        case GL_REFLECTION_MAP:mc=5;break; default:mc=1;break; }
      code |= (mc<<(c*3));
    }
    k.texgenCode[u]=code;
    // attrib still bound in layout even if texgen overrides values; but if ALL
    // coords texgen'd the attrib input is harmless-declared (gen keeps it).
    if (s.units[u].enabled2D && s.units[u].envMode==GL_COMBINE) {
      const TexUnit& tu=s.units[u];
      auto cmix=[&](uint64_t v){ k.combHash^=v; k.combHash*=1099511628211ull; };
      cmix((uint64_t)u); cmix(tu.combRGB); cmix(tu.combAlpha);
      for(int a=0;a<3;a++){ cmix(tu.srcRGB[a]); cmix(tu.srcAlpha[a]); }
      for(int a=0;a<3;a++){ cmix(tu.opRGB[a]); cmix(tu.opAlpha[a]); }
      // TEXTUREn combine sources sample that unit's texture (tx<n>).
      for (int a=0;a<3;a++) {
        GLenum sr=tu.srcRGB[a], sa=tu.srcAlpha[a];
        if (sr>=(GLenum)GL_TEXTURE0 && sr<(GLenum)(GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS)) k.texUsed[sr-GL_TEXTURE0]=true;
        if (sa>=(GLenum)GL_TEXTURE0 && sa<(GLenum)(GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS)) k.texUsed[sa-GL_TEXTURE0]=true;
      }
    }
  }
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) k.hasTexAttrib[u]=k.texUsed[u]&&s.att[3+u].enabled;
  if (k.nvOn) {
    auto scanSrc=[&](GLenum src){ for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) if(src==(GLenum)(GL_TEXTURE0+u)) k.texUsed[u]=true; };
    for(int stg=0;stg<s.nv.numStages && stg<2;stg++) for(int i=0;i<3;i++) scanSrc(s.nv.st[stg].in[i].src);
    scanSrc(s.nv.finRGB[0].src); scanSrc(s.nv.finRGB[1].src);
    scanSrc(s.nv.finAlpha[0].src); scanSrc(s.nv.finAlpha[1].src);
    // nvHash: full config fingerprint (generator reads S().nv at creation)
    auto nmix=[&](uint64_t v){ k.nvHash^=v; k.nvHash*=1099511628211ull; };
    auto nmixf=[&](float f){ uint32_t u2; memcpy(&u2,&f,4); nmix(u2); };
    for(int stg=0;stg<2;stg++){
      nmix((uint64_t)stg);
      nmix(s.nv.st[stg].in[0].src); nmix(s.nv.st[stg].in[0].mapping); nmix(s.nv.st[stg].in[0].component); nmix(s.nv.st[stg].in[0].bias); nmix(s.nv.st[stg].in[0].scale); nmixf(s.nv.st[stg].in[0].scaleX);
      nmix(s.nv.st[stg].in[1].src); nmix(s.nv.st[stg].in[1].mapping);
      nmix(s.nv.st[stg].in[2].src); nmix(s.nv.st[stg].in[2].mapping);
      nmix(s.nv.st[stg].abDisc); nmix(s.nv.st[stg].cdDisc); nmix(s.nv.st[stg].cdMux);
      nmixf(s.nv.st[stg].scaleX); nmixf(s.nv.st[stg].biasX);
    }
    nmix(s.nv.finRGB[0].src); nmix(s.nv.finRGB[1].src); nmix(s.nv.finAlpha[0].src); nmix(s.nv.finAlpha[1].src);
  }
  k.alphaTest=s.capAlphaTest; k.alphaFunc=s.alphaFunc;
  

  
  
  
  

  uint64_t keyHash=k.hash64();
  auto shaderIt=g_shaderCache.find(keyHash); const std::string* shaderStrPtr=(shaderIt==g_shaderCache.end())?nullptr:&shaderIt->second; // no per-draw WGSL copy on cache hit
  // vertex slots (fixed arrays: no per-draw heap allocation; <=11 attribs)
  struct SlotInfo { WGPUBuffer buf=nullptr; uint64_t stride=0; int nAttrs=0; WGPUVertexAttribute wa[3+40]; };
  SlotInfo slots[3+40]; int nSlots=0;
  uint64_t vlayoutHash=1469598103934665603ull;
  // attrib index -> location: pos0 normal1 color2 tex0..3 = 3..6
  for (int ai=0;ai<3+GLW_MAX_TEXTURE_UNITS;ai++) {
    const Attrib& a=s.att[ai]; if(!a.enabled) continue;
    WGPUVertexFormat fmt=attribFormat(ai,a.size,a.type);
    if ((int)fmt==0) { setErr(GL_INVALID_ENUM,"vertex attrib type/size unsupported in T1 (FLOAT, or UBYTE color4)"); return; }
    int stride=effStride(a); if(!stride) { setErr(GL_INVALID_VALUE,"bad attrib stride"); return; }
    uint64_t off=a.offset + (indexed?0:(uint64_t)first*(uint64_t)stride);
    WGPUBuffer buf=nullptr;
    if (a.buffer) {
      BufObj* b=getBuf(a.buffer); if(!b){setErr(GL_INVALID_OPERATION,"attrib VBO deleted");return;}
      buf=ensureGpuBuf(*b); if(!buf){setErr(GL_INVALID_OPERATION,"attrib VBO empty");return;}
    } else {
      if(!a.clientPtr){setErr(GL_INVALID_OPERATION,"client attrib has no pointer");return;}
      // span copy: first..last vertex (count from hint; for indexed, hint=vertexCount)
      uint32_t cnt=vertexCountHint; if(!cnt){setErr(GL_INVALID_OPERATION,"cannot determine client vertex count");return;}
      const uint8_t* base=(const uint8_t*)a.clientPtr;
      uint32_t startV=(uint32_t)first;
      const uint8_t* p0=base+(size_t)(a.offset) + (size_t)startV*stride;
      size_t span=(size_t)(cnt-startV>0? (cnt-startV-1):0)*stride + (size_t)a.size*typeSize(a.type);
      if (indexed) { // offset already relative to clientPtr base at vertex 0; span from vertex0
        p0=base+(size_t)a.offset; span=(size_t)(cnt?cnt-1:0)*stride+(size_t)a.size*typeSize(a.type); off=a.offset;
      }
      { uint64_t sh=1469598103934665603ull;
        sh ^= (uint64_t)(ai+1)*0x9E3779B97F4A7C15ull; sh*=1099511628211ull;
        sh ^= (uint64_t)(uintptr_t)p0; sh*=1099511628211ull;
        sh ^= (uint64_t)span; sh*=1099511628211ull;
        sh ^= (uint64_t)(uint32_t)stride; sh*=1099511628211ull;
        buf=makeScratchPooled(p0,span,WGPUBufferUsage_Vertex,"glwgpu-client",sh); }
      if (!indexed) off=0;
    }
    // Slot sharing by buffer identity (linear scan; <=11 slots). Client
    // spans always get fresh/pooled-distinct buffers per attrib, so only
    // VBO attribs sharing one buffer actually merge.
    int si=-1;
    if (a.buffer) for (int q=0;q<nSlots;q++) if (slots[q].buf==buf) { si=q; break; }
    if (si<0) { si=nSlots++; slots[si].buf=buf; slots[si].stride=(uint64_t)stride; slots[si].nAttrs=0; }
    if (slots[si].stride!=(uint64_t)stride) { setErr(GL_INVALID_OPERATION,"attribs sharing a buffer need same stride in T1 (interleaved ok if stride set)"); return; }
    WGPUVertexAttribute wa{}; wa.format=fmt; wa.offset=off; wa.shaderLocation=(uint32_t)ai;
    slots[si].wa[slots[si].nAttrs++]=wa;
    vlayoutHash ^= (uint64_t)(ai+1)*0x9E3779B97F4A7C15ull; vlayoutHash*=1099511628211ull;
    vlayoutHash ^= (uint64_t)fmt; vlayoutHash*=1099511628211ull;
    vlayoutHash ^= (uint64_t)off; vlayoutHash*=1099511628211ull;
    vlayoutHash ^= (uint64_t)(uint32_t)stride; vlayoutHash*=1099511628211ull;
  }
  if (!s.att[0].enabled) { setErr(GL_INVALID_OPERATION,"GL_VERTEX_ARRAY not enabled for draw"); return; }
  // uniforms + bind group. PERF: one uniform arena buffer with dynamic
  // offsets (slot per draw, ring of 16384) + bind-group cache keyed by
  // texture views/samplers only. Creating both per draw dominated frame
  // time on real GPUs. Arena slots recycle only after 16384 draws, far past
  // submit (queue ordering protects cross-frame reuse regardless).
  float uf[kUniformFloats];
  { bool tgN=false; for(int u2=0;u2<GLW_MAX_TEXTURE_UNITS && !tgN;u2++) for(int c=0;c<4;c++) if(((k.texgenCode[u2]>>(c*3))&7)>=3) tgN=true;
    bool needN = (k.lighting && !k.flat) || k.hasNormal || tgN;
    fillUniforms(uf, needN, k.lighting); }
  // zBias.y: shadow-volume draws push depth away (reversed-Z) past coplanar caster
  // surfaces by 2^-14 relative; float depth lacks D24 rounding (zfail bands otherwise).
  if (s.capStencil && !s.colorMaskR && !s.colorMaskG && !s.colorMaskB && !s.colorMaskA) uf[629] = 1.f/16384.f;
  if (!g_uniArena) {
    WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT;
    bd.label=WGPUStringView{"glwgpu-uniform-arena",WGPU_STRLEN};
    bd.usage=WGPUBufferUsage_Uniform|WGPUBufferUsage_CopyDst;
    bd.size=(uint64_t)kUniformFloats*4*16384; bd.mappedAtCreation=WGPU_FALSE;
    g_uniArena=wgpuDeviceCreateBuffer(g_dev,&bd);
  }
  WGPUBuffer ubuf=g_uniArena;
  // Batch: append this draw's uniforms to the CPU staging buffer; one
  // queue.writeBuffer per flush (EndFrame / mid-frame submit) instead of
  // one per draw. Slots are sequential within a flush segment.
  if (g_uniCpu.size() >= (size_t)kUniformFloats*16384) flushUniforms();
  uint32_t dynOffset;
  // PERF: a block byte-identical to the previous draw's reuses its slot (no append/upload)
  // and lets SetBindGroup be skipped. Tail compare self-invalidates after flushUniforms.
  if (g_uniCpu.size()>=(size_t)kUniformFloats && memcmp(g_uniCpu.data()+g_uniCpu.size()-kUniformFloats,uf,kUniformFloats*4)==0)
    dynOffset=(uint32_t)((g_uniCpu.size()-kUniformFloats)*4);
  else { dynOffset=(uint32_t)(g_uniCpu.size()*4); g_uniCpu.insert(g_uniCpu.end(), uf, uf+kUniformFloats); }
  WGPUBindGroupEntry be[1+2*GLW_MAX_TEXTURE_UNITS]{};
  be[0].binding=0; be[0].buffer=ubuf; be[0].offset=0; be[0].size=kUniformFloats*4;
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){
    WGPUTextureView tv=g_dummyView; WGPUSampler smp=g_dummySamp;
    GLuint tid=s.units[u].bound; TexObj* t=(tid&&k.texUsed[u])?getTex(tid):nullptr;
    if (t) { uploadTexture(*t); if(t->view)tv=t->view; smp=ensureSampler(*t); }
    be[1+u*2].binding=1+u*2; be[1+u*2].textureView=tv;
    be[2+u*2].binding=2+u*2; be[2+u*2].sampler=smp;
  }
  WGPUBindGroup bg=nullptr;
  {
    uint64_t bh=1469598103934665603ull;
    for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){
      bh ^= (uint64_t)(uintptr_t)be[1+u*2].textureView; bh*=1099511628211ull;
      bh ^= (uint64_t)(uintptr_t)be[2+u*2].sampler; bh*=1099511628211ull;
    }
    auto bit=g_bgCache.find(bh);
    if (bit!=g_bgCache.end()) bg=bit->second;
    else {
      WGPUBindGroupDescriptor bgd=WGPU_BIND_GROUP_DESCRIPTOR_INIT;
      bgd.label=WGPUStringView{"glwgpu-bg",WGPU_STRLEN}; bgd.layout=g_bgl; bgd.entryCount=1+2*GLW_MAX_TEXTURE_UNITS; bgd.entries=be;
      if (g_bgCache.size()>4096) bgCacheClear();
      bg=wgpuDeviceCreateBindGroup(g_dev,&bgd);
      g_bgCache[bh]=bg;
    }
  }
  // pipeline (cache key)
  WGPUBlendFactor sf=WGPUBlendFactor_One,df=WGPUBlendFactor_Zero,sa=WGPUBlendFactor_One,da=WGPUBlendFactor_Zero;
  WGPUBlendOperation eq=WGPUBlendOperation_Add,eqa=WGPUBlendOperation_Add;
  bool blendOk=!s.capBlend || (mapBlendFactor(s.blendSrcRGB,sf)&&mapBlendFactor(s.blendDstRGB,df)&&
             mapBlendFactor(s.blendSrcA,sa)&&mapBlendFactor(s.blendDstA,da)&&
             mapBlendOp(s.blendEqRGB,eq)&&mapBlendOp(s.blendEqA,eqa));
  if(!blendOk){setErr(GL_INVALID_ENUM,"blend factor/equation unsupported");return;}
  WGPUColorWriteMask wm=0;
  if(s.colorMaskR)wm|=WGPUColorWriteMask_Red; if(s.colorMaskG)wm|=WGPUColorWriteMask_Green;
  if(s.colorMaskB)wm|=WGPUColorWriteMask_Blue; if(s.colorMaskA)wm|=WGPUColorWriteMask_Alpha;

  int32_t dBias=s.capPolyOffsetFill?-(s.capStencil?1:8)*(int32_t)lroundf(s.polyUnits):0; // negated for reversed-Z; x8 non-stencil only: float-depth bias conversion for decal/overlay quads (star tex51 + clothing overlays need ~24 units; stencil/shadow passes keep x1 to avoid flicker) // negated for reversed-Z; x8 for non-stencil decal draws: Depth24Plus float-depth bias conversion needs ~24 units where WebGL fixed depth needs 3 (Thrillville star tex51 platform mean 75->23); stencil/shadow passes keep x1 (flicker)
  float dSlope=s.capPolyOffsetFill?-s.polyFactor:0.f;
  // WebGPU requires depthBias/depthBiasSlopeScale == 0 for Point/Line
  // topologies; the engine keeps polygon-offset state set while drawing
  // lines (tool previews), which otherwise invalidates the whole pipeline
  // (observed live: black screen on tool equip, D3D12 Dawn validation).
  if (topo!=WGPUPrimitiveTopology_TriangleList && topo!=WGPUPrimitiveTopology_TriangleStrip) { dBias=0; dSlope=0.f; }
  // (stencil state is mixed into the pipeline hash below)
  // FBO colour textures are RGBA8Unorm; the default framebuffer is the
  // surface format. Pipelines embed the target format, so it is part of the key.
  WGPUTextureFormat colorFmt = S().boundFbo ? WGPUTextureFormat_RGBA8Unorm : g_surfFmt;
  // PERF: 64-bit FNV hash of all pipeline-relevant state as the cache key
  // (building+hashing the ~1KB string key per draw was a top CPU cost).
  uint64_t ph=1469598103934665603ull;
  auto phMix=[&](uint64_t v){ ph^=v; ph*=1099511628211ull; };
  phMix(keyHash);
  phMix((uint64_t)colorFmt); phMix((uint64_t)topo);
  phMix((uint64_t)(s.capCull?(s.cullFace==GL_FRONT?1:2):0)); phMix(s.frontFace==GL_CW?1:0);
  phMix(s.capDepthTest?(uint64_t)s.depthFunc:999); phMix(s.depthMask?1:0);
  phMix(s.capBlend?1:0); phMix((uint64_t)sf); phMix((uint64_t)df); phMix((uint64_t)sa); phMix((uint64_t)da); phMix((uint64_t)eq); phMix((uint64_t)eqa);
  phMix((uint64_t)wm); phMix((uint64_t)(uint32_t)dBias);
  { uint32_t fb; memcpy(&fb,&dSlope,4); phMix(fb); }
  if (s.capStencil) {
    phMix(1); phMix(s.stFunc[0]); phMix((uint64_t)(uint32_t)s.stRef[0]); phMix(s.stReadMask[0]); phMix(s.stWriteMask[0]);
    phMix(s.stFail[0]); phMix(s.stDpFail[0]); phMix(s.stDpPass[0]);
    phMix(s.stFunc[1]); phMix((uint64_t)(uint32_t)s.stRef[1]);
    phMix(s.stFail[1]); phMix(s.stDpFail[1]); phMix(s.stDpPass[1]);
  } else phMix(0);
  phMix(vlayoutHash);
  WGPURenderPipeline pipe=nullptr;
  auto pit=g_pipeCache.find(ph);
  if (pit!=g_pipeCache.end()) pipe=pit->second;
  else {
    if (!shaderStrPtr) { shaderStrPtr=&g_shaderCache.emplace(keyHash,genWGSL(k)).first->second; }
    WGPUShaderSourceWGSL wgsl=WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl.code=WGPUStringView{shaderStrPtr->data(),shaderStrPtr->size()};
    WGPUShaderModuleDescriptor smd=WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    smd.label=WGPUStringView{"glwgpu-shader",WGPU_STRLEN}; smd.nextInChain=&wgsl.chain;
    WGPUShaderModule mod=wgpuDeviceCreateShaderModule(g_dev,&smd);
    std::vector<WGPUVertexBufferLayout> vbls; std::vector<std::vector<WGPUVertexAttribute>> attrStore;
    for(int i=0;i<nSlots;i++){ std::vector<WGPUVertexAttribute> v; v.reserve(slots[i].nAttrs); for(int q2=0;q2<slots[i].nAttrs;q2++) v.push_back(slots[i].wa[q2]); attrStore.push_back(std::move(v)); }
    for(int i=0;i<nSlots;i++){ WGPUVertexBufferLayout v{}; v.stepMode=WGPUVertexStepMode_Vertex;
      v.arrayStride=slots[i].stride; v.attributeCount=attrStore[i].size(); v.attributes=attrStore[i].data(); vbls.push_back(v); }
    WGPUBlendState blend{}; blend.color.operation=eq; blend.color.srcFactor=sf; blend.color.dstFactor=df;
    blend.alpha.operation=eqa; blend.alpha.srcFactor=sa; blend.alpha.dstFactor=da;
    WGPUColorTargetState tgt{}; tgt.format=colorFmt; tgt.writeMask=wm; tgt.blend=s.capBlend?&blend:nullptr;
    WGPUDepthStencilState ds{}; ds.format=kDepthFmt;
    ds.depthWriteEnabled=(s.capDepthTest&&s.depthMask)?WGPUOptionalBool_True:WGPUOptionalBool_False;
    ds.depthCompare=s.capDepthTest?mapDepthFuncRev(s.depthFunc):WGPUCompareFunction_Always;
    ds.depthBias=dBias; ds.depthBiasSlopeScale=dSlope; ds.depthBiasClamp=0.f;
    // T3: stencil face state; when STENCIL_TEST is off keep Always/Keep so the
    // pipeline never depends on leftover stencil values.
    if (s.capStencil) {
      ds.stencilFront.compare=mapDepthFunc(s.stFunc[0]);
      ds.stencilFront.failOp=mapStencilOp(s.stFail[0]);
      ds.stencilFront.depthFailOp=mapStencilOp(s.stDpFail[0]);
      ds.stencilFront.passOp=mapStencilOp(s.stDpPass[0]);
      ds.stencilBack.compare=mapDepthFunc(s.stFunc[1]);
      ds.stencilBack.failOp=mapStencilOp(s.stFail[1]);
      ds.stencilBack.depthFailOp=mapStencilOp(s.stDpFail[1]);
      ds.stencilBack.passOp=mapStencilOp(s.stDpPass[1]);
      ds.stencilReadMask=(uint32_t)s.stReadMask[0];
      ds.stencilWriteMask=(uint32_t)s.stWriteMask[0];
      // Shadow-receive pass (NOTEQUAL + all KEEP): apply the engine's stored
      // polygon-offset units as depth bias even though the offset cap is off
      // in GL state. Measured: this is what suppresses the volume depth-acne
      // bands along plate edges (settled diff 91 -> 32 with it, all else equal).
      if (s.stFunc[0]==GL_NOTEQUAL && s.stFunc[1]==GL_NOTEQUAL &&
          s.stFail[0]==GL_KEEP && s.stDpFail[0]==GL_KEEP && s.stDpPass[0]==GL_KEEP &&
          s.stFail[1]==GL_KEEP && s.stDpFail[1]==GL_KEEP && s.stDpPass[1]==GL_KEEP)
        ds.depthBias += (int32_t)lroundf(s.polyUnits);
      // Zfail volume draws keep the state's real (reversed) depth compare.
      // Measured Crossroads exact-match (vs WebGL ref): real depth + garbage-
      // triangle filter (glDrawElements) 81.9%/mean 5.2 with sky band exact;
      // depth=Never (always-fail) + filter 76.0%/7.3; Never without filter
      // 66.5%/13.3 (sky undarkened); real depth without filter is a heap-
      // layout lottery (43.7%..89.3% across builds) from garbage-vertex
      // triangles whose stencil marking depends on translator heap bytes
      // that gl4es happened to share with the engine. Real depth + filter
      // is the deterministic best. Residual diffs: pixels gl4es darkened via
      // its heap garbage, and Vulkan-vs-ANGLE clipping divergence.
      // Shadow-volume pass: use reversed LEQUAL instead of the state's LESS.
      // At coplanar caster/receiver surfaces LESS fails volume faces relying
      // on zfail caps; LEQUAL passes them via zpass ops, which matched the
      // reference renderer's clean edges in settled-camera tests.
      if (wm==0 &&
          (s.stDpPass[0]==GL_INCR||s.stDpPass[0]==GL_DECR||s.stDpPass[0]==GL_INCR_WRAP||s.stDpPass[0]==GL_DECR_WRAP||
           s.stDpPass[1]==GL_INCR||s.stDpPass[1]==GL_DECR||s.stDpPass[1]==GL_INCR_WRAP||s.stDpPass[1]==GL_DECR_WRAP))
        ; // complete volumes (filter removed 12-13) need the real compare: LEQUAL self-shadows receivers
      // stencil reference is DYNAMIC state in WebGPU (set per pass), not pipeline state.
    } else {
      ds.stencilFront.compare=WGPUCompareFunction_Always; ds.stencilFront.failOp=WGPUStencilOperation_Keep;
      ds.stencilFront.depthFailOp=WGPUStencilOperation_Keep; ds.stencilFront.passOp=WGPUStencilOperation_Keep;
      ds.stencilBack=ds.stencilFront;
      ds.stencilReadMask=0xFFFFFFFFu; ds.stencilWriteMask=0xFFFFFFFFu;
    }


    WGPURenderPipelineDescriptor pd=WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    pd.label=WGPUStringView{"glwgpu-pipe",WGPU_STRLEN}; pd.layout=g_pl;
    pd.vertex.module=mod; pd.vertex.entryPoint=WGPUStringView{"vsMain",WGPU_STRLEN};
    pd.vertex.bufferCount=vbls.size(); pd.vertex.buffers=vbls.data();
    pd.primitive.topology=topo;
    pd.primitive.frontFace=s.frontFace==GL_CW?WGPUFrontFace_CW:WGPUFrontFace_CCW;
    pd.primitive.cullMode=!s.capCull?WGPUCullMode_None:(s.cullFace==GL_FRONT?WGPUCullMode_Front:WGPUCullMode_Back);
    pd.multisample.count=1; pd.multisample.mask=0xFFFFFFFFu; pd.depthStencil=&ds;
    WGPUFragmentState fs{}; fs.module=mod; fs.entryPoint=WGPUStringView{"fsMain",WGPU_STRLEN};
    fs.targetCount=1; fs.targets=&tgt; pd.fragment=&fs;
    pipe=wgpuDeviceCreateRenderPipeline(g_dev,&pd);
    wgpuShaderModuleRelease(mod);
    g_pipeCache[ph]=pipe;
    statusf("pipeline created key=%llx",(unsigned long long)ph);
  }
  if (g_volCapture) { g_vbCap->pipe=pipe; g_vbCap->bg=bg; g_vbCap->dyn=dynOffset; g_vbCap->sr=(uint32_t)(s.stRef[0]&0xFF); g_volCaptured=true; return; }
  ensurePass();
  if (pipe!=g_lastPipe) { wgpuRenderPassEncoderSetPipeline(g_pass,pipe); g_lastPipe=pipe; }
  if (bg!=g_lastBg || dynOffset!=g_lastDynOff) { wgpuRenderPassEncoderSetBindGroup(g_pass,0,bg,1,&dynOffset); g_lastBg=bg; g_lastDynOff=dynOffset; }
  if (!g_blendConstValid || memcmp(g_lastBlendConst,s.blendConst,sizeof(g_lastBlendConst))!=0) {
    WGPUColor bc{s.blendConst[0],s.blendConst[1],s.blendConst[2],s.blendConst[3]};
    wgpuRenderPassEncoderSetBlendConstant(g_pass,&bc);
    memcpy(g_lastBlendConst,s.blendConst,sizeof(g_lastBlendConst)); g_blendConstValid=true; }
  // Stencil reference is dynamic WebGPU pass state: GL changes it between
  // draws (shadow-volume vs shadow-receive passes), so set it per draw.
  // (Front/back refs differing cannot be represented; engine uses equal refs.)
  { uint32_t sr=(uint32_t)(s.stRef[0]&0xFF);
    if (sr!=g_lastStencilRef) { wgpuRenderPassEncoderSetStencilReference(g_pass,sr); g_lastStencilRef=sr; } }
  for(int i=0;i<nSlots;i++) {
    if (i<g_lastSlotCount && g_lastSlotBuf[i]==slots[i].buf) continue;
    wgpuRenderPassEncoderSetVertexBuffer(g_pass,(uint32_t)i,slots[i].buf,0,WGPU_WHOLE_SIZE);
    if (i<43) g_lastSlotBuf[i]=slots[i].buf;
  }
  if (nSlots>g_lastSlotCount) g_lastSlotCount=std::min(nSlots,43); // bindings persist across pipelines
  if (indexed) {
    if (idxBuf!=g_lastIdxBuf || idxFmt!=g_lastIdxFmt || (uint64_t)idxOffset!=g_lastIdxOff) {
      wgpuRenderPassEncoderSetIndexBuffer(g_pass,idxBuf,idxFmt,idxOffset,WGPU_WHOLE_SIZE);
      g_lastIdxBuf=idxBuf; g_lastIdxFmt=idxFmt; g_lastIdxOff=idxOffset;
    }
    wgpuRenderPassEncoderDrawIndexed(g_pass,indexCount,1,0,0,0);
  } else {
    uint32_t vc = vertexCountHint>(uint32_t)first ? vertexCountHint-(uint32_t)first : 0;
    wgpuRenderPassEncoderDraw(g_pass,vc,1,(uint32_t)first,0);
  }
}
} // anonymous namespace

// ------------------------------------------------------------ host plumbing
bool glwInit(const char* sel) {
  if (sel) g_selector=sel;
  WGPUInstanceDescriptor id=WGPU_INSTANCE_DESCRIPTOR_INIT;
  g_inst=wgpuCreateInstance(&id);
  if(!g_inst){statusf("wgpuCreateInstance null");g_failed=true;return false;}
  WGPUEmscriptenSurfaceSourceCanvasHTMLSelector cs=WGPU_EMSCRIPTEN_SURFACE_SOURCE_CANVAS_HTML_SELECTOR_INIT;
  cs.selector=WGPUStringView{g_selector.c_str(),WGPU_STRLEN};
  WGPUSurfaceDescriptor sd=WGPU_SURFACE_DESCRIPTOR_INIT;
  sd.label=WGPUStringView{"glwgpu-surface",WGPU_STRLEN}; sd.nextInChain=&cs.chain;
  g_surf=wgpuInstanceCreateSurface(g_inst,&sd);
  if(!g_surf){statusf("createSurface null");g_failed=true;return false;}
  WGPURequestAdapterOptions opts=WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
  opts.compatibleSurface=g_surf; opts.powerPreference=WGPUPowerPreference_HighPerformance;
  WGPURequestAdapterCallbackInfo cb=WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
  cb.mode=WGPUCallbackMode_AllowSpontaneous; cb.callback=onReqAdapter;
  wgpuInstanceRequestAdapter(g_inst,&opts,cb);
  return true;
}
bool glwReady(){ return g_ready; }
bool glwFailed(){ return g_failed; }
int glwUncapturedErrorCount(){ return g_uncaptured; }
void glwSetStatusCallback(std::function<void(const char*)> fn){ g_statusFn=std::move(fn); }
void glwPumpEvents(){ if(g_inst) wgpuInstanceProcessEvents(g_inst); }
// Surface texture acquisition is LAZY (first draw/clear targeting the default
// framebuffer): a mid-frame submit (glReadPixels) can recycle the swap-chain
// texture, so nothing may touch it before the frame's single surface pass.
bool acquireSurfaceTexture() {
  if (g_frameTex) return true;
  uint32_t w=960,h=640; jsCanvasSize(g_selector.c_str(),&w,&h);
  if(w!=g_canvasW||h!=g_canvasH){ g_canvasW=w; g_canvasH=h; configureSurface(w,h); ensureDepth(w,h); }
  WGPUSurfaceTexture st=WGPU_SURFACE_TEXTURE_INIT;
  wgpuSurfaceGetCurrentTexture(g_surf,&st);
  if(st.status!=WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal&&
     st.status!=WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal){
    if(st.texture) wgpuTextureRelease(st.texture);
    // Reconfigure at most once per 60 failures and log once: a hidden/occluded
    // tab fails acquisition every frame, and reconfiguring+logging per frame
    // tanks fps and floods the console (observed live: black screen, 1fps).
    static int failN=0;
    if((failN++%60)==0){ configureSurface(w,h); statusf("GetCurrentTexture status=%d (reconfigured, frame skipped)",(int)st.status); }
    return false;
  }
  g_frameTex=st.texture; g_frameView=wgpuTextureCreateView(g_frameTex,nullptr);
  return true;
}
bool glwBeginFrame() {
  g_frameSerial++;
  glwPumpEvents();
  if(!g_ready||g_failed||S().inFrame) return false;
  g_enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
  g_pass=nullptr; S().inFrame=true; S().frameClearMask=0;
  return true;
}
void glwEndFrame() {
  if(!S().inFrame) return;
  flushVolBatch();
  // Clear-only frames: only open a pass if there is something to clear.
  if(!g_pass&&S().frameClearMask) ensurePass();
  if(g_pass){wgpuRenderPassEncoderEnd(g_pass);wgpuRenderPassEncoderRelease(g_pass);g_pass=nullptr;}
  if(g_pass){wgpuRenderPassEncoderEnd(g_pass);wgpuRenderPassEncoderRelease(g_pass);g_pass=nullptr;}
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(g_enc,nullptr);
  wgpuCommandEncoderRelease(g_enc); g_enc=nullptr;
  flushUniforms(); volRingUpload(); wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
  for(auto b:g_frameBufs) wgpuBufferRelease(b); g_frameBufs.clear();
  for(auto b:g_frameBGs) wgpuBindGroupRelease(b); g_frameBGs.clear();
  if(g_frameView){wgpuTextureViewRelease(g_frameView);g_frameView=nullptr;}
  if(g_frameTex){wgpuTextureRelease(g_frameTex);g_frameTex=nullptr;}
  S().inFrame=false;
}

// ------------------------------------------------------------ GL subset
GLenum glGetError(){ GLenum e=FS().err; FS().err=GL_NO_ERROR; return e; }
void glViewport(GLint x,GLint y,GLint w,GLint h){ flushVolBatch(); if(w<0||h<0){setErr(GL_INVALID_VALUE,"viewport size");return;} S().vpX=x;S().vpY=y;S().vpW=w;S().vpH=h;S().vpSet=true; if(g_pass) applyViewportToPass(); }
void glScissor(GLint x,GLint y,GLint w,GLint h){ flushVolBatch(); if(w<0||h<0){setErr(GL_INVALID_VALUE,"scissor size");return;} S().scX=x;S().scY=y;S().scW=w;S().scH=h; if(g_pass) applyViewportToPass(); }
void glClearColor(GLfloat r,GLfloat g,GLfloat b,GLfloat a){ S().clearColor[0]=r;S().clearColor[1]=g;S().clearColor[2]=b;S().clearColor[3]=a; }
void glClearDepth(GLfloat d){ S().clearDepth=d; }
void glClear(GLenum mask){
  flushVolBatch();
  // T3: a clear after draws have begun ends the current pass; the clear then
  // happens in a fresh pass (Load for untouched aspects).
  if (g_pass) endPass();
  S().frameClearMask|=mask&(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
  // GL clears whatever framebuffer is bound NOW: open the pass immediately so a
  // later target switch cannot steal the pending clear (T3 gate caught exactly
  // that: the big FBO's depth stayed at 0 and every depth-tested draw failed).
  ensurePass();
}
void glClearStencil(GLint v){ S().clearStencil=v; }
void glColorMask(GLboolean r,GLboolean g,GLboolean b,GLboolean a){ S().colorMaskR=r!=0;S().colorMaskG=g!=0;S().colorMaskB=b!=0;S().colorMaskA=a!=0; }
void glDepthMask(GLboolean m){ S().depthMask=m!=0; }
void glDepthFunc(GLenum f){ switch(f){case GL_NEVER:case GL_LESS:case GL_EQUAL:case GL_LEQUAL:case GL_GREATER:case GL_NOTEQUAL:case GL_GEQUAL:case GL_ALWAYS:S().depthFunc=f;break;default:setErr(GL_INVALID_ENUM,"depthFunc");} }
void glBlendFunc(GLenum sf,GLenum df){ glBlendFuncSeparate(sf,df,sf,df); }
void glBlendFuncSeparate(GLenum sRGB,GLenum dRGB,GLenum sA,GLenum dA){
  WGPUBlendFactor t; if(!mapBlendFactor(sRGB,t)||!mapBlendFactor(dRGB,t)||!mapBlendFactor(sA,t)||!mapBlendFactor(dA,t)){setErr(GL_INVALID_ENUM,"blend factor");return;}
  S().blendSrcRGB=sRGB;S().blendDstRGB=dRGB;S().blendSrcA=sA;S().blendDstA=dA;
}
void glBlendEquation(GLenum m){ glBlendEquationSeparate(m,m); }
void glBlendEquationSeparate(GLenum mRGB,GLenum mA){
  WGPUBlendOperation t; if(!mapBlendOp(mRGB,t)||!mapBlendOp(mA,t)){setErr(GL_INVALID_ENUM,"blend equation");return;}
  S().blendEqRGB=mRGB;S().blendEqA=mA;
}
void glBlendColor(GLfloat r,GLfloat g,GLfloat b,GLfloat a){ State& s=S(); s.blendConst[0]=r;s.blendConst[1]=g;s.blendConst[2]=b;s.blendConst[3]=a; }
void glClipPlane(GLenum plane,const GLdouble* eq){
  if(!eq||plane<GL_CLIP_PLANE0||plane>GL_CLIP_PLANE5){ setErr(GL_INVALID_ENUM,"clipPlane plane"); return; }
  State& s=S();
  // GL semantics: equation given in eye space is stored transformed by the
  // inverse-transpose of the modelview at call time (object space); at draw
  // time fillUniforms applies the current MV transpose to recover eye space.
  const Mat4& mv = s.stacks[0].st.back();
  // inverse of mv (col-major adjugate)
  float a[16]; for(int i=0;i<16;i++) a[i]=mv.m[i];
  float inv[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
  {
    // upper 3x3 inverse-transpose = cofactor matrix / det (row-major cof)
    float r0[3]={a[0],a[4],a[8]}, r1[3]={a[1],a[5],a[9]}, r2[3]={a[2],a[6],a[10]};
    float c00=r1[1]*r2[2]-r1[2]*r2[1], c01=-(r1[0]*r2[2]-r1[2]*r2[0]), c02=r1[0]*r2[1]-r1[1]*r2[0];
    float c10=-(r0[1]*r2[2]-r0[2]*r2[1]), c11=r0[0]*r2[2]-r0[2]*r2[0], c12=-(r0[0]*r2[1]-r0[1]*r2[0]);
    float c20=r0[1]*r1[2]-r0[2]*r1[1], c21=-(r0[0]*r1[2]-r0[2]*r1[0]), c22=r0[0]*r1[1]-r0[1]*r1[0];
    float det=r0[0]*c00+r0[1]*c01+r0[2]*c02;
    if (fabsf(det)>1e-12f) {
      float f=1.f/det;
      float cof[3][3]={{c00,c01,c02},{c10,c11,c12},{c20,c21,c22}};
      // object coefficients o = (MV^-1)^T * g: o_xyz[i] = sum_j cof[i][j]/det * g[j]
      float e[4]={(float)eq[0],(float)eq[1],(float)eq[2],(float)eq[3]};
      for(int i=0;i<3;i++){ float v=0; for(int j=0;j<3;j++) v+=cof[i][j]*e[j]; s.clipPlane[plane-GL_CLIP_PLANE0][i]=v*f; }
      // w term of (MV^-1)^T: o_w = gw - (R^-1 t) . g_xyz; t_inv = -R^-1 t below
      float tmv[3]={a[12],a[13],a[14]};
      float tinv[3]={0,0,0};
      for(int i=0;i<3;i++){ float v=0; for(int j=0;j<3;j++) v+=cof[j][i]*tmv[j]; tinv[i]=-v*f; }
      float wi=(float)eq[3];
      for(int i=0;i<3;i++) wi += tinv[i]*e[i]; // o_w = gw + t_inv . g_xyz, t_inv = -R^-1 t
      s.clipPlane[plane-GL_CLIP_PLANE0][3]=wi;
      (void)inv;
      return;
    }
  }
  for(int i=0;i<4;i++) s.clipPlane[plane-GL_CLIP_PLANE0][i]=(float)eq[i];
}
void glAlphaFunc(GLenum f,GLfloat ref){
  switch(f){case GL_NEVER:case GL_LESS:case GL_EQUAL:case GL_LEQUAL:case GL_GREATER:case GL_NOTEQUAL:case GL_GEQUAL:case GL_ALWAYS:S().alphaFunc=f;S().alphaRef=ref;break;default:setErr(GL_INVALID_ENUM,"alphaFunc");}
}
void glPolygonOffset(GLfloat factor,GLfloat units){ S().polyFactor=factor; S().polyUnits=units; }
void glFrontFace(GLenum m){ if(m==GL_CW||m==GL_CCW)S().frontFace=m; else setErr(GL_INVALID_ENUM,"frontFace"); }
void glCullFace(GLenum m){
  if(m==GL_FRONT||m==GL_BACK)S().cullFace=m;
  else if(m==GL_FRONT_AND_BACK){ statusf("GL_FRONT_AND_BACK cull unsupported in T1 (using BACK)"); S().cullFace=GL_BACK; }
  else setErr(GL_INVALID_ENUM,"cullFace");
}
void glShadeModel(GLenum m){
  if(m==GL_SMOOTH||m==GL_FLAT)S().shade=m; // T2: FLAT via derivative face normal in fragment
  else setErr(GL_INVALID_ENUM,"shadeModel");
}
static void enableImpl(GLenum cap, bool on) {
  State& s=S();
  switch(cap){
    case GL_DEPTH_TEST:s.capDepthTest=on;break;
    case GL_CULL_FACE:s.capCull=on;break;
    case GL_LIGHTING:s.capLighting=on;break;
    case GL_BLEND:s.capBlend=on;break;
    case GL_ALPHA_TEST:s.capAlphaTest=on;break;
    case GL_NORMALIZE:s.capNormalize=on;break;
    case GL_RESCALE_NORMAL:s.capNormalize=on;break; // approx: same uniform branch
    case GL_POLYGON_OFFSET_FILL:s.capPolyOffsetFill=on;break;
    case GL_SCISSOR_TEST:s.capScissor=on;break;
    case GL_TEXTURE_2D:s.units[s.activeUnit].enabled2D=on;break;
    case GL_FOG:s.fog.enabled=on;break;
    case GL_COLOR_MATERIAL:s.capColorMaterial=on;break;
    case GL_REGISTER_COMBINERS_NV:s.nv.enabled=on;break;
    case GL_PRIMITIVE_RESTART_NV:
      if(on) unsupported("GL_PRIMITIVE_RESTART_NV (deferred: strip restart needs index splitting; draw-range path unaffected)"); break;
    case GL_TEXTURE_GEN_S:s.units[s.activeUnit].tg[0].enabled=on;break;
    case GL_TEXTURE_GEN_T:s.units[s.activeUnit].tg[1].enabled=on;break;
    case GL_TEXTURE_GEN_R:s.units[s.activeUnit].tg[2].enabled=on;break;
    case GL_TEXTURE_GEN_Q:s.units[s.activeUnit].tg[3].enabled=on;break;
    case GL_STENCIL_TEST:s.capStencil=on;break;
    case 0x8910: break; // GL_STENCIL_TEST_TWO_SIDE_EXT: WebGPU stencil is already front/back
    case 0x8861: break; // GL_POINT_SPRITE: accepted, points render at 1px
    case GL_CLIP_PLANE0:case GL_CLIP_PLANE1:case GL_CLIP_PLANE2:
    case GL_CLIP_PLANE3:case GL_CLIP_PLANE4:case GL_CLIP_PLANE5:
      s.capClip[cap-GL_CLIP_PLANE0]=on;break;
    case GL_POLYGON_OFFSET_LINE: case GL_POLYGON_OFFSET_POINT:
      break; // accepted silently: fill-only bias emulation (WebGPU has no line/point offset)
    default:
      if(cap>=GL_LIGHT0&&cap<=GL_LIGHT7){ s.lights[cap-GL_LIGHT0].enabled=on; break; }
      { char b[128]; snprintf(b,sizeof b,"glEnable/Disable cap 0x%x unsupported in T1",cap); setErr(GL_INVALID_ENUM,b); }
      break;
  }
}
void glEnable(GLenum cap){ enableImpl(cap,true); }
void glDisable(GLenum cap){ enableImpl(cap,false); }
GLboolean glIsEnabled(GLenum cap){
  State& s=S();
  switch(cap){
    case GL_DEPTH_TEST:return s.capDepthTest; case GL_CULL_FACE:return s.capCull;
    case GL_LIGHTING:return s.capLighting; case GL_BLEND:return s.capBlend;
    case GL_ALPHA_TEST:return s.capAlphaTest; case GL_NORMALIZE:return s.capNormalize;
    case GL_POLYGON_OFFSET_FILL:return s.capPolyOffsetFill; case GL_SCISSOR_TEST:return s.capScissor;
    case GL_TEXTURE_2D:return s.units[s.activeUnit].enabled2D;
    case GL_FOG:return s.fog.enabled; case GL_COLOR_MATERIAL:return s.capColorMaterial;
    case GL_REGISTER_COMBINERS_NV:return s.nv.enabled;
    case GL_STENCIL_TEST:return s.capStencil;
    case GL_TEXTURE_GEN_S:return s.units[s.activeUnit].tg[0].enabled;
    case GL_TEXTURE_GEN_T:return s.units[s.activeUnit].tg[1].enabled;
    case GL_TEXTURE_GEN_R:return s.units[s.activeUnit].tg[2].enabled;
    case GL_TEXTURE_GEN_Q:return s.units[s.activeUnit].tg[3].enabled;
    case GL_VERTEX_ARRAY:return s.att[0].enabled; case GL_NORMAL_ARRAY:return s.att[1].enabled;
    case GL_COLOR_ARRAY:return s.att[2].enabled; case GL_TEXTURE_COORD_ARRAY:return s.att[3+s.clientActiveUnit].enabled;
    default:
      if(cap>=GL_CLIP_PLANE0&&cap<=GL_CLIP_PLANE5) return s.capClip[cap-GL_CLIP_PLANE0];
      if(cap>=GL_LIGHT0&&cap<=GL_LIGHT7) return s.lights[cap-GL_LIGHT0].enabled;
      setErr(GL_INVALID_ENUM,"glIsEnabled cap"); return GL_FALSE;
  }
}
void glMatrixMode(GLenum m){
  if(m==GL_MODELVIEW)S().curStackMode=0; else if(m==GL_PROJECTION)S().curStackMode=1;
  else if(m==GL_TEXTURE)S().curStackMode=2; else setErr(GL_INVALID_ENUM,"matrixMode");
}
void glPushMatrix(){ MatStack& st=curStackObj(); if(st.st.size()>=st.cap){setErr(GL_STACK_OVERFLOW,"pushMatrix");return;} st.st.push_back(st.st.back()); }
void glPopMatrix(){ MatStack& st=curStackObj(); if(st.st.size()<=1){setErr(GL_STACK_UNDERFLOW,"popMatrix");return;} st.st.pop_back(); }
void glLoadIdentity(){ curMat()=identityM(); }
void glLoadMatrixf(const GLfloat* m){ if(!m){setErr(GL_INVALID_VALUE,"loadMatrix null");return;} memcpy(curMat().m,m,64); }
void glMultMatrixf(const GLfloat* m){ if(!m){setErr(GL_INVALID_VALUE,"multMatrix null");return;} Mat4 o; memcpy(o.m,m,64); curMat()=mulM(curMat(),o); }
void glFrustum(GLdouble l,GLdouble r,GLdouble b,GLdouble t,GLdouble n,GLdouble f){
  if(n<=0||l==r||b==t){setErr(GL_INVALID_VALUE,"frustum args");return;}
  Mat4 m{}; m.m[0]=(float)(2*n/(r-l)); m.m[5]=(float)(2*n/(t-b));
  m.m[8]=(float)((r+l)/(r-l)); m.m[9]=(float)((t+b)/(t-b));
  m.m[10]=(float)(-(f+n)/(f-n)); m.m[11]=-1.f; m.m[14]=(float)(-2*f*n/(f-n));
  curMat()=mulM(curMat(),m);
}
void glOrtho(GLdouble l,GLdouble r,GLdouble b,GLdouble t,GLdouble n,GLdouble f){
  if(l==r||b==t){setErr(GL_INVALID_VALUE,"ortho args");return;}
  Mat4 m=identityM(); m.m[0]=(float)(2/(r-l)); m.m[5]=(float)(2/(t-b)); m.m[10]=(float)(-2/(f-n));
  m.m[12]=(float)(-(r+l)/(r-l)); m.m[13]=(float)(-(t+b)/(t-b)); m.m[14]=(float)(-(f+n)/(f-n));
  curMat()=mulM(curMat(),m);
}
void glRotatef(GLfloat deg,GLfloat x,GLfloat y,GLfloat z){
  float len=sqrtf(x*x+y*y+z*z); if(len<1e-9f){setErr(GL_INVALID_VALUE,"rotate axis zero");return;}
  x/=len;y/=len;z/=len; float a=deg*0.0174532925f; float c=cosf(a),s=sinf(a),t2=1-c;
  Mat4 m=identityM();
  m.m[0]=t2*x*x+c; m.m[1]=t2*x*y+s*z; m.m[2]=t2*x*z-s*y;
  m.m[4]=t2*x*y-s*z; m.m[5]=t2*y*y+c; m.m[6]=t2*y*z+s*x;
  m.m[8]=t2*x*z+s*y; m.m[9]=t2*y*z-s*x; m.m[10]=t2*z*z+c;
  curMat()=mulM(curMat(),m);
}
void glTranslatef(GLfloat x,GLfloat y,GLfloat z){ Mat4 m=identityM(); m.m[12]=x;m.m[13]=y;m.m[14]=z; curMat()=mulM(curMat(),m); }
void glScalef(GLfloat x,GLfloat y,GLfloat z){ Mat4 m=identityM(); m.m[0]=x;m.m[5]=y;m.m[10]=z; curMat()=mulM(curMat(),m); }
void glColor4f(GLfloat r,GLfloat g,GLfloat b,GLfloat a){ S().curColor[0]=r;S().curColor[1]=g;S().curColor[2]=b;S().curColor[3]=a; }
void glColor4fv(const GLfloat* v){ if(v)memcpy(S().curColor,v,16); }
void glLightfv(GLenum light,GLenum pname,const GLfloat* p){
  if(!p){setErr(GL_INVALID_VALUE,"glLightfv null");return;}
  if(light<GL_LIGHT0||light>GL_LIGHT7){setErr(GL_INVALID_ENUM,"light index (cap 8)");return;}
  Light& L=S().lights[light-GL_LIGHT0];
  switch(pname){
    case GL_POSITION: { float e[4]; xform(S().stacks[0].st.back(),p,e); memcpy(L.posEye,e,16);
      break; }
    case GL_AMBIENT: memcpy(L.ambient,p,16); break;
    case GL_DIFFUSE: memcpy(L.diffuse,p,16); break;
    case GL_SPECULAR: memcpy(L.specular,p,16); break;
    case GL_CONSTANT_ATTENUATION: L.kc=*p; break;
    case GL_LINEAR_ATTENUATION: L.kl=*p; break;
    case GL_QUADRATIC_ATTENUATION: L.kq=*p; break;
    case GL_SPOT_EXPONENT: L.spotExp=*p; break;
    case GL_SPOT_CUTOFF: {
      float deg=*p; float c = deg>=90.f ? -2.f : cosf(deg*0.0174532925f);
      if (deg<0.f||deg>180.f) { setErr(GL_INVALID_VALUE,"spot cutoff range"); return; }
      L.spotCutCos=c; break; }
    case GL_SPOT_DIRECTION: { // 3 floats; direction -> eye space via MV (w=0)
      float d4[4]={p[0],p[1],p[2],0.f}; float e[4]; xform(S().stacks[0].st.back(),d4,e);
      L.spotDirEye[0]=e[0];L.spotDirEye[1]=e[1];L.spotDirEye[2]=e[2];L.spotDirEye[3]=0.f; break; }
    default: unsupported("glLightfv pname"); break;
  }
}
void glLightf(GLenum light,GLenum pname,GLfloat p){ float v[4]={p,p,p,p}; glLightfv(light,pname,v); }
void glMaterialfv(GLenum face,GLenum pname,const GLfloat* p){
  if(!p){setErr(GL_INVALID_VALUE,"glMaterialfv null");return;}
  if(face!=GL_FRONT&&face!=GL_BACK&&face!=GL_FRONT_AND_BACK){setErr(GL_INVALID_ENUM,"material face");return;}
  switch(pname){
    case GL_AMBIENT:memcpy(S().matAmbient,p,16);break;
    case GL_DIFFUSE:memcpy(S().matDiffuse,p,16);break;
    case GL_AMBIENT_AND_DIFFUSE: memcpy(S().matAmbient,p,16); memcpy(S().matDiffuse,p,16); break;
    case GL_SPECULAR:memcpy(S().matSpecular,p,16);break;
    case GL_EMISSION:memcpy(S().matEmission,p,16);break;
    case GL_SHININESS:S().shininess=*p;break;
    default: setErr(GL_INVALID_ENUM,"material pname");
  }
}
void glMaterialf(GLenum face,GLenum pname,GLfloat p){ float v[4]={p,p,p,p}; glMaterialfv(face,pname,&v[0]); }
void glLightModelfv(GLenum pname,const GLfloat* p){
  if(pname==GL_LIGHT_MODEL_AMBIENT&&p) memcpy(S().modelAmbient,p,16);
  else if(pname==GL_LIGHT_MODEL_LOCAL_VIEWER&&p) S().capLocalViewer=(*p!=0.f);
  else if(pname==GL_LIGHT_MODEL_COLOR_CONTROL&&p) S().sepSpec=((GLint)*p==GL_SEPARATE_SPECULAR_COLOR);
  else unsupported("glLightModelfv pname (TWO_SIDE deferred)");
}
void glLightModeli(GLenum pname,GLint p){
  if(pname==GL_LIGHT_MODEL_LOCAL_VIEWER) S().capLocalViewer=(p!=0);
  else if(pname==GL_LIGHT_MODEL_COLOR_CONTROL) S().sepSpec=(p==GL_SEPARATE_SPECULAR_COLOR);
  else if(pname==GL_LIGHT_MODEL_AMBIENT) { float v[4]={(float)p,(float)p,(float)p,(float)p}; memcpy(S().modelAmbient,v,16); }
  else unsupported("glLightModeli deferred");
}

void glGenTextures(GLsizei n,GLuint* ids){ if(!ids||n<0){setErr(GL_INVALID_VALUE,"genTextures");return;} for(GLsizei i=0;i<n;i++){ ids[i]=g_nextTex++; texMap()[ids[i]]=TexObj{}; } }
void glDeleteTextures(GLsizei n,const GLuint* ids){
  if(!ids)return;
  for(GLsizei i=0;i<n;i++){ GLuint id=ids[i]; if(!id)continue;
    for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) if(S().units[u].bound==id) S().units[u].bound=0;
    auto it=texMap().find(id); if(it!=texMap().end()){ TexObj&t=it->second;
      if(t.view)wgpuTextureViewRelease(t.view); if(t.gpu){wgpuTextureDestroy(t.gpu);wgpuTextureRelease(t.gpu);}
      if(t.view||t.gpu) bgCacheClear(); texMap().erase(it); } // sampler is cache-owned; view pointer may be reused
  }
}
void glBindTexture(GLenum target,GLuint id){
  if(target!=GL_TEXTURE_2D){setErr(GL_INVALID_ENUM,"bindTexture target");return;}
  if(id&&!getTex(id)){ texMap()[id]=TexObj{}; if(id>=g_nextTex)g_nextTex=id+1; }
  S().units[S().activeUnit].bound=id;
}
void glActiveTexture(GLenum unit){
  if(unit>=GL_TEXTURE0&&unit<GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS) S().activeUnit=(int)(unit-GL_TEXTURE0);
  else { char b[128]; snprintf(b,sizeof b,"activeTexture unit 0x%x (T2 supports 4 units)",unit); setErr(GL_INVALID_ENUM,b); }
}
void glTexImage2D(GLenum target,GLint level,GLint internalFormat,GLsizei w,GLsizei h,GLint border,GLenum format,GLenum type,const GLvoid* pixels){
  if(target!=GL_TEXTURE_2D){setErr(GL_INVALID_ENUM,"texImage target");return;}
  if(level<0||w<0||h<0){setErr(GL_INVALID_VALUE,"texImage dims");return;}
  TexObj& t=activeTexObj();
  int ew=w-2*border, eh=h-border*2;
  if(level==0){ t.w=ew; t.h=eh; t.wantMips=t.genMipParam; }
  if(internalFormat==GL_DEPTH_COMPONENT||internalFormat==GL_DEPTH_COMPONENT16||internalFormat==GL_DEPTH_COMPONENT24||internalFormat==GL_DEPTH24_STENCIL8) t.isDepth=true;
  TexLevel L; L.w=ew; L.h=eh;
  L.rgba.assign((size_t)std::max(0,ew)*std::max(0,eh)*4,0);
  convertRows(L,0,0,ew,eh,format,type,pixels,false);
  t.levels[level]=std::move(L);
  if(level==0&&t.genMipParam&&pixels){ for(auto it=t.levels.begin();it!=t.levels.end();) if(it->first>0) it=t.levels.erase(it); else ++it; t.wantMips=true; t.mipsStale=true; }
  t.gpuDirty=true; t.gpuAuthoritative=false;
}
void glTexSubImage2D(GLenum target,GLint level,GLint x,GLint y,GLsizei w,GLsizei h,GLenum format,GLenum type,const GLvoid* pixels){  if(target!=GL_TEXTURE_2D){setErr(GL_INVALID_ENUM,"texSubImage target");return;}

  TexObj& t=activeTexObj(); auto it=t.levels.find(level);
  if(it==t.levels.end()){setErr(GL_INVALID_OPERATION,"texSubImage level missing");return;}
  TexLevel& L=it->second;
  if(x<0||y<0||x+w>L.w||y+h>L.h){setErr(GL_INVALID_VALUE,"texSubImage bounds");return;}
  // convertRows uses L.w addressing; sub-image origin handled via ox/oy in dp index
  convertRows(L,x,y,w,h,format,type,pixels,true);
  if(level==0&&t.genMipParam){ for(auto it=t.levels.begin();it!=t.levels.end();) if(it->first>0) it=t.levels.erase(it); else ++it; t.wantMips=true; t.mipsStale=true; } // level-0 definition regenerates the chain on GPU
  t.gpuDirty=true; t.gpuAuthoritative=false;
}
void glGetTexLevelParameteriv(GLenum target,GLint level,GLenum pname,GLint* p){
  if(!p){ setErr(GL_INVALID_VALUE,"getTexLevelParameteriv null"); return; }
  if(target!=GL_TEXTURE_2D){ setErr(GL_INVALID_ENUM,"getTexLevelParameteriv target"); return; }
  TexObj& t=activeTexObj();
  auto it=t.levels.find(level);
  switch(pname){
    case GL_TEXTURE_WIDTH:  p[0]=(it!=t.levels.end())?it->second.w:(level==0?t.w:(t.w>0&&level<fullChain(t.w,t.h)?std::max(1,t.w>>level):0)); break;
    case GL_TEXTURE_HEIGHT: p[0]=(it!=t.levels.end())?it->second.h:(level==0?t.h:(t.h>0&&level<fullChain(t.w,t.h)?std::max(1,t.h>>level):0)); break;
    case GL_TEXTURE_INTERNAL_FORMAT: p[0]=GL_RGBA; break;
    case GL_TEXTURE_BORDER: p[0]=0; break;
    default: unsupported("glGetTexLevelParameteriv pname"); p[0]=0; break;
  }
}
void glTexParameteri(GLenum target,GLenum pname,GLint p){
  if(target!=GL_TEXTURE_2D){setErr(GL_INVALID_ENUM,"texParameteri target");return;}
  TexObj& t=activeTexObj();
  const auto prevParams=std::make_tuple(t.wrapS,t.wrapT,t.mag,t.minf,t.genMipParam,t.maxLevelParam,t.baseLevelParam,t.maxAniso);
  switch(pname){
    case GL_TEXTURE_WRAP_S:t.wrapS=(GLenum)p;break;
    case GL_TEXTURE_WRAP_T:t.wrapT=(GLenum)p;break;
    case GL_TEXTURE_MAG_FILTER:t.mag=(GLenum)p;break;
    case GL_TEXTURE_MIN_FILTER:t.minf=(GLenum)p;break;
    case GL_GENERATE_MIPMAP:t.genMipParam=(p!=0);break; // == GL_GENERATE_MIPMAP_SGIS
    case GL_TEXTURE_MAX_LEVEL:t.maxLevelParam=p;t.samplerDirty=true;t.gpuDirty=true;break;
    case GL_BASE_LEVEL:t.baseLevelParam=p;t.samplerDirty=true;t.gpuDirty=true;break;
    case GL_TEXTURE_PRIORITY:break; // hint only
    case GL_TEXTURE_MAX_ANISOTROPY_EXT:t.maxAniso=(float)p;t.samplerDirty=true;break;
    default: { char b[96]; snprintf(b,sizeof b,"glTexParameteri pname 0x%x",(unsigned)pname); unsupported(b); return; }
  }
  // PERF: engines re-set identical params on every bind; only a real change dirties the sampler
  if (prevParams!=std::make_tuple(t.wrapS,t.wrapT,t.mag,t.minf,t.genMipParam,t.maxLevelParam,t.baseLevelParam,t.maxAniso)) t.samplerDirty=true;
}
static bool isCombineMode(GLenum m){ switch(m){case GL_REPLACE:case GL_MODULATE:case GL_ADD:case GL_ADD_SIGNED:
  case GL_INTERPOLATE:case GL_SUBTRACT:case GL_DOT3_RGB:case GL_DOT3_RGBA:return true;default:return false;} }
void glTexEnvi(GLenum target,GLenum pname,GLint p){
  if(target==0x8861){ return; } // GL_POINT_SPRITE / GL_COORD_REPLACE: points drawn 1px (existing shim policy)
  if(target!=GL_TEXTURE_ENV){char b[96];snprintf(b,sizeof b,"texEnvi target 0x%x pname 0x%x",(unsigned)target,(unsigned)pname);setErr(GL_INVALID_ENUM,b);return;}
  TexUnit& tu=S().units[S().activeUnit];
  if(pname==GL_TEXTURE_ENV_MODE){
    if(p==GL_MODULATE||p==GL_DECAL||p==GL_BLEND_ENUM||p==GL_REPLACE||p==GL_ADD||p==GL_COMBINE) tu.envMode=(GLenum)p;
    else { char b[128]; snprintf(b,sizeof b,"texEnv mode 0x%x unsupported", (unsigned)p); setErr(GL_INVALID_ENUM,b); }
  } else if(pname==GL_COMBINE_RGB){ if(isCombineMode((GLenum)p)) tu.combRGB=(GLenum)p; else setErr(GL_INVALID_ENUM,"COMBINE_RGB mode"); }
  else if(pname==GL_COMBINE_ALPHA){ if(isCombineMode((GLenum)p)) tu.combAlpha=(GLenum)p; else setErr(GL_INVALID_ENUM,"COMBINE_ALPHA mode"); }
  else if(pname>=GL_SOURCE0_RGB&&pname<=GL_SOURCE2_RGB){ int i=(int)(pname-GL_SOURCE0_RGB);
    if(p==GL_PREVIOUS||p==GL_TEXTURE||p==GL_CONSTANT||p==GL_PRIMARY_COLOR) tu.srcRGB[i]=(GLenum)p; else setErr(GL_INVALID_ENUM,"SOURCE_RGB"); }
  else if(pname>=GL_SOURCE0_ALPHA&&pname<=GL_SOURCE2_ALPHA){ int i=(int)(pname-GL_SOURCE0_ALPHA);
    if(p==GL_PREVIOUS||p==GL_TEXTURE||p==GL_CONSTANT||p==GL_PRIMARY_COLOR) tu.srcAlpha[i]=(GLenum)p; else setErr(GL_INVALID_ENUM,"SOURCE_ALPHA"); }
  else if(pname>=GL_OPERAND0_RGB&&pname<=GL_OPERAND2_RGB){ int i=(int)(pname-GL_OPERAND0_RGB);
    if(p==GL_SRC_COLOR||p==GL_ONE_MINUS_SRC_COLOR||p==GL_SRC_ALPHA||p==GL_ONE_MINUS_SRC_ALPHA) tu.opRGB[i]=(GLenum)p; else setErr(GL_INVALID_ENUM,"OPERAND_RGB"); }
  else if(pname>=GL_OPERAND0_ALPHA&&pname<=GL_OPERAND2_ALPHA){ int i=(int)(pname-GL_OPERAND0_ALPHA);
    if(p==GL_SRC_ALPHA||p==GL_ONE_MINUS_SRC_ALPHA||p==GL_SRC_COLOR||p==GL_ONE_MINUS_SRC_COLOR) tu.opAlpha[i]=(GLenum)p; else setErr(GL_INVALID_ENUM,"OPERAND_ALPHA"); }
  else if(pname==GL_RGB_SCALE){ if(p==1||p==2||p==4) tu.rgbScale=(float)p; else setErr(GL_INVALID_VALUE,"RGB_SCALE 1/2/4"); }
  else if(pname==GL_ALPHA_SCALE){ if(p==1||p==2||p==4) tu.alphaScale=(float)p; else setErr(GL_INVALID_VALUE,"ALPHA_SCALE 1/2/4"); }
  else if(pname==GL_RGB_BIAS){ if(p>=-2&&p<=2) tu.rgbBias=p*0.5f; else setErr(GL_INVALID_VALUE,"RGB_BIAS -2..2"); }
  else if(pname==GL_ALPHA_BIAS){ if(p>=-2&&p<=2) tu.alphaBias=p*0.5f; else setErr(GL_INVALID_VALUE,"ALPHA_BIAS -2..2"); }
  else if(pname==GL_TEXTURE_ENV_COLOR) unsupported("glTexEnvi ENV_COLOR (use glTexEnvfv)");
  else { char b[128]; snprintf(b,sizeof b,"texEnvi pname 0x%x unsupported",(unsigned)pname); setErr(GL_INVALID_ENUM,b); }
}
void glTexEnvf(GLenum target,GLenum pname,GLfloat p){
  if(target!=GL_TEXTURE_ENV){setErr(GL_INVALID_ENUM,"texEnvf target");return;}
  TexUnit& tu=S().units[S().activeUnit];
  if(pname==GL_RGB_SCALE) tu.rgbScale=p;
  else if(pname==GL_ALPHA_SCALE) tu.alphaScale=p;
  else if(pname==GL_RGB_BIAS) tu.rgbBias=p;
  else if(pname==GL_ALPHA_BIAS) tu.alphaBias=p;
  else if(pname==GL_TEXTURE_ENV_MODE) glTexEnvi(target,pname,(GLint)p);
  else { char b[128]; snprintf(b,sizeof b,"texEnvf pname 0x%x unsupported",(unsigned)pname); setErr(GL_INVALID_ENUM,b); }
}
void glTexEnvfv(GLenum target,GLenum pname,const GLfloat* p){
  if(target==GL_TEXTURE_ENV&&pname==GL_TEXTURE_ENV_COLOR&&p) memcpy(S().units[S().activeUnit].envColor,p,16);
  else setErr(GL_INVALID_ENUM,"texEnvfv args");
}
void glGenerateMipmap(GLenum target){
  if(target!=GL_TEXTURE_2D){setErr(GL_INVALID_ENUM,"generateMipmap target");return;}
  TexObj& t=activeTexObj();
  if(!t.levels.count(0)){ setErr(GL_INVALID_OPERATION,"glGenerateMipmap: no level 0"); return; }
  for(auto it=t.levels.begin();it!=t.levels.end();) if(it->first>0) it=t.levels.erase(it); else ++it;
  t.wantMips=true; t.mipsStale=true; t.gpuDirty=true;
}
void glGenMipmaps(GLenum target){ glGenerateMipmap(target); }
void glPixelStorei(GLenum pname,GLint p){
  if(pname==GL_UNPACK_ALIGNMENT){ if(p!=1&&p!=2&&p!=4&&p!=8){setErr(GL_INVALID_VALUE,"UNPACK_ALIGNMENT must be 1/2/4/8");return;} S().unpackAlign=p; }
  else if(pname==GL_UNPACK_ROW_LENGTH){ if(p<0)setErr(GL_INVALID_VALUE,"UNPACK_ROW_LENGTH"); else S().unpackRowLength=p; }
  else if(pname==GL_UNPACK_SKIP_PIXELS){ if(p<0)setErr(GL_INVALID_VALUE,"UNPACK_SKIP_PIXELS"); else S().unpackSkipPixels=p; }
  else if(pname==GL_UNPACK_SKIP_ROWS){ if(p<0)setErr(GL_INVALID_VALUE,"UNPACK_SKIP_ROWS"); else S().unpackSkipRows=p; }
  else if(pname==GL_PACK_ALIGNMENT){ if(p!=1&&p!=2&&p!=4&&p!=8){setErr(GL_INVALID_VALUE,"PACK_ALIGNMENT must be 1/2/4/8");return;} S().packAlign=p; }
  else if(pname==GL_PACK_ROW_LENGTH) unsupported("PACK_ROW_LENGTH deferred (T3: rows packed tightly to w*4)");
  else setErr(GL_INVALID_ENUM,"pixelStorei pname");
}

void glGenBuffers(GLsizei n,GLuint* ids){ if(!ids||n<0){setErr(GL_INVALID_VALUE,"genBuffers");return;} for(GLsizei i=0;i<n;i++){ids[i]=g_nextBuf++;bufMap()[ids[i]]=BufObj{};} g_bufGen++; }
void glDeleteBuffers(GLsizei n,const GLuint* ids){
  if(!ids)return;
  for(GLsizei i=0;i<n;i++){ GLuint id=ids[i]; auto it=bufMap().find(id); if(it==bufMap().end())continue;
    if(S().boundArrayBuf==id)S().boundArrayBuf=0; if(S().boundElemBuf==id)S().boundElemBuf=0;
    if(it->second.gpu){wgpuBufferRelease(it->second.gpu); vbTrackReset();} bufMap().erase(it); g_bufGen++; }
}
void glBindBuffer(GLenum target,GLuint id){
  if(target==GL_ARRAY_BUFFER)S().boundArrayBuf=id;
  else if(target==GL_ELEMENT_ARRAY_BUFFER)S().boundElemBuf=id;
  else {setErr(GL_INVALID_ENUM,"bindBuffer target");return;}
  if(id&&!getBuf(id)){ bufMap()[id]=BufObj{}; if(id>=g_nextBuf)g_nextBuf=id+1; g_bufGen++; }
}
BufObj* boundBuf(GLenum target){ GLuint id=target==GL_ARRAY_BUFFER?S().boundArrayBuf:S().boundElemBuf; return id?getBuf(id):nullptr; }
void glBufferData(GLenum target,GLsizeiptr size,const GLvoid* data,GLenum){
  if(size<0){setErr(GL_INVALID_VALUE,"bufferData size");return;}
  BufObj* b=boundBuf(target); if(!b){setErr(GL_INVALID_OPERATION,"bufferData with no buffer bound");return;}
  if(b->gpu){wgpuBufferRelease(b->gpu);b->gpu=nullptr;vbTrackReset();} // orphan-on-rewrite (gl4es pattern)
  b->shadow.assign((size_t)size,0); if(data&&size)memcpy(b->shadow.data(),data,(size_t)size);
}
void glBufferSubData(GLenum target,GLintptr off,GLsizeiptr size,const GLvoid* data){
  BufObj* b=boundBuf(target); if(!b||!data){setErr(GL_INVALID_OPERATION,"bufferSubData no buffer/data");return;}
  if(off<0||size<0||(size_t)(off+size)>b->shadow.size()){setErr(GL_INVALID_VALUE,"bufferSubData range");return;}
  memcpy(b->shadow.data()+off,data,(size_t)size);
  if(b->gpu&&size){
    if(((off|size)&3)==0) wgpuQueueWriteBuffer(g_queue,b->gpu,(uint64_t)off,data,(size_t)size);
    else {
      // Unaligned sub-range: WebGPU requires 4-byte offsets/sizes, so rewrite
      // the whole shadow (the GPU buffer is the padded shadow size).
      size_t sz=b->shadow.size(), asz=(sz+3)&~(size_t)3;
      std::vector<uint8_t> tmp(asz,0); memcpy(tmp.data(),b->shadow.data(),sz);
      wgpuQueueWriteBuffer(g_queue,b->gpu,0,tmp.data(),asz);
    }
  }
}

static void setPtr(int ai,int size,GLenum type,GLsizei stride,const GLvoid* ptr){
  Attrib& a=S().att[ai]; a.size=size; a.type=type; a.stride=stride;
  a.buffer=S().boundArrayBuf; a.offset=a.buffer?(uint64_t)(uintptr_t)ptr:0;
  a.clientPtr=a.buffer?nullptr:ptr;
}
void glEnableClientState(GLenum a){
  switch(a){case GL_VERTEX_ARRAY:S().att[0].enabled=true;break;case GL_NORMAL_ARRAY:S().att[1].enabled=true;break;
    case GL_COLOR_ARRAY:S().att[2].enabled=true;break;
    case GL_TEXTURE_COORD_ARRAY:S().att[3+S().clientActiveUnit].enabled=true;break;
    default: enableImpl(a,true); break;} // tolerate caps routed here
}
void glDisableClientState(GLenum a){
  switch(a){case GL_VERTEX_ARRAY:S().att[0].enabled=false;break;case GL_NORMAL_ARRAY:S().att[1].enabled=false;break;
    case GL_COLOR_ARRAY:S().att[2].enabled=false;break;
    case GL_TEXTURE_COORD_ARRAY:S().att[3+S().clientActiveUnit].enabled=false;break;
    default: enableImpl(a,false); break;}
}
void glVertexPointer(GLint size,GLenum type,GLsizei stride,const GLvoid* ptr){ setPtr(0,size,type,stride,ptr); }
void glNormalPointer(GLenum type,GLsizei stride,const GLvoid* ptr){ setPtr(1,3,type,stride,ptr); }
void glColorPointer(GLint size,GLenum type,GLsizei stride,const GLvoid* ptr){ setPtr(2,size,type,stride,ptr); }
void glTexCoordPointer(GLint size,GLenum type,GLsizei stride,const GLvoid* ptr){ setPtr(3+S().clientActiveUnit,size,type,stride,ptr); }

// ---- T2: TexGen / Fog / COLOR_MATERIAL / NV combiners / DrawRange
int glwPipelineCount(){ return (int)g_pipeCache.size(); }
static int texgenCoordIdx(GLenum coord){
  switch(coord){ case GL_S:return 0; case GL_T:return 1; case GL_R:return 2; case GL_Q:return 3;
    default:return -1; }
}
static bool validTexgenMode(GLenum coord,GLenum mode){
  switch(mode){ case GL_EYE_LINEAR: case GL_OBJECT_LINEAR: return true;
    case GL_SPHERE_MAP: return coord==GL_S||coord==GL_T;
    case GL_NORMAL_MAP: case GL_REFLECTION_MAP: return coord==GL_S||coord==GL_T||coord==GL_R;
    default: return false; }
}
void glTexGeni(GLenum coord,GLenum pname,GLint p){
  int ci=texgenCoordIdx(coord); if(ci<0){setErr(GL_INVALID_ENUM,"texGen coord");return;}
  TexGenCoord& tc=S().units[S().activeUnit].tg[ci];
  if(pname==GL_TEXTURE_GEN_MODE){
    if(!validTexgenMode(coord,(GLenum)p)){ char b[128]; snprintf(b,sizeof b,"texGen mode 0x%x invalid for coord (SPHERE_MAP S/T only, NORMAL/REFLECTION S/T/R)",(unsigned)p); setErr(GL_INVALID_ENUM,b); return; }
    tc.mode=(GLenum)p;
  } else setErr(GL_INVALID_ENUM,"glTexGeni pname (use glTexGenfv for planes)");
}
void glTexGenf(GLenum coord,GLenum pname,GLfloat p){
  if(pname==GL_TEXTURE_GEN_MODE) glTexGeni(coord,pname,(GLint)p);
  else setErr(GL_INVALID_ENUM,"glTexGenf pname");
}
void glTexGenfv(GLenum coord,GLenum pname,const GLfloat* p){
  int ci=texgenCoordIdx(coord); if(ci<0||!p){setErr(GL_INVALID_ENUM,"texGenfv args");return;}
  TexGenCoord& tc=S().units[S().activeUnit].tg[ci];
  if(pname==GL_EYE_PLANE) memcpy(tc.eyePlane,p,16);
  else if(pname==GL_OBJECT_PLANE) memcpy(tc.objPlane,p,16);
  else if(pname==GL_TEXTURE_GEN_MODE) glTexGeni(coord,pname,(GLint)p[0]);
  else setErr(GL_INVALID_ENUM,"glTexGenfv pname");
}
void glFogf(GLenum pname,GLfloat p){
  FogState& f=S().fog;
  switch(pname){ case GL_FOG_DENSITY:f.density=p;break; case GL_FOG_START:f.start=p;break;
    case GL_FOG_END:f.end=p;break; case GL_FOG_MODE: glFogi(pname,(GLint)p); break;
    default:{ char b[128]; snprintf(b,sizeof b,"glFogf pname 0x%x",(unsigned)pname); setErr(GL_INVALID_ENUM,b);} break; }
}
void glFogi(GLenum pname,GLint p){
  if(pname==GL_FOG_MODE){ if(p==GL_LINEAR||p==GL_EXP||p==GL_EXP2) S().fog.mode=(GLenum)p;
    else setErr(GL_INVALID_ENUM,"fog mode"); }
  else glFogf(pname,(GLfloat)p);
}
void glFogfv(GLenum pname,const GLfloat* p){
  if(!p){setErr(GL_INVALID_VALUE,"glFogfv null");return;}
  if(pname==GL_FOG_COLOR) memcpy(S().fog.color,p,16);
  else glFogf(pname,p[0]);
}
void glColorMaterial(GLenum face,GLenum mode){
  if(face!=GL_FRONT&&face!=GL_BACK&&face!=GL_FRONT_AND_BACK){setErr(GL_INVALID_ENUM,"colorMaterial face");return;}
  switch(mode){ case GL_AMBIENT: case GL_DIFFUSE: case GL_SPECULAR: case GL_EMISSION:
    case GL_AMBIENT_AND_DIFFUSE: S().colorMaterialMode=mode; break;
    default: setErr(GL_INVALID_ENUM,"colorMaterial mode"); }
}
void glDrawRangeElements(GLenum mode,GLuint start,GLuint end,GLsizei count,GLenum type,const GLvoid* indices){
  if(start>end){ setErr(GL_INVALID_VALUE,"glDrawRangeElements start>end"); return; }
  glDrawElements(mode,count,type,indices); // range is a hint only in GL semantics
}
// NV register combiners — subset storage. Supported generation: stage AB
// product (A*B) with input mapping/bias/scale, optional E*F not stored (D..G
// inputs log unsupported), final combiner discard-aware A*B. See README.
static NVInput* nvInputFor(GLenum stage,GLenum abg,bool finalComb){
  NVState& nv=S().nv;
  if(finalComb){ if(abg==GL_VARIABLE_A_NV) return &nv.finRGB[0]; if(abg==GL_VARIABLE_B_NV) return &nv.finRGB[1];
    if(abg==GL_VARIABLE_D_NV) return &nv.finAlpha[0]; if(abg==GL_VARIABLE_E_NV) return &nv.finAlpha[1];
    return nullptr; }
  int st = stage==GL_COMBINER1_NV?1:0;
  if(abg==GL_VARIABLE_A_NV) return &nv.st[st].in[0];
  if(abg==GL_VARIABLE_B_NV) return &nv.st[st].in[1];
  if(abg==GL_VARIABLE_C_NV) return &nv.st[st].in[2];
  return nullptr; // D..G unsupported in subset
}
static bool nvSrcSupported(GLenum src){
  switch(src){ case GL_DISCARD_NV: case GL_PREVIOUS: case GL_PRIMARY_COLOR_NV: case GL_PRIMARY_COLOR:
    case GL_CONSTANT_COLOR0_NV: case GL_CONSTANT_COLOR1_NV:
    case GL_TEXTURE0: case GL_TEXTURE1: case GL_TEXTURE2: case GL_TEXTURE3:
    case GL_SPARE0_NV: case GL_SPARE1_NV: return true;
    default: return false; }
}
static void nvSetInput(NVInput* inp,GLenum src,GLenum mapping,GLenum comp,GLenum bias,GLenum scale){
  if(!inp){ setErr(GL_INVALID_ENUM,"NV combiner input D..G/E*F unsupported in T2 subset"); return; }
  if(!nvSrcSupported(src)){ char b[128]; snprintf(b,sizeof b,"NV src 0x%x unsupported in subset (SECONDARY_COLOR logs here)",(unsigned)src); setErr(GL_INVALID_ENUM,b); return; }
  inp->src=src; inp->mapping=mapping; inp->component=comp; inp->bias=bias; inp->scale=scale; inp->set=true;
}
void glCombinerInputNV(GLenum stage,GLenum abg,GLenum src,GLenum mapping,GLenum componentUsage,GLenum bias,GLenum scale){
  if(stage!=GL_COMBINER0_NV&&stage!=GL_COMBINER1_NV){setErr(GL_INVALID_ENUM,"combiner stage");return;}
  nvSetInput(nvInputFor(stage,abg,false),src,mapping,componentUsage,bias,scale);
}
void glFinalCombinerInputNV(GLenum stage,GLenum abg,GLenum src,GLenum mapping,GLenum componentUsage,GLenum bias,GLenum scale){
  // stage: GL_RGB / GL_ALPHA selects the pair; abg A/B (RGB) or D/E (alpha) — we
  // accept both spellings: RGB pair = (A,B), alpha pair = (D,E) with stage GL_ALPHA.
  bool alpha = (stage==GL_ALPHA);
  if(!alpha && stage!=GL_RGB){ /* tolerate Ogre-style calls passing GL_RGB only */ }
  NVInput* inp=nullptr;
  if(alpha){ inp = (abg==GL_VARIABLE_A_NV||abg==GL_VARIABLE_D_NV)?nvInputFor(stage,GL_VARIABLE_D_NV,true)
             : nvInputFor(stage,GL_VARIABLE_E_NV,true); }
  else { inp = nvInputFor(stage,abg==GL_VARIABLE_B_NV?GL_VARIABLE_B_NV:GL_VARIABLE_A_NV,true); }
  if((alpha&&(abg!=GL_VARIABLE_D_NV&&abg!=GL_VARIABLE_E_NV&&abg!=GL_VARIABLE_A_NV&&abg!=GL_VARIABLE_B_NV))||
     (!alpha&&(abg!=GL_VARIABLE_A_NV&&abg!=GL_VARIABLE_B_NV)))
    { setErr(GL_INVALID_ENUM,"final combiner input unsupported in subset"); return; }
  nvSetInput(inp,src,mapping,componentUsage,bias,scale);
}
void glCombinerOutputNV(GLenum stage,GLenum abOut,GLenum cdOut,GLenum abDot,GLenum abDisc,GLenum cdDisc,GLenum cdDot,GLenum cdMux,GLenum bias,GLenum scale){
  if(stage!=GL_COMBINER0_NV&&stage!=GL_COMBINER1_NV){setErr(GL_INVALID_ENUM,"combiner stage");return;}
  NVStageIn& sg=S().nv.st[stage==GL_COMBINER1_NV?1:0];
  (void)abOut;(void)cdOut;
  if(abDot==GL_TRUE){ setErr(GL_INVALID_ENUM,"NV AB dot product unsupported in subset (use A*B)"); }
  if(abDisc==GL_TRUE){ setErr(GL_INVALID_ENUM,"NV AB discard unsupported in subset"); }
  if(cdDisc!=GL_TRUE){ setErr(GL_INVALID_ENUM,"NV CD output unsupported in subset (expected cdDisc=TRUE)"); }
  if(cdDot==GL_TRUE) setErr(GL_INVALID_ENUM,"NV CD dot unsupported in subset");
  if(cdMux==GL_TRUE) setErr(GL_INVALID_ENUM,"NV mux-sum unsupported in subset");
  sg.abDot=abDot; sg.abDisc=abDisc; sg.cdDisc=cdDisc; sg.cdDot=cdDot; sg.cdMux=cdMux;
}
void glCombinerParameteriNV(GLenum pname,GLint p){
  if(pname==GL_NUM_GENERAL_COMBINERS_NV){ if(p<1||p>2){setErr(GL_INVALID_VALUE,"num combiners 1..2");return;} S().nv.numStages=p; }
  else { char b[128]; snprintf(b,sizeof b,"combinerParameteri 0x%x unsupported",(unsigned)pname); setErr(GL_INVALID_ENUM,b); }
}
void glCombinerStageParameterfNV(GLenum stage,GLenum pname,GLfloat p){
  int st = stage==GL_COMBINER1_NV?1:0;
  if(stage!=GL_COMBINER0_NV&&stage!=GL_COMBINER1_NV){setErr(GL_INVALID_ENUM,"combiner stage");return;}
  if(pname==GL_SCALE_BY_X_NV) S().nv.st[st].scaleX=p;
  else if(pname==GL_BIAS_BY_X_NV) S().nv.st[st].biasX=p;
  else { char b[128]; snprintf(b,sizeof b,"combinerStageParameterf 0x%x unsupported",(unsigned)pname); setErr(GL_INVALID_ENUM,b); }
}
void glCombinerParameterfvNV(GLenum pname,const GLfloat* p){
  if(!p){setErr(GL_INVALID_VALUE,"combinerParameterfv null");return;}
  if(pname==GL_CONSTANT_COLOR0_NV) memcpy(S().nv.constColor[0],p,16);
  else if(pname==GL_CONSTANT_COLOR1_NV) memcpy(S().nv.constColor[1],p,16);
  else { char b[128]; snprintf(b,sizeof b,"combinerParameterfv 0x%x unsupported",(unsigned)pname); setErr(GL_INVALID_ENUM,b); }
}

// ------------------------------------------------------------ T3: FBOs / stencil / readback
static GLenum g_boundRb = 0;
static void submitEncoderSoFar() {
  if (!g_enc) return;
  if (g_pass) endPass();
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(g_enc,nullptr);
  wgpuCommandEncoderRelease(g_enc); g_enc=nullptr;
  flushUniforms(); volRingUpload(); wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
}
struct MapState { bool done=false; WGPUMapAsyncStatus status=(WGPUMapAsyncStatus)0; };
static void onMapDone(WGPUMapAsyncStatus st, WGPUStringView, void* u1, void*) {
  MapState* m=(MapState*)u1; if(!m) return; m->done=true; m->status=st;
}
// Busy-wait for a mapped buffer by pumping the instance event queue. Returns
// false (with data left zeroed by the caller) if the browser never resolves it.
static bool mapAndWait(WGPUBuffer buf, MapState& ms) {
  WGPUBufferMapCallbackInfo ci=WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
  ci.mode=WGPUCallbackMode_AllowSpontaneous; ci.callback=onMapDone; ci.userdata1=&ms;
  wgpuBufferMapAsync(buf,WGPUMapMode_Read,0,WGPU_WHOLE_MAP_SIZE,ci);
  uint64_t spins=0;
  while(!ms.done && spins++<200000ull) {
#ifdef GLW_READBACK_YIELD
    // Asyncify build: yield to the browser event loop so the map callback can
    // run (a synchronous busy-wait can never complete a WebGPU map in a browser).
    emscripten_sleep(0);
#else
    wgpuInstanceProcessEvents(g_inst);
#endif
  }
  if(!ms.done){ statusf("mapAndWait: unresolved after %llu event pumps",(unsigned long long)spins); return false; }
  if(ms.status!=WGPUMapAsyncStatus_Success){ statusf("mapAndWait: status %d",(int)ms.status); return false; }
  return true;
}

void glGenFramebuffers(GLsizei n,GLuint* ids){ if(!ids||n<0){setErr(GL_INVALID_VALUE,"genFramebuffers");return;} for(GLsizei i=0;i<n;i++){ids[i]=g_nextFbo++;fboMap()[ids[i]]=FboObj{};} }
void glDeleteFramebuffers(GLsizei n,const GLuint* ids){
  if(!ids||n<0){setErr(GL_INVALID_VALUE,"deleteFramebuffers");return;}
  for(GLsizei i=0;i<n;i++){ auto it=fboMap().find(ids[i]); if(it!=fboMap().end()){
    if(it->second.gpuDepthView)wgpuTextureViewRelease(it->second.gpuDepthView);
    if(it->second.gpuDepth){wgpuTextureDestroy(it->second.gpuDepth);wgpuTextureRelease(it->second.gpuDepth);}
    fboMap().erase(it);} if(S().boundFbo==ids[i])S().boundFbo=0; if(S().readFbo==ids[i])S().readFbo=0; }
}
void glBindFramebuffer(GLenum target,GLuint id){
  flushVolBatch();
  if(target!=GL_FRAMEBUFFER&&target!=GL_READ_FRAMEBUFFER&&target!=GL_DRAW_FRAMEBUFFER){setErr(GL_INVALID_ENUM,"bindFramebuffer target");return;}
  if(id&&!fboMap().count(id)){setErr(GL_INVALID_OPERATION,"bindFramebuffer unknown id");return;}
  if(target==GL_READ_FRAMEBUFFER){ S().readFbo=id; return; }
  if(target==GL_DRAW_FRAMEBUFFER){ if(S().boundFbo!=id){endPass();S().boundFbo=id;} return; }
  S().readFbo=id; if(S().boundFbo!=id){endPass();S().boundFbo=id;}
}
void glFramebufferTexture2D(GLenum target,GLenum attachment,GLenum textarget,GLuint texture,GLint level){
  (void)target;
  if(textarget!=GL_TEXTURE_2D){ unsupported("glFramebufferTexture2D non-2D textarget"); return; }
  if(level!=0){ unsupported("glFramebufferTexture2D level != 0"); return; }
  auto it=fboMap().find(S().boundFbo);
  if(it==fboMap().end()){ setErr(GL_INVALID_OPERATION,"framebufferTexture2D: no FBO bound"); return; }
  FboObj& f=it->second;
  if(texture&&!getTex(texture)){ setErr(GL_INVALID_OPERATION,"framebufferTexture2D: texture id unknown"); return; }
  if(attachment==GL_COLOR_ATTACHMENT0){ f.colorTex=texture; }
  else if(attachment==GL_DEPTH_ATTACHMENT||attachment==GL_STENCIL_ATTACHMENT||attachment==GL_DEPTH_STENCIL_ATTACHMENT){
    // Depth and stencil share one depth24plus-stencil8 attachment (documented).
    if(f.depthRb){ statusf("framebufferTexture2D: replacing depth renderbuffer with texture"); f.depthRb=0; }
    f.depthTex=texture;
    if(f.gpuDepthView){wgpuTextureViewRelease(f.gpuDepthView);f.gpuDepthView=nullptr;}
    if(f.gpuDepth){wgpuTextureDestroy(f.gpuDepth);wgpuTextureRelease(f.gpuDepth);f.gpuDepth=nullptr;}
    f.gpuDepthW=f.gpuDepthH=0;
  } else unsupported("glFramebufferTexture2D attachment (COLOR_ATTACHMENT0 / DEPTH[_STENCIL] only)");
}
void glGenRenderbuffers(GLsizei n,GLuint* ids){ if(!ids||n<0){setErr(GL_INVALID_VALUE,"genRenderbuffers");return;} for(GLsizei i=0;i<n;i++){ids[i]=g_nextRb++;rbMap()[ids[i]]=RbObj{};} }
void glDeleteRenderbuffers(GLsizei n,const GLuint* ids){
  if(!ids||n<0){setErr(GL_INVALID_VALUE,"deleteRenderbuffers");return;}
  for(GLsizei i=0;i<n;i++) rbMap().erase(ids[i]);
}
void glBindRenderbuffer(GLenum target,GLuint id){ if(target!=GL_RENDERBUFFER){setErr(GL_INVALID_ENUM,"bindRenderbuffer target");return;} g_boundRb=id; if(id&&!rbMap().count(id)){setErr(GL_INVALID_OPERATION,"bindRenderbuffer unknown id");} }
void glRenderbufferStorage(GLenum target,GLenum internalformat,GLsizei w,GLsizei h){
  if(target!=GL_RENDERBUFFER){setErr(GL_INVALID_ENUM,"renderbufferStorage target");return;}
  if(!g_boundRb){setErr(GL_INVALID_OPERATION,"renderbufferStorage: no renderbuffer bound");return;}
  if(w<=0||h<=0){setErr(GL_INVALID_VALUE,"renderbufferStorage size");return;}
  switch(internalformat){
    case GL_RGBA: case GL_DEPTH_COMPONENT16: case GL_DEPTH_COMPONENT24: case GL_DEPTH_COMPONENT:
    case GL_DEPTH24_STENCIL8: case GL_STENCIL_INDEX8: break;
    default: unsupported("glRenderbufferStorage internalformat"); return;
  }
  RbObj& r=rbMap()[g_boundRb]; r.fmt=internalformat; r.w=w; r.h=h;
}
void glFramebufferRenderbuffer(GLenum target,GLenum attachment,GLenum renderbuffertarget,GLuint renderbuffer){
  (void)target;
  if(renderbuffertarget!=GL_RENDERBUFFER){setErr(GL_INVALID_ENUM,"framebufferRenderbuffer target");return;}
  auto it=fboMap().find(S().boundFbo);
  if(it==fboMap().end()){setErr(GL_INVALID_OPERATION,"framebufferRenderbuffer: no FBO bound");return;}
  FboObj& f=it->second;
  if(renderbuffer&&!rbMap().count(renderbuffer)){setErr(GL_INVALID_OPERATION,"framebufferRenderbuffer unknown id");return;}
  if(attachment==GL_DEPTH_ATTACHMENT||attachment==GL_STENCIL_ATTACHMENT||attachment==GL_DEPTH_STENCIL_ATTACHMENT){
    if(f.depthTex){ statusf("framebufferRenderbuffer: replacing depth texture with renderbuffer"); f.depthTex=0; }
    f.depthRb=renderbuffer;
    if(f.gpuDepthView){wgpuTextureViewRelease(f.gpuDepthView);f.gpuDepthView=nullptr;}
    if(f.gpuDepth){wgpuTextureDestroy(f.gpuDepth);wgpuTextureRelease(f.gpuDepth);f.gpuDepth=nullptr;}
    f.gpuDepthW=f.gpuDepthH=0;
  } else if(attachment==GL_COLOR_ATTACHMENT0){
    unsupported("glFramebufferRenderbuffer colour attachment (attach a texture instead)");
  } else unsupported("glFramebufferRenderbuffer attachment");
}
GLboolean glIsFramebuffer(GLuint fbo){ return fboMap().count(fbo)?GL_TRUE:GL_FALSE; }
GLboolean glIsRenderbuffer(GLuint rb){ return rbMap().count(rb)?GL_TRUE:GL_FALSE; }
void glGetRenderbufferParameteriv(GLenum target,GLenum pname,GLint* p){
  if(!p){setErr(GL_INVALID_VALUE,"getRenderbufferParameteriv null");return;}
  auto it=rbMap().find(g_boundRb);
  if(target!=GL_RENDERBUFFER||it==rbMap().end()){setErr(GL_INVALID_OPERATION,"getRenderbufferParameteriv: no bound renderbuffer");return;}
  switch(pname){
    case GL_RENDERBUFFER_WIDTH:p[0]=it->second.w;break;
    case GL_RENDERBUFFER_HEIGHT:p[0]=it->second.h;break;
    case GL_RENDERBUFFER_INTERNAL_FORMAT:p[0]=(GLint)it->second.fmt;break;
    default:unsupported("glGetRenderbufferParameteriv pname");p[0]=0;
  }
}
void glGetFramebufferAttachmentParameteriv(GLenum target,GLenum attachment,GLenum pname,GLint* p){
  (void)target;
  if(!p){setErr(GL_INVALID_VALUE,"getFramebufferAttachmentParameteriv null");return;}
  auto it=fboMap().find(S().boundFbo);
  if(it==fboMap().end()){setErr(GL_INVALID_OPERATION,"getFramebufferAttachmentParameteriv: no FBO bound");return;}
  FboObj& f=it->second;
  GLenum objType=0; GLint objName=0;
  if(attachment==GL_COLOR_ATTACHMENT0){ objType=f.colorTex?0x170F/*GL_TEXTURE*/:0; objName=(GLint)f.colorTex; }
  else if(attachment==GL_DEPTH_ATTACHMENT||attachment==GL_STENCIL_ATTACHMENT||attachment==GL_DEPTH_STENCIL_ATTACHMENT){
    if(f.depthTex){ objType=0x170F; objName=(GLint)f.depthTex; }
    else if(f.depthRb){ objType=GL_RENDERBUFFER; objName=(GLint)f.depthRb; }
  }
  switch(pname){
    case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE:p[0]=(GLint)objType;break;
    case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME:p[0]=objName;break;
    default:unsupported("glGetFramebufferAttachmentParameteriv pname");p[0]=0;
  }
}
GLenum glCheckFramebufferStatus(GLenum target){
  (void)target;
  auto it=fboMap().find(S().boundFbo);
  if(it==fboMap().end()) return GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
  FboObj& f=it->second;
  if(!f.colorTex) return GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
  TexObj* ct=getTex(f.colorTex); if(!ct||ct->w<=0) return GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT;
  int dw=0,dh=0;
  if(f.depthRb){ auto r=rbMap().find(f.depthRb); if(r==rbMap().end()||r->second.w<=0) return GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT; dw=r->second.w; dh=r->second.h; }
  else if(f.depthTex){ TexObj* dt=getTex(f.depthTex); if(!dt||dt->w<=0) return GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT; dw=dt->w; dh=dt->h; }
  else return GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
  if(dw!=ct->w||dh!=ct->h) return GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS;
  return GL_FRAMEBUFFER_COMPLETE;
}
void glStencilFunc(GLenum func,GLint ref,GLuint mask){ glStencilFuncSeparate(GL_FRONT_AND_BACK,func,ref,mask); }
void glStencilFuncSeparate(GLenum face,GLenum func,GLint ref,GLuint mask){
  switch(func){case GL_NEVER:case GL_LESS:case GL_EQUAL:case GL_LEQUAL:case GL_GREATER:case GL_NOTEQUAL:case GL_GEQUAL:case GL_ALWAYS:break;default:setErr(GL_INVALID_ENUM,"stencilFunc");return;}
  if(face==GL_FRONT||face==GL_FRONT_AND_BACK){S().stFunc[0]=func;S().stRef[0]=ref;S().stReadMask[0]=mask;}
  if(face==GL_BACK||face==GL_FRONT_AND_BACK){S().stFunc[1]=func;S().stRef[1]=ref;S().stReadMask[1]=mask;}
}
void glStencilOp(GLenum fail,GLenum zfail,GLenum zpass){ glStencilOpSeparate(GL_FRONT_AND_BACK,fail,zfail,zpass); }
void glStencilOpSeparate(GLenum face,GLenum fail,GLenum zfail,GLenum zpass){
  auto ok=[](GLenum o){ return o==GL_KEEP||o==GL_ZERO||o==GL_REPLACE||o==GL_INCR||o==GL_DECR||o==GL_INVERT||o==GL_INCR_WRAP||o==GL_DECR_WRAP; };
  if(!ok(fail)||!ok(zfail)||!ok(zpass)){setErr(GL_INVALID_ENUM,"stencilOp");return;}
  if(face==GL_FRONT||face==GL_FRONT_AND_BACK){S().stFail[0]=fail;S().stDpFail[0]=zfail;S().stDpPass[0]=zpass;}
  if(face==GL_BACK||face==GL_FRONT_AND_BACK){S().stFail[1]=fail;S().stDpFail[1]=zfail;S().stDpPass[1]=zpass;}
}
void glStencilMask(GLuint mask){ glStencilMaskSeparate(GL_FRONT_AND_BACK,mask); }
void glStencilMaskSeparate(GLenum face,GLuint mask){
  if(face==GL_FRONT||face==GL_FRONT_AND_BACK)S().stWriteMask[0]=mask;
  if(face==GL_BACK||face==GL_FRONT_AND_BACK)S().stWriteMask[1]=mask;
}
void glReadPixels(GLint x,GLint y,GLsizei w,GLsizei h,GLenum format,GLenum type,GLvoid* pixels){
  flushVolBatch();
  if(!g_ready){setErr(GL_INVALID_OPERATION,"readPixels before init");return;}
  if(!pixels||w<=0||h<=0){setErr(GL_INVALID_VALUE,"readPixels args");return;}
  if(format!=GL_RGBA||type!=GL_UNSIGNED_BYTE){ unsupported("glReadPixels format/type (RGBA/UNSIGNED_BYTE only in T3)"); return; }
  if(!S().inFrame){ setErr(GL_INVALID_OPERATION,"readPixels outside frame"); return; }
  WGPUTexture src=nullptr; int tw=0,th=0; bool bgra=false;
  if(S().readFbo){
    auto it=fboMap().find(S().readFbo);
    if(it==fboMap().end()||!it->second.colorTex){ setErr(GL_INVALID_OPERATION,"readPixels: read FBO has no colour attachment"); return; }
    TexObj* t=getTex(it->second.colorTex);
    if(!t){ setErr(GL_INVALID_OPERATION,"readPixels: colour texture missing"); return; }
    uploadTexture(*t);
    if(!t->gpu){ setErr(GL_INVALID_OPERATION,"readPixels: colour texture has no GPU texture"); return; }
    src=t->gpu; tw=t->w; th=t->h;
  } else {
    src=g_frameTex; tw=(int)g_canvasW; th=(int)g_canvasH;
    bgra=(g_surfFmt==WGPUTextureFormat_BGRA8Unorm||g_surfFmt==WGPUTextureFormat_BGRA8UnormSrgb);
  }
  submitEncoderSoFar();
  uint32_t bpr=align256((uint32_t)w*4);
  WGPUBufferDescriptor bd=WGPU_BUFFER_DESCRIPTOR_INIT;
  bd.label=WGPUStringView{"glwgpu-readback",WGPU_STRLEN};
  bd.usage=WGPUBufferUsage_CopyDst|WGPUBufferUsage_MapRead; bd.size=(uint64_t)bpr*(uint64_t)h;
  WGPUBuffer buf=wgpuDeviceCreateBuffer(g_dev,&bd);
  int oy=th-y-h; if(oy<0||x<0||x+w>tw||y<0||y+h>th){ statusf("readPixels region clipped to target (asked %d,%d %dx%d in %dx%d)",x,y,w,h,tw,th); }
  WGPUCommandEncoder enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
  WGPUTexelCopyTextureInfo s{}; s.texture=src; s.mipLevel=0;
  s.origin=WGPUOrigin3D{(uint32_t)std::max(0,x),(uint32_t)std::max(0,oy),0};
  WGPUTexelCopyBufferInfo d{}; d.buffer=buf; d.layout.offset=0; d.layout.bytesPerRow=bpr; d.layout.rowsPerImage=(uint32_t)h;
  WGPUExtent3D e{(uint32_t)w,(uint32_t)h,1};
  wgpuCommandEncoderCopyTextureToBuffer(enc,&s,&d,&e);
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(enc,nullptr); wgpuCommandEncoderRelease(enc);
  flushUniforms(); wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
  MapState ms;
  bool mapped=mapAndWait(buf,ms);
  if(mapped){
    const uint8_t* p=(const uint8_t*)wgpuBufferGetConstMappedRange(buf,0,(size_t)bpr*(size_t)h);
    uint8_t* o=(uint8_t*)pixels;
    for(int row=0;row<h;row++){
      const uint8_t* sp=p+(size_t)(h-1-row)*bpr;   // GL row 0 = bottom
      for(int xx=0;xx<w;xx++){
        o[0]=bgra?sp[xx*4+2]:sp[xx*4+0]; o[1]=sp[xx*4+1]; o[2]=bgra?sp[xx*4+0]:sp[xx*4+2]; o[3]=sp[xx*4+3];
      }
      o+=w*4;
    }
    wgpuBufferUnmap(buf);
  } else {
    memset(pixels,0,(size_t)w*h*4);
    setErr(GL_INVALID_OPERATION,"readPixels map failed");
  }
  wgpuBufferRelease(buf);
  g_enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
}
void glBlitFramebuffer(GLint sx0,GLint sy0,GLint sx1,GLint sy1,GLint dx0,GLint dy0,GLint dx1,GLint dy1,GLenum mask,GLenum filter){
  (void)filter;
  if(mask!=GL_COLOR_BUFFER_BIT){ unsupported("glBlitFramebuffer depth/stencil mask (colour only in T3)"); return; }
  int sw=std::abs(sx1-sx0), sh=std::abs(sy1-sy0), dw=std::abs(dx1-dx0), dh=std::abs(dy1-dy0);
  if(sw<=0||sh<=0||dw<=0||dh<=0){ setErr(GL_INVALID_VALUE,"blitFramebuffer empty rect"); return; }
  if(sw!=dw||sh!=dh){ unsupported("glBlitFramebuffer scaling (same-size copy only in T3)"); return; }
  // read source
  WGPUTexture src=nullptr; int stw=0,sth=0; bool sbgra=false;
  if(S().readFbo){ auto it=fboMap().find(S().readFbo); if(it==fboMap().end()||!it->second.colorTex){setErr(GL_INVALID_OPERATION,"blit: read FBO incomplete");return;}
    TexObj* t=getTex(it->second.colorTex); if(!t){setErr(GL_INVALID_OPERATION,"blit: read texture missing");return;} uploadTexture(*t); if(!t->gpu){setErr(GL_INVALID_OPERATION,"blit: read texture no GPU");return;} src=t->gpu; stw=t->w; sth=t->h; }
  else { src=g_frameTex; stw=(int)g_canvasW; sth=(int)g_canvasH; sbgra=(g_surfFmt==WGPUTextureFormat_BGRA8Unorm||g_surfFmt==WGPUTextureFormat_BGRA8UnormSrgb); }
  // draw destination
  WGPUTexture dst=nullptr; int dtw=0,dth=0; bool dbgra=false;
  if(S().boundFbo){ auto it=fboMap().find(S().boundFbo); if(it==fboMap().end()||!it->second.colorTex){setErr(GL_INVALID_OPERATION,"blit: draw FBO incomplete");return;}
    TexObj* t=getTex(it->second.colorTex); if(!t){setErr(GL_INVALID_OPERATION,"blit: draw texture missing");return;} uploadTexture(*t); if(!t->gpu){setErr(GL_INVALID_OPERATION,"blit: draw texture no GPU");return;} dst=t->gpu; dtw=t->w; dth=t->h; t->gpuAuthoritative=true; }
  else { dst=g_frameTex; dtw=(int)g_canvasW; dth=(int)g_canvasH; dbgra=(g_surfFmt==WGPUTextureFormat_BGRA8Unorm||g_surfFmt==WGPUTextureFormat_BGRA8UnormSrgb); }
  if(sbgra!=dbgra){ unsupported("glBlitFramebuffer across BGRA/RGBA format change (copy via draw instead)"); return; }
  if(!S().inFrame){ setErr(GL_INVALID_OPERATION,"blit outside frame"); return; }
  submitEncoderSoFar();
  int sx=std::min(sx0,sx1), sy=std::min(sy0,sy1), dx=std::min(dx0,dx1), dy=std::min(dy0,dy1);
  WGPUCommandEncoder enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
  WGPUTexelCopyTextureInfo s{}; s.texture=src; s.mipLevel=0; s.origin=WGPUOrigin3D{(uint32_t)sx,(uint32_t)(sth-sy-sh),0};
  WGPUTexelCopyTextureInfo d{}; d.texture=dst; d.mipLevel=0; d.origin=WGPUOrigin3D{(uint32_t)dx,(uint32_t)(dth-dy-dh),0};
  WGPUExtent3D e{(uint32_t)sw,(uint32_t)sh,1};
  wgpuCommandEncoderCopyTextureToTexture(enc,&s,&d,&e);
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(enc,nullptr); wgpuCommandEncoderRelease(enc);
  flushUniforms(); wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
  g_enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
}
void glCopyTexSubImage2D(GLenum target,GLint level,GLint xoff,GLint yoff,GLint x,GLint y,GLsizei w,GLsizei h){
  (void)target;
  if(level!=0){ unsupported("glCopyTexSubImage2D level != 0"); return; }
  if(!S().readFbo){ unsupported("glCopyTexSubImage2D from the default framebuffer (BGRA conversion); use an FBO source"); return; }
  if(!S().inFrame){ setErr(GL_INVALID_OPERATION,"copyTexSubImage outside frame"); return; }
  auto fit=fboMap().find(S().readFbo);
  if(fit==fboMap().end()||!fit->second.colorTex){ setErr(GL_INVALID_OPERATION,"copyTexSubImage: read FBO has no colour attachment"); return; }
  TexObj* st=getTex(fit->second.colorTex); if(!st){ setErr(GL_INVALID_OPERATION,"copyTexSubImage: source texture missing"); return; }
  uploadTexture(*st);
  TexObj& dt=activeTexObj();
  if(dt.isDepth){ unsupported("glCopyTexSubImage2D into a depth texture"); return; }
  if(!dt.gpu||dt.gpuW!=dt.w||dt.gpuH!=dt.h){ /* ensure a GPU texture exists at level 0 dims */ dt.gpuDirty=true; uploadTexture(dt); }
  if(!dt.gpu){ setErr(GL_INVALID_OPERATION,"copyTexSubImage: destination has no GPU texture"); return; }
  submitEncoderSoFar();
  WGPUCommandEncoder enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
  WGPUTexelCopyTextureInfo s{}; s.texture=st->gpu; s.mipLevel=0; s.origin=WGPUOrigin3D{(uint32_t)x,(uint32_t)(st->h-y-h),0};
  WGPUTexelCopyTextureInfo d{}; d.texture=dt.gpu; d.mipLevel=0; d.origin=WGPUOrigin3D{(uint32_t)xoff,(uint32_t)(dt.h-yoff-h),0};
  WGPUExtent3D e{(uint32_t)w,(uint32_t)h,1};
  wgpuCommandEncoderCopyTextureToTexture(enc,&s,&d,&e);
  WGPUCommandBuffer cmd=wgpuCommandEncoderFinish(enc,nullptr); wgpuCommandEncoderRelease(enc);
  flushUniforms(); wgpuQueueSubmit(g_queue,1,&cmd); wgpuCommandBufferRelease(cmd);
  dt.gpuAuthoritative=true;
  g_enc=wgpuDeviceCreateCommandEncoder(g_dev,nullptr);
}

// ------------------------------------------------------------ T5: queries + proc registry
const GLubyte* glGetString(GLenum name){
  static const GLubyte vendor[]="SubQ";
  static const GLubyte renderer[]="glwgpu WebGPU translator";
  static const GLubyte version[]="1.5 glwgpu";
  static const GLubyte glsl[]="1.10";
  // Extensions gl4es normally advertises; kept minimal until Ogre proves a need.
  static const GLubyte extensions[]=
    "GL_ARB_multitexture GL_EXT_texture_env_combine GL_ARB_texture_env_combine "
    "GL_EXT_texture_env_add GL_ARB_multisample GL_EXT_framebuffer_object "
    "GL_ARB_vertex_buffer_object GL_SGIS_generate_mipmap GL_EXT_texture_filter_anisotropic";
  switch(name){
    case GL_VENDOR:return vendor; case GL_RENDERER:return renderer;
    case GL_VERSION_STR:return version; case GL_SHADING_LANGUAGE_VERSION:return glsl;
    case GL_EXTENSIONS:return extensions;
    default: setErr(GL_INVALID_ENUM,"getString"); return nullptr;
  }
}
void glGetIntegerv(GLenum pname,GLint* p){
  if(!p){setErr(GL_INVALID_VALUE,"getIntegerv null");return;}
  State& s=S();
  switch(pname){
    case GL_VIEWPORT:p[0]=s.vpSet?s.vpX:0;p[1]=s.vpSet?s.vpY:0;p[2]=s.vpSet?s.vpW:(GLint)g_canvasW;p[3]=s.vpSet?s.vpH:(GLint)g_canvasH;break;
    case GL_SCISSOR_BOX:p[0]=s.scX;p[1]=s.scY;p[2]=s.scW;p[3]=s.scH;break;
    case GL_MAX_VIEWPORT_DIMS:p[0]=(GLint)g_canvasW;p[1]=(GLint)g_canvasH;break;
    case GL_MAX_TEXTURE_SIZE:p[0]=4096;break;
    case GL_MAX_LIGHTS:p[0]=GLW_MAX_LIGHTS;break;
    case GL_MAX_TEXTURE_UNITS: case GL_MAX_TEXTURE_IMAGE_UNITS: p[0]=GLW_MAX_TEXTURE_UNITS;break;
    case GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS: p[0]=GLW_MAX_TEXTURE_UNITS;break;
    case GL_MAX_VERTEX_ATTRIBS:p[0]=3+GLW_MAX_TEXTURE_UNITS;break;
    case GL_MAX_TEXTURE_COORDS:p[0]=GLW_MAX_TEXTURE_UNITS;break;
    case GL_GENERATE_MIPMAP_SGIS:p[0]=activeTexObj().genMipParam?1:0;break;
    case GL_STENCIL_BITS:p[0]=8;break;
    case GL_DEPTH_BITS:p[0]=24;break;
    case GL_RED_BITS: case GL_GREEN_BITS: case GL_BLUE_BITS: case GL_ALPHA_BITS:p[0]=8;break;
    case GL_SUBPIXEL_BITS:p[0]=4;break;
    case GL_MAX_MODELVIEW_STACK_DEPTH:p[0]=(GLint)s.stacks[0].cap;break;
    case GL_MAX_PROJECTION_STACK_DEPTH:p[0]=(GLint)s.stacks[1].cap;break;
    case GL_MAX_TEXTURE_STACK_DEPTH:p[0]=(GLint)s.stacks[2].cap;break;
    case GL_MAX_ELEMENTS_VERTICES: case GL_MAX_ELEMENTS_INDICES:p[0]=65535;break;
    case GL_ATTRIB_STACK_DEPTH: case GL_MAX_ATTRIB_STACK_DEPTH: case GL_MAX_CLIENT_ATTRIB_STACK_DEPTH:p[0]=0;break;
    case GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT: p[0]=1; break;
    default:{ char b[96]; snprintf(b,sizeof b,"glGetIntegerv pname 0x%x unsupported",(unsigned)pname); unsupported(b); p[0]=0; }
  }
}
void glGetFloatv(GLenum pname,GLfloat* p){
  if(!p){setErr(GL_INVALID_VALUE,"getFloatv null");return;}
  if(pname==GL_MODELVIEW_MATRIX){ memcpy(p,S().stacks[0].st.back().m,64); return; }
  if(pname==GL_PROJECTION_MATRIX){ memcpy(p,S().stacks[1].st.back().m,64); return; }
  if(pname==GL_TEXTURE_MATRIX){ memcpy(p,texMatOf(S().activeUnit).m,64); return; }
  GLint tmp[64]={0};
  const bool ranged = pname==GL_VIEWPORT;
  glGetIntegerv(pname,tmp);
  int n = ranged?4:1;
  for(int i=0;i<n;i++) p[i]=(GLfloat)tmp[i];
}
void glGetBooleanv(GLenum pname,GLboolean* p){
  if(!p){setErr(GL_INVALID_VALUE,"getBooleanv null");return;}
  GLint tmp[64]={0}; glGetIntegerv(pname,tmp); p[0]=tmp[0]?GL_TRUE:GL_FALSE;
}
void glFinish(){ if(g_inst) wgpuInstanceProcessEvents(g_inst); }
void glFlush(){ if(g_inst) wgpuInstanceProcessEvents(g_inst); }
void glHint(GLenum target,GLenum mode){ (void)target;(void)mode; }
// Whole-state attribute stack (GL mask accepted, not fine-grained): Ogre uses
// glPushAttrib/glPopAttrib strictly as balanced save/restore pairs.
static std::vector<State> g_attribStack;
void glPushAttrib(GLbitfield){ g_attribStack.push_back(S()); }
void glPopAttrib(){
  if(g_attribStack.empty()){ setErr(GL_STACK_UNDERFLOW,"glPopAttrib"); return; }
  S()=g_attribStack.back(); g_attribStack.pop_back();
}
// ---- T5: immediate mode (Ogre 2D/font + overlay paths). Vertices are staged
// with the current colour/normal/texcoords and drawn at glEnd through the
// normal indexed path (quads/strips/fans expanded to triangles).
void glBegin(GLenum mode){
  State& s=S();
  if(s.imActive){ setErr(GL_INVALID_OPERATION,"glBegin inside glBegin"); return; }
  switch(mode){ case GL_POINTS: case GL_LINES: case GL_LINE_STRIP: case GL_LINE_LOOP:
    case GL_TRIANGLES: case GL_TRIANGLE_STRIP: case GL_TRIANGLE_FAN: case GL_QUADS: break;
    default: setErr(GL_INVALID_ENUM,"glBegin mode"); return; }
  s.imActive=true; s.imMode=mode;
  s.imPos.clear(); s.imCol.clear(); s.imNrm.clear();
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++) s.imUV[u].clear();
}
static void imVertex(float x,float y,float z){
  State& s=S();
  if(!s.imActive){ setErr(GL_INVALID_OPERATION,"vertex outside glBegin/glEnd"); return; }
  s.imPos.push_back(x); s.imPos.push_back(y); s.imPos.push_back(z);
  for(int c=0;c<4;c++) s.imCol.push_back(s.curColor[c]);
  s.imNrm.push_back(s.curNrm[0]); s.imNrm.push_back(s.curNrm[1]); s.imNrm.push_back(s.curNrm[2]);
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){ s.imUV[u].push_back(s.curUV[u][0]); s.imUV[u].push_back(s.curUV[u][1]); }
}
void glVertex2f(GLfloat x,GLfloat y){ imVertex(x,y,0); }
void glVertex2i(GLint x,GLint y){ imVertex((float)x,(float)y,0); }
void glVertex3f(GLfloat x,GLfloat y,GLfloat z){ imVertex(x,y,z); }
void glVertex3fv(const GLfloat* v){ if(v) imVertex(v[0],v[1],v[2]); }
void glTexCoord2f(GLfloat s,GLfloat t){ State& st=S(); st.curUV[st.clientActiveUnit][0]=s; st.curUV[st.clientActiveUnit][1]=t; }
void glTexCoord3f(GLfloat s,GLfloat t,GLfloat r){ State& st=S(); st.curUV[st.clientActiveUnit][0]=s; st.curUV[st.clientActiveUnit][1]=t; st.curUV[st.clientActiveUnit][2]=r; }
void glMultiTexCoord2f(GLenum unit,GLfloat s,GLfloat t){
  int u=(unit>=GL_TEXTURE0&&unit<GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS)?(int)(unit-GL_TEXTURE0):0;
  S().curUV[u][0]=s; S().curUV[u][1]=t;
}
void glMultiTexCoord2fv(GLenum unit,const GLfloat* v){ if(v) glMultiTexCoord2f(unit,v[0],v[1]); }
void glColor3f(GLfloat r,GLfloat g,GLfloat b){ glColor4f(r,g,b,1.f); }
void glNormal3f(GLfloat x,GLfloat y,GLfloat z){ S().curNrm[0]=x; S().curNrm[1]=y; S().curNrm[2]=z; }
void glWindowPos2i(GLint x,GLint y){ S().rasterPos[0]=(GLfloat)x; S().rasterPos[1]=(GLfloat)y; }
void glWindowPos2d(GLdouble x,GLdouble y){ glWindowPos2i((GLint)x,(GLint)y); }
void glClientActiveTexture(GLenum unit){
  if(unit>=GL_TEXTURE0&&unit<GL_TEXTURE0+GLW_MAX_TEXTURE_UNITS) S().clientActiveUnit=(int)(unit-GL_TEXTURE0);
  else { char b[96]; snprintf(b,sizeof b,"glClientActiveTexture unit 0x%x (%d units)",(unsigned)unit,GLW_MAX_TEXTURE_UNITS); setErr(GL_INVALID_ENUM,b); }
}
void glEnd(){
  State& s=S();
  if(!s.imActive){ setErr(GL_INVALID_OPERATION,"glEnd without glBegin"); return; }
  s.imActive=false;
  int n=(int)(s.imPos.size()/3);
  std::vector<uint32_t> idx;
  switch(s.imMode){
    case GL_TRIANGLES: for(int i=0;i<n;i++) idx.push_back((uint32_t)i); break;
    case GL_QUADS: for(int i=0;i+3<n;i+=4){ idx.push_back(i);idx.push_back(i+1);idx.push_back(i+2); idx.push_back(i);idx.push_back(i+2);idx.push_back(i+3);} break;
    case GL_TRIANGLE_STRIP: for(int i=0;i+2<n;i++){ if(i&1){ idx.push_back(i+1);idx.push_back(i);idx.push_back(i+2);} else { idx.push_back(i);idx.push_back(i+1);idx.push_back(i+2);} } break;
    case GL_TRIANGLE_FAN: for(int i=1;i+1<n;i++){ idx.push_back(0);idx.push_back(i);idx.push_back(i+1);} break;
    default: statusf("immediate mode 0x%x dropped (points/lines not rendered)",(unsigned)s.imMode); return;
  }
  if(idx.empty()) return;
  // Save the app's attribute state around the internal draw.
  Attrib saved[3+GLW_MAX_TEXTURE_UNITS]; for(int i=0;i<3+GLW_MAX_TEXTURE_UNITS;i++) saved[i]=s.att[i];
  int savedActive=s.activeUnit; int savedClient=s.clientActiveUnit;
  glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(3,GL_FLOAT,0,s.imPos.data());
  glEnableClientState(GL_COLOR_ARRAY); glColorPointer(4,GL_FLOAT,0,s.imCol.data());
  glEnableClientState(GL_NORMAL_ARRAY); glNormalPointer(GL_FLOAT,0,s.imNrm.data());
  for(int u=0;u<GLW_MAX_TEXTURE_UNITS;u++){
    if(!s.units[u].enabled2D) continue;
    glClientActiveTexture(GL_TEXTURE0+u);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY); glTexCoordPointer(2,GL_FLOAT,0,s.imUV[u].data());
  }
  glClientActiveTexture(GL_TEXTURE0);
  WGPUBuffer ib=makeScratch(idx.data(),idx.size()*4,WGPUBufferUsage_Index,"glwgpu-imidx");
  doDraw(GL_TRIANGLES,true,(uint32_t)idx.size(),ib,WGPUIndexFormat_Uint32,0,(uint32_t)n,0);
  for(int i=0;i<3+GLW_MAX_TEXTURE_UNITS;i++) s.att[i]=saved[i];
  glActiveTexture(GL_TEXTURE0+savedActive); glClientActiveTexture(GL_TEXTURE0+savedClient);
}

#define GLW_FN(x) {#x,(void*)&x},
extern "C" void* glwGetProcAddress(const char* name) {
  static const struct Entry { const char* n; void* p; } table[] = {
    GLW_FN(glGetError) GLW_FN(glViewport) GLW_FN(glScissor) GLW_FN(glClearColor) GLW_FN(glClear)
    GLW_FN(glClearDepth) GLW_FN(glClearStencil) GLW_FN(glColorMask) GLW_FN(glDepthMask) GLW_FN(glDepthFunc)
    GLW_FN(glBlendFunc) GLW_FN(glBlendFuncSeparate) GLW_FN(glBlendEquation) GLW_FN(glBlendEquationSeparate)
    GLW_FN(glAlphaFunc) GLW_FN(glPolygonOffset) GLW_FN(glFrontFace) GLW_FN(glCullFace) GLW_FN(glShadeModel)
    GLW_FN(glEnable) GLW_FN(glDisable) GLW_FN(glIsEnabled)
    GLW_FN(glMatrixMode) GLW_FN(glPushMatrix) GLW_FN(glPopMatrix) GLW_FN(glLoadIdentity) GLW_FN(glLoadMatrixf)
    GLW_FN(glMultMatrixf) GLW_FN(glFrustum) GLW_FN(glOrtho) GLW_FN(glRotatef) GLW_FN(glTranslatef) GLW_FN(glScalef)
    GLW_FN(glColor4f) GLW_FN(glColor4fv) GLW_FN(glLightfv) GLW_FN(glLightf) GLW_FN(glMaterialfv) GLW_FN(glMaterialf)
    GLW_FN(glLightModelfv) GLW_FN(glLightModeli)
    GLW_FN(glGenTextures) GLW_FN(glDeleteTextures) GLW_FN(glBindTexture) GLW_FN(glActiveTexture)
    GLW_FN(glTexImage2D) GLW_FN(glTexSubImage2D) GLW_FN(glTexParameteri) GLW_FN(glTexEnvi) GLW_FN(glTexEnvf)
    GLW_FN(glTexEnvfv) GLW_FN(glGenerateMipmap) GLW_FN(glGenMipmaps) GLW_FN(glPixelStorei)
    GLW_FN(glGenBuffers) GLW_FN(glDeleteBuffers) GLW_FN(glBindBuffer) GLW_FN(glBufferData) GLW_FN(glBufferSubData)
    GLW_FN(glEnableClientState) GLW_FN(glDisableClientState) GLW_FN(glVertexPointer) GLW_FN(glNormalPointer)
    GLW_FN(glColorPointer) GLW_FN(glTexCoordPointer) GLW_FN(glDrawArrays) GLW_FN(glDrawElements)
    GLW_FN(glTexGenf) GLW_FN(glTexGeni) GLW_FN(glTexGenfv) GLW_FN(glFogf) GLW_FN(glFogi) GLW_FN(glFogfv)
    GLW_FN(glColorMaterial) GLW_FN(glDrawRangeElements)
    GLW_FN(glCombinerInputNV) GLW_FN(glCombinerOutputNV) GLW_FN(glFinalCombinerInputNV)
    GLW_FN(glCombinerParameteriNV) GLW_FN(glCombinerStageParameterfNV) GLW_FN(glCombinerParameterfvNV)
    GLW_FN(glGenFramebuffers) GLW_FN(glDeleteFramebuffers) GLW_FN(glBindFramebuffer)
    GLW_FN(glFramebufferTexture2D) GLW_FN(glGenRenderbuffers) GLW_FN(glDeleteRenderbuffers)
    GLW_FN(glBindRenderbuffer) GLW_FN(glRenderbufferStorage) GLW_FN(glFramebufferRenderbuffer)
    GLW_FN(glCheckFramebufferStatus) GLW_FN(glBlitFramebuffer) GLW_FN(glReadPixels) GLW_FN(glCopyTexSubImage2D)
    GLW_FN(glStencilFunc) GLW_FN(glStencilFuncSeparate) GLW_FN(glStencilOp) GLW_FN(glStencilOpSeparate)
    GLW_FN(glStencilMask) GLW_FN(glStencilMaskSeparate)
    GLW_FN(glGetString) GLW_FN(glGetIntegerv) GLW_FN(glGetFloatv) GLW_FN(glGetBooleanv)
    GLW_FN(glGetTexLevelParameteriv) GLW_FN(glClipPlane) GLW_FN(glBlendColor)
    GLW_FN(glFinish) GLW_FN(glFlush) GLW_FN(glHint)
    GLW_FN(glPushAttrib) GLW_FN(glPopAttrib)
    GLW_FN(glBegin) GLW_FN(glEnd) GLW_FN(glVertex2f) GLW_FN(glVertex2i) GLW_FN(glVertex3f)
    GLW_FN(glVertex3fv) GLW_FN(glTexCoord2f) GLW_FN(glTexCoord3f) GLW_FN(glMultiTexCoord2f)
    GLW_FN(glMultiTexCoord2fv) GLW_FN(glColor3f) GLW_FN(glNormal3f)
    GLW_FN(glWindowPos2i) GLW_FN(glWindowPos2d) GLW_FN(glClientActiveTexture)
    {"glActiveTextureARB",(void*)&glActiveTexture},
    {"glClientActiveTextureARB",(void*)&glClientActiveTexture},
    {"glMultiTexCoord2fARB",(void*)&glMultiTexCoord2f},
    {"glMultiTexCoord2fvARB",(void*)&glMultiTexCoord2fv},
    // EXT-suffixed aliases: Ogre's GL RS uses the EXT FBO API names and calls
    // them without checking for null.
    {"glGenFramebuffersEXT",(void*)&glGenFramebuffers},
    {"glBindFramebufferEXT",(void*)&glBindFramebuffer},
    {"glDeleteFramebuffersEXT",(void*)&glDeleteFramebuffers},
    {"glFramebufferTexture2DEXT",(void*)&glFramebufferTexture2D},
    {"glFramebufferRenderbufferEXT",(void*)&glFramebufferRenderbuffer},
    {"glGenRenderbuffersEXT",(void*)&glGenRenderbuffers},
    {"glBindRenderbufferEXT",(void*)&glBindRenderbuffer},
    {"glDeleteRenderbuffersEXT",(void*)&glDeleteRenderbuffers},
    {"glRenderbufferStorageEXT",(void*)&glRenderbufferStorage},
    {"glCheckFramebufferStatusEXT",(void*)&glCheckFramebufferStatus},
    {"glBlitFramebufferEXT",(void*)&glBlitFramebuffer},
    {"glGenerateMipmapEXT",(void*)&glGenerateMipmap},
    {"glIsFramebufferEXT",(void*)&glIsFramebuffer},
    {"glIsRenderbufferEXT",(void*)&glIsRenderbuffer},
    {"glGetRenderbufferParameterivEXT",(void*)&glGetRenderbufferParameteriv},
    {"glGetFramebufferAttachmentParameterivEXT",(void*)&glGetFramebufferAttachmentParameteriv},
    {"glIsFramebuffer",(void*)&glIsFramebuffer},
    {"glIsRenderbuffer",(void*)&glIsRenderbuffer},
  };
  if (!name) return nullptr;
  for (auto& e : table) if (strcmp(e.n, name) == 0) return e.p;
  statusf("getProcAddress %s -> null (unimplemented; caller must check)", name);
  return nullptr;
}

static uint32_t scanMaxIndex(const GLvoid* pv,GLsizei count,GLenum type){
  const uint8_t* p=(const uint8_t*)pv;
  uint32_t mx=0;
  if(type==GL_UNSIGNED_BYTE){ for(GLsizei i=0;i<count;i++) mx=std::max(mx,(uint32_t)p[i]); }
  else if(type==GL_UNSIGNED_SHORT){ for(GLsizei i=0;i<count;i++){ uint16_t v; memcpy(&v,p+(size_t)i*2,2); mx=std::max(mx,(uint32_t)v); } }
  else { for(GLsizei i=0;i<count;i++){ uint32_t v; memcpy(&v,p+(size_t)i*4,4); mx=std::max(mx,v); } }
  return mx;
}
void glDrawArrays(GLenum mode,GLint first,GLsizei count){
  if(count<0||first<0){setErr(GL_INVALID_VALUE,"drawArrays args");return;}
  if(mode==GL_QUADS){
    if(count%4){setErr(GL_INVALID_VALUE,"GL_QUADS count%4");return;}
    std::vector<uint32_t> idx; idx.reserve(count/4*6);
    for(GLsizei q=0;q<count;q+=4){ uint32_t b=(uint32_t)(first+q);
      idx.push_back(b);idx.push_back(b+1);idx.push_back(b+2); idx.push_back(b);idx.push_back(b+2);idx.push_back(b+3); }
    WGPUBuffer ib=makeScratchCached(idx.data(),idx.size()*4,WGPUBufferUsage_Index,"glwgpu-quadidx");
    uint32_t vcount=(uint32_t)(first+count);
    // client attribs: hint must cover span from `first`; doDraw uploads from first..vcount
    doDraw(GL_QUADS,true,idx.size(),ib,WGPUIndexFormat_Uint32,0,vcount,0);
    return;
  }
  if(mode==GL_TRIANGLE_FAN){
    if(count<3) return;
    std::vector<uint32_t> idx; idx.reserve((count-2)*3);
    for(GLsizei i=1;i+1<count;i++){ uint32_t b=(uint32_t)first; idx.push_back(b); idx.push_back(b+(uint32_t)i); idx.push_back(b+(uint32_t)i+1); }
    WGPUBuffer ib=makeScratchCached(idx.data(),idx.size()*4,WGPUBufferUsage_Index,"glwgpu-fanidx");
    doDraw(GL_TRIANGLES,true,(uint32_t)idx.size(),ib,WGPUIndexFormat_Uint32,0,(uint32_t)(first+count),0);
    return;
  }
  doDraw(mode,false,0,nullptr,WGPUIndexFormat_Undefined,0,(uint32_t)(first+count),(int)first);
}
void glDrawElements(GLenum mode,GLsizei count,GLenum type,const GLvoid* indices){
  { // Shadow-volume batching (see VolBatch). Box volumes are 16 verts: 0..7 the caster
    // box, 8..15 its software extrusion (~1e5 units out) -- all valid geometry. Runs before
    // the per-draw index-buffer hash/cache and max-index scan, which batching does not need.
    State& s=S();
    const Attrib& pa=s.att[0];
    if (mode==GL_TRIANGLES && count>=3 && count%3==0 && s.capStencil && !s.colorMaskR && !s.colorMaskG && !s.colorMaskB && !s.colorMaskA &&
        s.inFrame && g_ready && !pa.buffer && pa.clientPtr && pa.type==GL_FLOAT && pa.size==3 && (pa.stride==0||pa.stride==12) && !s.capAlphaTest &&
        !(s.capClip[0]|s.capClip[1]|s.capClip[2]|s.capClip[3]|s.capClip[4]|s.capClip[5])) {
      const Mat4& mv=s.stacks[0].st.back();
      const uint8_t* p=nullptr;
      if (s.boundElemBuf) { BufObj* b=getBuf(s.boundElemBuf); uint64_t off=(uint64_t)(uintptr_t)indices;
        if (b && off+(uint64_t)count*typeSize(type)<=b->shadow.size()) p=b->shadow.data()+off; }
      else p=(const uint8_t*)indices;
      if (p && mv.m[3]==0.f && mv.m[7]==0.f && mv.m[11]==0.f && mv.m[15]==1.f) {
        static std::vector<uint32_t> all; all.resize(count);
        uint32_t mn=0xFFFFFFFFu, mx=0;
        if (type==GL_UNSIGNED_SHORT) { for(GLsizei i=0;i<count;i++){ uint32_t x=(uint32_t)(p[i*2]|(p[i*2+1]<<8)); all[i]=x; mn=x<mn?x:mn; mx=x>mx?x:mx; } }
        else if (type==GL_UNSIGNED_BYTE) { for(GLsizei i=0;i<count;i++){ uint32_t x=p[i]; all[i]=x; mn=x<mn?x:mn; mx=x>mx?x:mx; } }
        else { for(GLsizei i=0;i<count;i++){ uint32_t x; memcpy(&x,p+(size_t)i*4,4); all[i]=x; mn=x<mn?x:mn; mx=x>mx?x:mx; } }
        // batch key: everything that affects depth/stencil output of a colour-masked draw
        VolKey kk; memset(&kk,0,sizeof kk);
        for(int f=0;f<2;f++){ kk.st[f*4]=s.stFunc[f]; kk.st[f*4+1]=s.stFail[f]; kk.st[f*4+2]=s.stDpFail[f]; kk.st[f*4+3]=s.stDpPass[f]; kk.ref[f]=s.stRef[f]; kk.rm[f]=s.stReadMask[f]; kk.wm[f]=s.stWriteMask[f]; }
        kk.cull=s.capCull; kk.cf=s.cullFace; kk.ff=s.frontFace; kk.df=s.depthFunc; kk.dt=s.capDepthTest; kk.dm=s.depthMask;
        kk.po=s.capPolyOffsetFill; kk.pu=s.polyUnits; kk.pf=s.polyFactor; memcpy(kk.pr,s.stacks[1].st.back().m,64); kk.fbo=s.boundFbo; kk.sc=s.capScissor;
        VolBatch* bt=nullptr; for(int q=0;q<g_vbN;q++) if (memcmp(&g_vbs[q].key,&kk,sizeof kk)==0) { bt=&g_vbs[q]; break; }
        if (!bt) { // capture pipeline/uniforms for this state: position only, MV = identity, wrap ops
          if (g_vbN==4) flushVolBatch();
          bt=&g_vbs[g_vbN];
          WGPUBuffer ib=makeScratchCached(all.data(),(size_t)count*4,WGPUBufferUsage_Index,"glwgpu-volcap");
          Attrib saved[3+GLW_MAX_TEXTURE_UNITS]; for(int q=0;q<3+GLW_MAX_TEXTURE_UNITS;q++){ saved[q]=s.att[q]; if(q) s.att[q].enabled=false; }
          Mat4 savedMv=mv; s.stacks[0].st.back()=identityM();
          GLenum savedOps[6]={s.stFail[0],s.stDpFail[0],s.stDpPass[0],s.stFail[1],s.stDpFail[1],s.stDpPass[1]};
          GLenum* ops[6]={&s.stFail[0],&s.stDpFail[0],&s.stDpPass[0],&s.stFail[1],&s.stDpFail[1],&s.stDpPass[1]};
          for(GLenum* o:ops){ if(*o==GL_INCR)*o=GL_INCR_WRAP; else if(*o==GL_DECR)*o=GL_DECR_WRAP; }
          g_vbCap=bt; g_volCapture=true; g_volCaptured=false;
          doDraw(GL_TRIANGLES,true,(uint32_t)count,ib,WGPUIndexFormat_Uint32,0,mx+1,0);
          g_volCapture=false;
          for(int q=0;q<6;q++) *ops[q]=savedOps[q];
          s.stacks[0].st.back()=savedMv; for(int q=0;q<3+GLW_MAX_TEXTURE_UNITS;q++) s.att[q]=saved[q];
          if (g_volCaptured) { bt->active=true; bt->key=kk; g_vbN++; } else bt=nullptr;
        }
        if (bt) {
          // transform only the referenced vertex range to eye space (volume verts can sit
          // in a large shared client array)
          const Mat4& m=s.stacks[0].st.back(); const uint8_t* vp=(const uint8_t*)pa.clientPtr;
          uint32_t base=(uint32_t)(bt->v.size()/3), nv=mx-mn+1;
          bt->v.resize(bt->v.size()+(size_t)nv*3); float* o=bt->v.data()+(size_t)base*3;
          for(uint32_t i=mn;i<=mx;i++,o+=3){ const float* f=(const float*)(vp+(size_t)i*12);
            o[0]=m.m[0]*f[0]+m.m[4]*f[1]+m.m[8]*f[2]+m.m[12];
            o[1]=m.m[1]*f[0]+m.m[5]*f[1]+m.m[9]*f[2]+m.m[13];
            o[2]=m.m[2]*f[0]+m.m[6]*f[1]+m.m[10]*f[2]+m.m[14]; }
          size_t i0=bt->idx.size(); bt->idx.resize(i0+(size_t)count); uint32_t* io=bt->idx.data()+i0; uint32_t d=base-mn;
          for(GLsizei i=0;i<count;i++) io[i]=all[i]+d;
          return;
        }
      }
    }
  }
  
  if(count<0){setErr(GL_INVALID_VALUE,"drawElements args");return;}
  if(mode==GL_TRIANGLE_FAN){
    if(count<3) return;
    std::vector<uint32_t> src(count); uint32_t mx=0;
    const uint8_t* base=nullptr; std::vector<uint8_t> shadowCopy;
    if(S().boundElemBuf){
      BufObj* b=getBuf(S().boundElemBuf); if(!b){setErr(GL_INVALID_OPERATION,"fan index buffer missing");return;}
      uint64_t off=(uint64_t)(uintptr_t)indices;
      if(off+(uint64_t)count*typeSize(type)>b->shadow.size()){setErr(GL_INVALID_VALUE,"fan indices out of VBO");return;}
      base=b->shadow.data()+off;
    } else {
      if(!indices){setErr(GL_INVALID_VALUE,"fan client indices null");return;}
      base=(const uint8_t*)indices;
    }
    for(GLsizei i=0;i<count;i++){
      uint32_t v = type==GL_UNSIGNED_BYTE? base[i] : type==GL_UNSIGNED_SHORT? (uint32_t)(base[i*2]|(base[i*2+1]<<8)) : (uint32_t)(base[i*4]|(base[i*4+1]<<8)|(base[i*4+2]<<16)|((uint32_t)base[i*4+3]<<24));
      src[i]=v; mx=std::max(mx,v);
    }
    std::vector<uint32_t> idx; idx.reserve((count-2)*3);
    for(GLsizei i=1;i+1<count;i++){ idx.push_back(src[0]); idx.push_back(src[i]); idx.push_back(src[i+1]); }
    WGPUBuffer ib=makeScratchCached(idx.data(),idx.size()*4,WGPUBufferUsage_Index,"glwgpu-fanidx");
    doDraw(GL_TRIANGLES,true,(uint32_t)idx.size(),ib,WGPUIndexFormat_Uint32,0,mx+1,0);
    return;
  }
  if(type!=GL_UNSIGNED_BYTE&&type!=GL_UNSIGNED_SHORT&&type!=GL_UNSIGNED_INT){setErr(GL_INVALID_ENUM,"index type");return;}
  uint32_t vcount=0; WGPUBuffer ib=nullptr; WGPUIndexFormat fmt; uint64_t ioff=0;
  // scanMaxIndex is only needed to size client-attrib spans in doDraw; skip the
  // O(n) scan entirely for VBO-only draws (most static world geometry).
  bool anyClientAttrib=false;
  for(int ai2=0;ai2<3+GLW_MAX_TEXTURE_UNITS;ai2++) if(S().att[ai2].enabled && !S().att[ai2].buffer) { anyClientAttrib=true; break; }
  if(S().boundElemBuf) {
    BufObj* b=getBuf(S().boundElemBuf); if(!b){setErr(GL_INVALID_OPERATION,"index buffer missing");return;}
    if(type==GL_UNSIGNED_BYTE){ // promote via CPU shadow
      uint64_t off=(uint64_t)(uintptr_t)indices;
      if(off+count>b->shadow.size()){setErr(GL_INVALID_VALUE,"indices out of VBO");return;}
      std::vector<uint16_t> v(count); uint32_t mx=0;
      for(size_t i=0;i<count;i++){v[i]=b->shadow[(size_t)off+i];mx=std::max(mx,(uint32_t)v[i]);}
      ib=makeScratchCached(v.data(),v.size()*2,WGPUBufferUsage_Index,"glwgpu-idx16"); fmt=WGPUIndexFormat_Uint16; vcount=mx+1;
    } else {
      ib=ensureGpuBuf(*b); fmt=type==GL_UNSIGNED_SHORT?WGPUIndexFormat_Uint16:WGPUIndexFormat_Uint32;
      ioff=(uint64_t)(uintptr_t)indices;
      // vertex count for client attribs: scan shadow copy (only if any client attrib)
      if (anyClientAttrib) { const uint8_t* p=b->shadow.data()+ioff; vcount=scanMaxIndex(p,count,type)+1; }
    }
  } else {
    if(!indices){setErr(GL_INVALID_VALUE,"client indices null");return;}
    if(type==GL_UNSIGNED_BYTE){
      std::vector<uint16_t> v(count); uint32_t mx=0;
      const uint8_t* p=(const uint8_t*)indices; for(size_t i=0;i<count;i++){v[i]=p[i];mx=std::max(mx,(uint32_t)v[i]);}
      ib=makeScratchCached(v.data(),v.size()*2,WGPUBufferUsage_Index,"glwgpu-idx16"); fmt=WGPUIndexFormat_Uint16; vcount=mx+1;
    } else {
      ib=makeScratchCached(indices,(size_t)count*typeSize(type),WGPUBufferUsage_Index,"glwgpu-idx");
      fmt=type==GL_UNSIGNED_SHORT?WGPUIndexFormat_Uint16:WGPUIndexFormat_Uint32;
      vcount=anyClientAttrib?scanMaxIndex(indices,count,type)+1:0;
    }
  }
  doDraw(mode,true,(uint32_t)count,ib,fmt,(uint32_t)ioff,vcount,0);
}
