// Banland/2008 WebGPU spike (slice 1): one textured, per-vertex-lit box via
// Dawn (emdawnwebgpu port, newer webgpu.h -- see WEBGPU_AUDIT.md / README.md).
//
// Fixed-function emulation intent: this WGSL is *generated to mimic* GL state
//   glEnable(GL_TEXTURE_2D); glTexEnv(GL_MODULATE);
//   glEnable(GL_LIGHTING); one directional light; glColor = diffuse material
// i.e. fragment = texture(uv) * vertexColor * (ambient + diffuse(N,L)).
// Lighting is computed per-vertex (classic FF), in the vertex shader below.

#include <webgpu/webgpu.h>

#include <emscripten.h>
#include <emscripten/html5.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>

// ---------------------------------------------------------------- status log
EM_JS(void, setStatus, (const char* msg), {
  const t = UTF8ToString(msg);
  console.log('[spike] ' + t);
  const el = document.getElementById('status');
  if (el) el.textContent = t;
});

// ------------------------------------------------------------------- globals
static WGPUInstance g_instance = nullptr;
static WGPUSurface g_surface = nullptr;
static WGPUAdapter g_adapter = nullptr;
static WGPUDevice g_device = nullptr;
static WGPUQueue g_queue = nullptr;
static WGPUTextureFormat g_surfaceFormat = WGPUTextureFormat_Undefined;

static WGPURenderPipeline g_pipeline = nullptr;
static WGPUBindGroup g_bindGroup = nullptr;
static WGPUBuffer g_vertexBuffer = nullptr;
static WGPUBuffer g_indexBuffer = nullptr;
static WGPUBuffer g_uniformBuffer = nullptr;
static uint32_t g_indexCount = 0;

static WGPUTexture g_depthTexture = nullptr;
static WGPUTextureView g_depthView = nullptr;
static uint32_t g_depthW = 0, g_depthH = 0;

static bool g_ready = false;       // device + pipeline created
static bool g_failed = false;
static double g_startMs = 0.0;

// ------------------------------------------------------------------ callbacks
// New Dawn header: callback = (status, object, message(StringView), userdata1, userdata2)
static void onRequestAdapter(WGPURequestAdapterStatus status, WGPUAdapter adapter,
                             WGPUStringView message, void*, void*) {
  if (status != WGPURequestAdapterStatus_Success || !adapter) {
    char buf[512];
    snprintf(buf, sizeof buf, "requestAdapter failed status=%d msg=%.*s", (int)status,
             (int)message.length, message.data ? message.data : "");
    setStatus(buf);
    g_failed = true;
    return;
  }
  g_adapter = adapter;
  setStatus("adapter ok, requesting device...");

  WGPUDeviceDescriptor devDesc = WGPU_DEVICE_DESCRIPTOR_INIT;
  devDesc.label = WGPUStringView{"spike-device", WGPU_STRLEN};
  // Uncaptured errors now live on the device descriptor (no wgpuDeviceSetUncapturedErrorCallback).
  devDesc.uncapturedErrorCallbackInfo.callback =
      [](WGPUDevice const*, WGPUErrorType type, WGPUStringView msg, void*, void*) {
        char b[1024];
        snprintf(b, sizeof b, "UNCAUGHT device error type=%d: %.*s", (int)type,
                 (int)msg.length, msg.data ? msg.data : "");
        setStatus(b);
      };
  devDesc.deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
  devDesc.deviceLostCallbackInfo.callback =
      [](WGPUDevice const*, WGPUDeviceLostReason reason, WGPUStringView msg, void*, void*) {
        char b[1024];
        snprintf(b, sizeof b, "device lost reason=%d: %.*s", (int)reason,
                 (int)msg.length, msg.data ? msg.data : "");
        setStatus(b);
      };

  WGPURequestDeviceCallbackInfo cb = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
  cb.mode = WGPUCallbackMode_AllowSpontaneous;
  cb.callback = [](WGPURequestDeviceStatus st, WGPUDevice device, WGPUStringView msg, void*, void*) {
    if (st != WGPURequestDeviceStatus_Success || !device) {
      char b[512];
      snprintf(b, sizeof b, "requestDevice failed status=%d msg=%.*s", (int)st,
               (int)msg.length, msg.data ? msg.data : "");
      setStatus(b);
      g_failed = true;
      return;
    }
    g_device = device;
    setStatus("device ok");
    extern void onDeviceReady();
    onDeviceReady();
  };
  wgpuAdapterRequestDevice(adapter, &devDesc, cb);
}

// ------------------------------------------------------------------ math (col-major)
struct Mat4 { float m[16]; };
static Mat4 identity() { Mat4 r{}; r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.f; return r; }
static Mat4 mul(const Mat4& a, const Mat4& b) { // a*b, col-major
  Mat4 r{};
  for (int c = 0; c < 4; c++) for (int row = 0; row < 4; row++) {
    float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + row] * b.m[c * 4 + k];
    r.m[c * 4 + row] = s;
  }
  return r;
}
static Mat4 perspective(float fovY, float aspect, float znear, float zfar) {
  Mat4 r{};
  float f = 1.f / tanf(fovY * 0.5f);
  r.m[0] = f / aspect; r.m[5] = f;
  r.m[10] = zfar / (znear - zfar); r.m[11] = -1.f;
  r.m[14] = (zfar * znear) / (znear - zfar);
  return r;
}
static Mat4 translate(float x, float y, float z) { Mat4 r = identity(); r.m[12] = x; r.m[13] = y; r.m[14] = z; return r; }
static Mat4 rotX(float a) { Mat4 r = identity(); float c = cosf(a), s = sinf(a); r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c; return r; }
static Mat4 rotY(float a) { Mat4 r = identity(); float c = cosf(a), s = sinf(a); r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c; return r; }

// ------------------------------------------------------------------ geometry
struct Vertex { float pos[3]; float normal[3]; float uv[2]; float color[3]; };

static void addFace(std::vector<Vertex>& v, std::vector<uint32_t>& idx,
                    float n[3], float tint[3], float corners[4][3]) {
  // corners CCW seen from outside; uv (0,0)(1,0)(1,1)(0,1)
  static const float uvs[4][2] = {{0,0},{1,0},{1,1},{0,1}};
  uint32_t base = (uint32_t)v.size();
  for (int i = 0; i < 4; i++) {
    Vertex vt{};
    memcpy(vt.pos, corners[i], sizeof vt.pos);
    memcpy(vt.normal, n, sizeof vt.normal);
    memcpy(vt.uv, uvs[i], sizeof vt.uv);
    memcpy(vt.color, tint, sizeof vt.color);
    v.push_back(vt);
  }
  idx.push_back(base + 0); idx.push_back(base + 1); idx.push_back(base + 2);
  idx.push_back(base + 0); idx.push_back(base + 2); idx.push_back(base + 3);
}

// ------------------------------------------------------------------ WGSL (FF-mimicking, generated)
static const char* kWGSL = R"WGSL(
// Generated to mimic fixed-function state:
//   texture unit 0: GL_MODULATE  -> tex * primaryColor
//   GL_LIGHTING, LIGHT0 directional (position w=0), ambient+diffuse, per-vertex
struct Uniforms { mvp: mat4x4<f32>, model: mat4x4<f32> };
@group(0) @binding(0) var<uniform> u: Uniforms;
@group(0) @binding(1) var colorTex: texture_2d<f32>;
@group(0) @binding(2) var colorSampler: sampler;

struct VSIn {
  @location(0) pos: vec3<f32>,
  @location(1) normal: vec3<f32>,
  @location(2) uv: vec2<f32>,
  @location(3) color: vec3<f32>,
};
struct VSOut {
  @builtin(position) clip: vec4<f32>,
  @location(0) uv: vec2<f32>,
  @location(1) litColor: vec3<f32>,   // gl_FrontColor after FF lighting: color * lighting
};

@vertex
fn vsMain(in: VSIn) -> VSOut {
  var out: VSOut;
  out.clip = u.mvp * vec4<f32>(in.pos, 1.0);
  // Fixed-function per-vertex lighting, one directional light (already normalized direction TO light)
  let L = normalize(vec3<f32>(0.45, 0.80, 0.55));
  let N = normalize((u.model * vec4<f32>(in.normal, 0.0)).xyz); // FF: normals transformed to eye/world space
  let ambient = vec3<f32>(0.34, 0.34, 0.34);
  let diffuse = vec3<f32>(0.95, 0.95, 0.95) * max(dot(N, L), 0.0);
  let lighting = ambient + diffuse;
  out.litColor = in.color * lighting;
  out.uv = in.uv;
  return out;
}

@fragment
fn fsMain(in: VSOut) -> @location(0) vec4<f32> {
  // TK: GL_MODULATE equivalent, then * FF lit vertex color
  let tex = textureSample(colorTex, colorSampler, in.uv);
  return vec4<f32>(tex.rgb * in.litColor, tex.a);
}
)WGSL";

// ------------------------------------------------------------------ canvas size
EM_JS(void, getCanvasSize, (uint32_t* w, uint32_t* h), {
  const c = document.getElementById('canvas');
  const dpr = Math.min(window.devicePixelRatio || 1, 2);
  const cw = c.clientWidth || c.width, ch = c.clientHeight || c.height;
  const W = Math.max(1, Math.round(cw * dpr)), H = Math.max(1, Math.round(ch * dpr));
  if (c.width !== W || c.height !== H) { c.width = W; c.height = H; }
  HEAPU32[w >> 2] = W; HEAPU32[h >> 2] = H;
});
EM_JS(void, setCanvasAttr, (int w, int h), {
  const c = document.getElementById('canvas'); c.width = w; c.height = h;
});

static void configureSurface(uint32_t w, uint32_t h) {
  if (w == 0 || h == 0) return;
  WGPUSurfaceConfiguration cfg = WGPU_SURFACE_CONFIGURATION_INIT;
  cfg.device = g_device;
  cfg.format = g_surfaceFormat;
  cfg.usage = WGPUTextureUsage_RenderAttachment;
  cfg.width = w; cfg.height = h;
  cfg.alphaMode = WGPUCompositeAlphaMode_Auto;
  cfg.presentMode = WGPUPresentMode_Fifo;
  wgpuSurfaceConfigure(g_surface, &cfg);
  setStatus("surface configured");
}

static void ensureDepth(uint32_t w, uint32_t h) {
  if (g_depthTexture && g_depthW == w && g_depthH == h) return;
  if (g_depthView) wgpuTextureViewRelease(g_depthView);
  if (g_depthTexture) { wgpuTextureDestroy(g_depthTexture); wgpuTextureRelease(g_depthTexture); }
  WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
  td.label = WGPUStringView{"depth", WGPU_STRLEN};
  td.usage = WGPUTextureUsage_RenderAttachment;
  td.dimension = WGPUTextureDimension_2D;
  td.size = WGPUExtent3D{w, h, 1};
  td.format = WGPUTextureFormat_Depth24Plus;
  td.mipLevelCount = 1; td.sampleCount = 1;
  g_depthTexture = wgpuDeviceCreateTexture(g_device, &td);
  g_depthView = wgpuTextureCreateView(g_depthTexture, nullptr);
  g_depthW = w; g_depthH = h;
}

// Called from requestDevice callback (spontaneous). Builds everything else.
void onDeviceReady() {
  g_queue = wgpuDeviceGetQueue(g_device);

  // Preferred format: NEW header has no wgpuSurfaceGetPreferredFormat;
  // wgpuSurfaceGetCapabilities(surface, adapter, &caps) -> formats[0].
  WGPUSurfaceCapabilities caps{};
  WGPUStatus st = wgpuSurfaceGetCapabilities(g_surface, g_adapter, &caps);
  if (st != WGPUStatus_Success || caps.formatCount == 0) {
    char b[256]; snprintf(b, sizeof b, "GetCapabilities failed status=%d count=%zu", (int)st, caps.formatCount);
    setStatus(b); g_failed = true; return;
  }
  g_surfaceFormat = caps.formats[0];
  { char b[256]; snprintf(b, sizeof b, "preferred surface format enum=%d (count=%zu)", (int)g_surfaceFormat, caps.formatCount); setStatus(b); }
  wgpuSurfaceCapabilitiesFreeMembers(caps);

  uint32_t w = 960, h = 640; getCanvasSize(&w, &h);
  configureSurface(w, h);
  ensureDepth(w, h);

  // ---- shader module (chained WGSL source, new-header style)
  WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
  wgsl.code = WGPUStringView{kWGSL, strlen(kWGSL)};
  WGPUShaderModuleDescriptor smd = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
  smd.label = WGPUStringView{"ff-box", WGPU_STRLEN};
  smd.nextInChain = &wgsl.chain;
  WGPUShaderModule shader = wgpuDeviceCreateShaderModule(g_device, &smd);

  // ---- bind group layout: uniform + texture + sampler
  WGPUBindGroupLayoutEntry entries[3]{};
  entries[0].binding = 0; entries[0].visibility = WGPUShaderStage_Vertex;
  entries[0].buffer.type = WGPUBufferBindingType_Uniform;
  entries[1].binding = 1; entries[1].visibility = WGPUShaderStage_Fragment;
  entries[1].texture.sampleType = WGPUTextureSampleType_Float;
  entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
  entries[2].binding = 2; entries[2].visibility = WGPUShaderStage_Fragment;
  entries[2].sampler.type = WGPUSamplerBindingType_Filtering;
  WGPUBindGroupLayoutDescriptor bglDesc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
  bglDesc.label = WGPUStringView{"ff-layout", WGPU_STRLEN};
  bglDesc.entryCount = 3; bglDesc.entries = entries;
  WGPUBindGroupLayout bgl = wgpuDeviceCreateBindGroupLayout(g_device, &bglDesc);

  const WGPUBindGroupLayout layouts[1] = {bgl};
  WGPUPipelineLayoutDescriptor plDesc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
  plDesc.label = WGPUStringView{"ff-pl", WGPU_STRLEN};
  plDesc.bindGroupLayoutCount = 1; plDesc.bindGroupLayouts = layouts;
  WGPUPipelineLayout pl = wgpuDeviceCreatePipelineLayout(g_device, &plDesc);

  // ---- pipeline
  WGPUVertexAttribute attrs[4]{};
  attrs[0].format = WGPUVertexFormat_Float32x3; attrs[0].offset = 0;  attrs[0].shaderLocation = 0;
  attrs[1].format = WGPUVertexFormat_Float32x3; attrs[1].offset = 12; attrs[1].shaderLocation = 1;
  attrs[2].format = WGPUVertexFormat_Float32x2; attrs[2].offset = 24; attrs[2].shaderLocation = 2;
  attrs[3].format = WGPUVertexFormat_Float32x3; attrs[3].offset = 32; attrs[3].shaderLocation = 3;
  WGPUVertexBufferLayout vbl{};
  vbl.stepMode = WGPUVertexStepMode_Vertex;
  vbl.arrayStride = sizeof(Vertex);
  vbl.attributeCount = 4; vbl.attributes = attrs;

  WGPUColorTargetState target{};
  target.format = g_surfaceFormat;
  target.writeMask = WGPUColorWriteMask_All;

  WGPUDepthStencilState depth{};
  depth.format = WGPUTextureFormat_Depth24Plus;
  depth.depthWriteEnabled = WGPUOptionalBool_True;
  depth.depthCompare = WGPUCompareFunction_Less;

  WGPURenderPipelineDescriptor pd = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
  pd.label = WGPUStringView{"ff-box-pipeline", WGPU_STRLEN};
  pd.layout = pl;
  pd.vertex.module = shader;
  pd.vertex.entryPoint = WGPUStringView{"vsMain", WGPU_STRLEN};
  pd.vertex.bufferCount = 1; pd.vertex.buffers = &vbl;
  pd.primitive.topology = WGPUPrimitiveTopology_TriangleList;
  pd.primitive.frontFace = WGPUFrontFace_CCW;
  pd.primitive.cullMode = WGPUCullMode_Back; // face windings verified CCW-from-outside (cross=N)
  pd.multisample.count = 1; pd.multisample.mask = 0xFFFFFFFFu;
  pd.depthStencil = &depth;
  WGPUFragmentState fs{};
  fs.module = shader; fs.entryPoint = WGPUStringView{"fsMain", WGPU_STRLEN};
  fs.targetCount = 1; fs.targets = &target;
  pd.fragment = &fs;
  g_pipeline = wgpuDeviceCreateRenderPipeline(g_device, &pd);
  wgpuShaderModuleRelease(shader);

  // ---- geometry: textured box, face = GL primary color tint
  std::vector<Vertex> verts; std::vector<uint32_t> idx;
  const float s = 0.62f;
  { float n[3]={1,0,0},  t[3]={1.0f,0.72f,0.68f}; float c[4][3]={{s,-s,s},{s,-s,-s},{s,s,-s},{s,s,s}}; addFace(verts, idx, n, t, c); }   // +X
  { float n[3]={-1,0,0}, t[3]={0.68f,0.95f,1.0f}; float c[4][3]={{-s,-s,-s},{-s,-s,s},{-s,s,s},{-s,s,-s}}; addFace(verts, idx, n, t, c); } // -X
  { float n[3]={0,1,0},  t[3]={0.78f,1.0f,0.78f}; float c[4][3]={{-s,s,s},{s,s,s},{s,s,-s},{-s,s,-s}}; addFace(verts, idx, n, t, c); }     // +Y
  { float n[3]={0,-1,0}, t[3]={1.0f,0.9f,0.6f}; float c[4][3]={{-s,-s,-s},{s,-s,-s},{s,-s,s},{-s,-s,s}}; addFace(verts, idx, n, t, c); } // -Y
  { float n[3]={0,0,1},  t[3]={1.0f,1.0f,1.0f}; float c[4][3]={{-s,-s,s},{s,-s,s},{s,s,s},{-s,s,s}}; addFace(verts, idx, n, t, c); }     // +Z
  { float n[3]={0,0,-1}, t[3]={0.95f,0.72f,1.0f}; float c[4][3]={{s,-s,-s},{-s,-s,-s},{-s,s,-s},{s,s,-s}}; addFace(verts, idx, n, t, c); } // -Z
  g_indexCount = (uint32_t)idx.size();

  auto makeBuffer = [&](WGPUBufferUsage usage, const void* data, size_t bytes, const char* label) {
    WGPUBufferDescriptor bd = WGPU_BUFFER_DESCRIPTOR_INIT;
    bd.label = WGPUStringView{label, WGPU_STRLEN};
    bd.usage = usage | WGPUBufferUsage_CopyDst;
    bd.size = bytes; bd.mappedAtCreation = WGPU_FALSE;
    WGPUBuffer b = wgpuDeviceCreateBuffer(g_device, &bd);
    wgpuQueueWriteBuffer(g_queue, b, 0, data, bytes);
    return b;
  };
  g_vertexBuffer = makeBuffer(WGPUBufferUsage_Vertex, verts.data(), verts.size() * sizeof(Vertex), "verts");
  g_indexBuffer = makeBuffer(WGPUBufferUsage_Index, idx.data(), idx.size() * sizeof(uint32_t), "idx");
  { // uniform buffer created without initial write (128B: mvp+model), written per-frame
    WGPUBufferDescriptor bd = WGPU_BUFFER_DESCRIPTOR_INIT;
    bd.label = WGPUStringView{"uniforms", WGPU_STRLEN};
    bd.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    bd.size = 128; bd.mappedAtCreation = WGPU_FALSE;
    g_uniformBuffer = wgpuDeviceCreateBuffer(g_device, &bd);
  }

  // ---- procedural checker/stripes texture (64x64 RGBA8), queue.writeTexture
  const uint32_t TEX = 64;
  std::vector<uint8_t> pixels(TEX * TEX * 4);
  for (uint32_t y = 0; y < TEX; y++) for (uint32_t x = 0; x < TEX; x++) {
    uint8_t* p = &pixels[(y * TEX + x) * 4];
    bool checker = ((x / 8) + (y / 8)) % 2 == 0;
    bool stripe = (y % 16) < 3;
    if (stripe) { p[0]=255; p[1]=64; p[2]=64; }
    else if (checker) { p[0]=245; p[1]=240; p[2]=225; }
    else { p[0]=200; p[1]=90; p[2]=40; }
    p[3] = 255;
  }
  WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
  td.label = WGPUStringView{"checker", WGPU_STRLEN};
  td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
  td.dimension = WGPUTextureDimension_2D;
  td.size = WGPUExtent3D{TEX, TEX, 1};
  td.format = WGPUTextureFormat_RGBA8Unorm;
  td.mipLevelCount = 1; td.sampleCount = 1;
  WGPUTexture tex = wgpuDeviceCreateTexture(g_device, &td);
  WGPUTexelCopyTextureInfo dst{};
  dst.texture = tex; dst.mipLevel = 0; dst.origin = WGPUOrigin3D{0,0,0}; dst.aspect = WGPUTextureAspect_All;
  WGPUTexelCopyBufferLayout layout{};
  layout.offset = 0; layout.bytesPerRow = TEX * 4; layout.rowsPerImage = TEX;
  WGPUExtent3D writeSize{TEX, TEX, 1};
  wgpuQueueWriteTexture(g_queue, &dst, pixels.data(), pixels.size(), &layout, &writeSize);
  WGPUTextureView texView = wgpuTextureCreateView(tex, nullptr);

  WGPUSamplerDescriptor sd = WGPU_SAMPLER_DESCRIPTOR_INIT;
  sd.addressModeU = sd.addressModeV = sd.addressModeW = WGPUAddressMode_Repeat;
  sd.magFilter = WGPUFilterMode_Linear; sd.minFilter = WGPUFilterMode_Linear;
  sd.mipmapFilter = WGPUMipmapFilterMode_Nearest;
  WGPUSampler sampler = wgpuDeviceCreateSampler(g_device, &sd);

  // New header: ONE unified WGPUBindGroupEntry {buffer/sampler/textureView all present}
  WGPUBindGroupEntry bgEntries[3]{};
  bgEntries[0].binding = 0; bgEntries[0].buffer = g_uniformBuffer; bgEntries[0].offset = 0; bgEntries[0].size = 128;
  bgEntries[1].binding = 1; bgEntries[1].textureView = texView;
  bgEntries[2].binding = 2; bgEntries[2].sampler = sampler;
  WGPUBindGroupDescriptor bgd = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
  bgd.label = WGPUStringView{"ff-bg", WGPU_STRLEN};
  bgd.layout = bgl; bgd.entryCount = 3; bgd.entries = bgEntries;
  g_bindGroup = wgpuDeviceCreateBindGroup(g_device, &bgd);

  wgpuBindGroupLayoutRelease(bgl);
  wgpuPipelineLayoutRelease(pl);
  wgpuTextureViewRelease(texView);
  wgpuSamplerRelease(sampler);
  wgpuTextureRelease(tex);

  g_ready = true;
  setStatus("ready: box pipeline created, rendering");
  printf("[spike] ready verts=%zu idx=%u\n", verts.size(), g_indexCount);
}

// ------------------------------------------------------------------ frame
static void frame() {
  wgpuInstanceProcessEvents(g_instance);

  uint32_t w = 960, h = 640; getCanvasSize(&w, &h);
  if (!g_ready || g_failed) return;
  if (w != g_depthW || h != g_depthH) { configureSurface(w, h); ensureDepth(w, h); }

  double t = (emscripten_get_now() - g_startMs) / 1000.0;
  float aspect = (float)w / (float)h;
  Mat4 model = mul(rotY((float)(t * 0.35 + 0.7)), rotX((float)(t * 0.22 + 0.5)));
  Mat4 mvp = mul(perspective(0.785398f, aspect, 0.1f, 100.f), mul(translate(0.f, 0.f, -3.6f), model));
  float uniforms[32];
  memcpy(uniforms, mvp.m, 64); memcpy(uniforms + 16, model.m, 64);
  wgpuQueueWriteBuffer(g_queue, g_uniformBuffer, 0, uniforms, sizeof(uniforms));

  WGPUSurfaceTexture surfaceTexture = WGPU_SURFACE_TEXTURE_INIT;
  wgpuSurfaceGetCurrentTexture(g_surface, &surfaceTexture);
  if (surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
      surfaceTexture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal) {
    char b[256]; snprintf(b, sizeof b, "GetCurrentTexture status=%d (outdated=%d lost=%d)", (int)surfaceTexture.status,
                          (int)WGPUSurfaceGetCurrentTextureStatus_Outdated, (int)WGPUSurfaceGetCurrentTextureStatus_Lost);
    setStatus(b);
    if (surfaceTexture.texture) wgpuTextureRelease(surfaceTexture.texture);
    configureSurface(w, h);
    return;
  }
  WGPUTextureView colorView = wgpuTextureCreateView(surfaceTexture.texture, nullptr);

  WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(g_device, nullptr);

  WGPURenderPassColorAttachment color{};
  color.view = colorView;
  color.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED; // new header: 0 is invalid for non-3D attachments
  color.loadOp = WGPULoadOp_Clear; color.storeOp = WGPUStoreOp_Store;
  color.clearValue = WGPUColor{0.07, 0.09, 0.14, 1.0};

  WGPURenderPassDepthStencilAttachment ds{};
  ds.view = g_depthView;
  ds.depthLoadOp = WGPULoadOp_Clear; ds.depthStoreOp = WGPUStoreOp_Store;
  ds.depthClearValue = 1.0f;

  WGPURenderPassDescriptor rp = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
  rp.label = WGPUStringView{"frame", WGPU_STRLEN};
  rp.colorAttachmentCount = 1; rp.colorAttachments = &color;
  rp.depthStencilAttachment = &ds;

  WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(encoder, &rp);
  wgpuRenderPassEncoderSetPipeline(pass, g_pipeline);
  wgpuRenderPassEncoderSetBindGroup(pass, 0, g_bindGroup, 0, nullptr);
  wgpuRenderPassEncoderSetVertexBuffer(pass, 0, g_vertexBuffer, 0, WGPU_WHOLE_SIZE);
  wgpuRenderPassEncoderSetIndexBuffer(pass, g_indexBuffer, WGPUIndexFormat_Uint32, 0, WGPU_WHOLE_SIZE);
  wgpuRenderPassEncoderDrawIndexed(pass, g_indexCount, 1, 0, 0, 0);
  wgpuRenderPassEncoderEnd(pass);
  wgpuRenderPassEncoderRelease(pass);

  WGPUCommandBuffer cmd = wgpuCommandEncoderFinish(encoder, nullptr);
  wgpuCommandEncoderRelease(encoder);
  wgpuQueueSubmit(g_queue, 1, &cmd);
  wgpuCommandBufferRelease(cmd);

  wgpuTextureViewRelease(colorView);
  wgpuTextureRelease(surfaceTexture.texture);
  // NOTE: no wgpuSurfacePresent() on web -- emdawnwebgpu aborts with
  // "wgpuSurfacePresent is unsupported (use requestAnimationFrame via html5.h instead)".
  // Presentation is implicit at queue.submit when driven from emscripten_set_main_loop (rAF).
}

// ------------------------------------------------------------------ main
int main() {
  g_startMs = emscripten_get_now();
  setCanvasAttr(960, 640);
  setStatus("creating instance...");

  WGPUInstanceDescriptor instDesc = WGPU_INSTANCE_DESCRIPTOR_INIT;
  g_instance = wgpuCreateInstance(&instDesc);
  if (!g_instance) { setStatus("wgpuCreateInstance returned null"); return 1; }

  // Emscripten-specific surface: chained canvas-selector source (new header).
  WGPUEmscriptenSurfaceSourceCanvasHTMLSelector canvasSrc =
      WGPU_EMSCRIPTEN_SURFACE_SOURCE_CANVAS_HTML_SELECTOR_INIT;
  canvasSrc.selector = WGPUStringView{"#canvas", WGPU_STRLEN};
  WGPUSurfaceDescriptor surfDesc = WGPU_SURFACE_DESCRIPTOR_INIT;
  surfDesc.label = WGPUStringView{"canvas-surface", WGPU_STRLEN};
  surfDesc.nextInChain = &canvasSrc.chain;
  g_surface = wgpuInstanceCreateSurface(g_instance, &surfDesc);
  if (!g_surface) { setStatus("wgpuInstanceCreateSurface returned null"); return 1; }

  WGPURequestAdapterOptions opts = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
  opts.compatibleSurface = g_surface;
  opts.powerPreference = WGPUPowerPreference_HighPerformance;

  WGPURequestAdapterCallbackInfo cb = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
  cb.mode = WGPUCallbackMode_AllowSpontaneous;
  cb.callback = onRequestAdapter;
  wgpuInstanceRequestAdapter(g_instance, &opts, cb);

  setStatus("waiting for adapter (AllowSpontaneous + ProcessEvents in main loop)...");
  emscripten_set_main_loop(frame, 0, 1); // 0 fps = requestAnimationFrame
  return 0;
}
