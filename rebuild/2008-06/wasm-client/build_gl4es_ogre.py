"""Build gl4es and the unmodified Ogre 1.4.5 GL RenderSystem for the browser client.

gl4es (ptitSeb/gl4es @ 8b1a3da, MIT) supplies desktop OpenGL 1.5/2.1 fixed function on
WebGL, the way GLX/WGL drivers supplied it in 2008. Ogre's GL RenderSystem sources are
compiled exactly as shipped: no source or header rewriting. The only browser code is
BrowserGL4ESSupport.cpp, the GLSupport platform layer (Ogre's GLX/Win32 equivalent).

Outputs: work/wasm-client/gl4es-ogre/libgl4es.a, libOgreGLVanilla.a
"""
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SDK = ROOT / 'tools/emsdk'
GL4ES = ROOT / 'work/wasm-client/deps/gl4es'
OGRE_GL = ROOT / 'tools/libs/ogre-1.4.5/ogrenew/RenderSystems/GL'
# OgreMain headers as compiled into the linked libOgreMainCore.a (same ABI).
OGRE_MAIN_INCLUDE = ROOT / 'work/wasm-castle/build/include'
OGRE_MAIN_SRC = ROOT / 'tools/libs/ogre-1.4.5/ogrenew/OgreMain/src'
CASTLE_COMPAT = ROOT / 'rebuild/2008-06/wasm-castle/compat'
OUT = ROOT / 'work/wasm-client/gl4es-ogre'
# Plugin_ParticleFX.dll of the 2008 client (point/box/... emitters used by Explosion and Fire), built static.
OGRE_PFX = ROOT / 'tools/libs/ogre-1.4.5/ogrenew/PlugIns/ParticleFX'
env = dict(os.environ, EMSDK=str(SDK), EM_CONFIG=str(SDK / '.emscripten'))
EMCC = SDK / 'upstream/emscripten/emcc.py'
EMXX = SDK / 'upstream/emscripten/em++.py'
EMAR = SDK / 'upstream/emscripten/emar.py'

GL4ES_FLAGS = ['-O2', '-DSTATICLIB', '-DNOX11', '-DEGL_NO_X11', '-DNOEGL', '-DNO_GBM',
               '-DDEFAULT_ES=2', '-DNO_INIT_CONSTRUCTOR', '-Wno-pointer-sign', '-Wno-dangling-else',
               '-Wno-deprecated-declarations', '-Wno-incompatible-function-pointer-types',
               '-Wno-int-conversion', '-I' + str(GL4ES / 'include'), '-I' + str(GL4ES / 'src/util'),
               '-I' + str(GL4ES / 'src/glx'), '-I' + str(GL4ES / 'src/gl')]
OGRE_FLAGS = ['-std=c++11', '-O1', '-fexceptions', '-DOGRE_STATIC_LIB', '-DOGRE_NONCLIENT_BUILD',
              '-Wno-deprecated-declarations', '-Wno-register',
              # 2007-era sources against a modern clang: g++ 4.x leaked <cstdlib> via <string> and
              # allowed the enum->uint narrowing in atifs ps_1_4.cpp. Flags only, sources untouched.
              '-Wno-c++11-narrowing', '-include', 'cstdlib',
              '-include', str(Path(__file__).with_name('MsvcCrtRand.h')),   # MSVC CRT rand range
              '-I' + str(CASTLE_COMPAT), '-I' + str(OGRE_MAIN_INCLUDE), '-I' + str(OGRE_MAIN_SRC),
              '-include', str(CASTLE_COMPAT / 'LegacyCharTraits.h'),
              # Win32 build configuration of OgreGLHardwareBufferManager.h (see stage_win32_buffer_threshold).
              '-I' + str(OUT / 'ogre-gl-win32'),
              '-I' + str(OGRE_GL / 'include'), '-I' + str(OGRE_GL / 'src/nvparse'),
              '-I' + str(OGRE_GL / 'src/atifs/include'), '-I' + str(OGRE_GL / 'src/GLSL/include'),
              # GL/glu.h: Ogre's own include/GL has glew.h but no glu.h.
              '-I' + str(GL4ES / 'include'),
              # gl4es's own GL/gl.h does this on Emscripten: route glXxx to gl4es_glXxx so the
              # desktop GL entry points do not collide with Emscripten's WebGL glXxx.
              '-DMANGLE(x)=gl4es_gl##x', '-include', str(GL4ES / 'include/GL/gl_mangle.h')]


def makefile_names(folder, pattern=r'[\w.]+\.cpp'):
    return set(re.findall(pattern, (folder / 'Makefile.am').read_text()))


# gl4es driver fixes (translation layer only; Ogre/Roblox sources stay untouched).
# texture_params.c: GL_TEXTURE_WIDTH/HEIGHT for level>0 returned 0 unless auto-mipmaps were on,
# so an explicitly uploaded mip chain (Ogre Texture::_loadImages with image mipmaps, e.g. the
# 2008 shadeTex chain) read as "driver refused the texture". Desktop GL reports every level
# up to GL_TEXTURE_MAX_LEVEL that the app allocated; Ogre allocates all of them.
GL4ES_FIXES = {
    # buffers.c: glMapBuffer is emulated with a CPU copy and glUnmapBuffer re-uploads the WHOLE buffer. Ogre's
    # ShadowCaster::generateShadowVolume locks the shared shadow index buffer HBL_DISCARD (glBufferData NULL, then
    # glMapBuffer) once per caster and writes only a prefix, so every caster re-sent the full buffer (>50% of a
    # frame), and finding the written extent by scanning cost ~10% more. Instead, element buffers orphaned with
    # glBufferData(NULL) are filled lazily: rbx_lazy tracks `up`, the prefix whose GPU bytes equal the CPU copy;
    # unmap resets it to 0, and every indexed draw (fpe.c, the only GPU reader of an element store) first uploads
    # [up, last index byte it reads) from the CPU copy. Each draw therefore reads exactly the bytes desktop GL's
    # store would hold (the CPU copy). Bytes past every draw's range are never read; after an orphan they are
    # undefined in GL anyway. Binding a tracked buffer to another target, or deleting/re-specifying it with data,
    # flushes or stops tracking it, so every other path keeps gl4es's whole-store semantics.
    'buffers.c': [
        ('KHASH_MAP_IMPL_INT(buff, glbuffer_t *);\n',
         'KHASH_MAP_IMPL_INT(buff, glbuffer_t *);\n'
         '// Lazily filled orphaned element buffers: GPU bytes [0, up) equal the CPU copy.\n'
         'typedef struct { glbuffer_t* b; GLsizeiptr up; } rbx_lazy_t;\n'
         'static rbx_lazy_t rbx_lazy[16];\n'
         'static rbx_lazy_t* rbx_lazy_find(glbuffer_t* b) {\n'
         '    for (int i = 0; i < 16; ++i) if (rbx_lazy[i].b == b) return &rbx_lazy[i];\n'
         '    return NULL;\n'
         '}\n'
         'static void rbx_lazy_drop(glbuffer_t* b) { rbx_lazy_t* o = rbx_lazy_find(b); if (o) o->b = NULL; }\n'
         'static void rbx_lazy_mark(glbuffer_t* b) {\n'
         '    rbx_lazy_t* o = rbx_lazy_find(b);\n'
         '    if (!o) o = rbx_lazy_find(NULL);\n'
         '    if (o) { o->b = b; o->up = 0; }   // no free slot: untracked, unmap uploads the whole store\n'
         '}\n'
         '// Upload the rest of the CPU copy and stop tracking (store no longer used only by indexed draws).\n'
         'static void rbx_lazy_flush(glbuffer_t* b) {\n'
         '    rbx_lazy_t* o = rbx_lazy_find(b);\n'
         '    if (!o) return;\n'
         '    if (o->up < b->size && b->real_buffer) {\n'
         '        LOAD_GLES(glBufferSubData);\n'
         '        bindBuffer(GL_ELEMENT_ARRAY_BUFFER, b->real_buffer);\n'
         '        gles_glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, o->up, b->size - o->up, (char*)b->data + o->up);\n'
         '    }\n'
         '    o->b = NULL;\n'
         '}\n'
         '// Called by fpe glDrawElements* with b bound to GL_ELEMENT_ARRAY_BUFFER: GPU must match [0, need).\n'
         'void rbx_elements_ready(glbuffer_t* b, uintptr_t need) {\n'
         '    rbx_lazy_t* o = rbx_lazy_find(b);\n'
         '    if (!o) return;\n'
         '    if (need > (uintptr_t)b->size) need = b->size;\n'
         '    if ((GLsizeiptr)need > o->up) {\n'
         '        LOAD_GLES(glBufferSubData);\n'
         '        gles_glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, o->up, need - o->up, (char*)b->data + o->up);\n'
         '        o->up = need;\n'
         '    }\n'
         '}\n', 1),
        ('            buff->type = target;    //TODO: check if old binding?\n',
         '            if (target != GL_ELEMENT_ARRAY_BUFFER) rbx_lazy_flush(buff);\n'
         '            buff->type = target;    //TODO: check if old binding?\n', 1),
        ('    buff->access = GL_READ_WRITE;\n    if (data)\n        memcpy(buff->data, data, size);\n',
         '    buff->access = GL_READ_WRITE;\n    if (data)\n        memcpy(buff->data, data, size);\n'
         '    if (!data && buff->real_buffer && buff->type == GL_ELEMENT_ARRAY_BUFFER) rbx_lazy_mark(buff);\n'
         '    else rbx_lazy_drop(buff);\n', 2),
        ('        gles_glBufferSubData(buff->type, 0, buff->size, buff->data);\n',
         '        rbx_lazy_t* rbx_o = rbx_lazy_find(buff);\n'
         '        if (rbx_o) rbx_o->up = 0;   // CPU copy may differ anywhere: refilled before the next draw\n'
         '        else gles_glBufferSubData(buff->type, 0, buff->size, buff->data);\n', 2),
        ('                    free(buff);\n', '                    rbx_lazy_drop(buff);\n                    free(buff);\n', 1),
    ],
    # fpe.c, two per-draw costs in the translation layer only:
    #  - glDrawElements*/Instanced with an element VBO: call rbx_elements_ready (buffers.c above) so the GPU store holds
    #    the CPU copy up to the last index this draw reads before the draw is issued.
    #  - realize_glenv re-specified a vertex attrib whenever its VBO differed from the CURRENT GL_ARRAY_BUFFER binding,
    #    so a mesh with attribs in several VBOs re-sent every glVertexAttribPointer + glBindBuffer each draw (~3000
    #    per frame). glVertexAttribPointer captures the buffer bound when it is called; the binding afterwards does
    #    not affect the attrib. The remaining checks still compare the full hardware record (size, type, normalized,
    #    stride, buffer, real buffer, offset / client pointer, enable), so an attrib is re-sent whenever anything
    #    the draw reads changed. Deleted buffers are already handled (rebind_real_buff_arrays zeroes w->real_buffer)
    #    and Emscripten never reuses GL object names.
    'fpe.c': [
        ('        bindBuffer(GL_ELEMENT_ARRAY_BUFFER, glstate->vao->elements->real_buffer);\n',
         '        bindBuffer(GL_ELEMENT_ARRAY_BUFFER, glstate->vao->elements->real_buffer);\n'
         '        { extern void rbx_elements_ready(glbuffer_t* b, uintptr_t need);\n'
         '          rbx_elements_ready(glstate->vao->elements, (uintptr_t)indices - (uintptr_t)glstate->vao->elements->data\n'
         '              + (uintptr_t)count * (type == GL_UNSIGNED_INT ? 4 : type == GL_UNSIGNED_BYTE ? 1 : 2)); }\n', 2),
        ('                || v->real_buffer!=w->real_buffer || (w->real_buffer!=0 && v->real_pointer != w->real_pointer) \n'
         '                || w->real_buffer!=glstate->bind_buffer.array) {\n',
         '                || v->real_buffer!=w->real_buffer || (w->real_buffer!=0 && v->real_pointer != w->real_pointer)) {\n', 1),
    ],
    # getter.c glGetIntegerv(GL_STENCIL_BITS): RBX::RenderNew::EffectSettings::update (via G3D::glGetInteger) asks
    # for it on lighting updates; gl4es forwarded it to WebGL getParameter, a synchronous GPU round trip that stalls
    # the pipeline (~35-50% of a profiled frame under SwiftShader). The default framebuffer's stencil depth is fixed
    # for the life of the context, so the first answer is cached; FBO-bound queries still go to the driver.
    'getter.c': [(
        '''        default:
            errorGL();
            gles_glGetIntegerv(pname, params);
    }
}
AliasExport(void,glGetIntegerv,,(GLenum pname, GLint *params));''',
        '''        case GL_STENCIL_BITS:
            if (glstate->fbo.fbo_draw->id == 0) {
                static GLint rbx_default_stencil_bits = -1;
                if (rbx_default_stencil_bits < 0)
                    gles_glGetIntegerv(pname, &rbx_default_stencil_bits);
                *params = rbx_default_stencil_bits;
                break;
            }
            errorGL();
            gles_glGetIntegerv(pname, params);
            break;
        default:
            errorGL();
            gles_glGetIntegerv(pname, params);
    }
}
AliasExport(void,glGetIntegerv,,(GLenum pname, GLint *params));''', 1)],
    'texture_params.c': [(
        'if(level && !(bound->mipmap_auto || bound->mipmap_need))',
        'if(level && !(bound->mipmap_auto || bound->mipmap_need || (bound->max_level!=-1 && level<=bound->max_level)))',
        2)],
    # fpe_shader.c fpe_CustomVertexShader (ARB vertex program + fixed-function fragment), 3 bugs:
    #  - "Color = _gl4es_Color;" was sprintf'd but never appended, so Color stayed unwritten;
    #  - the FPE fragment reads SecColor (separate specular) but the wrapper never declared it, so
    #    every such program failed to link ("varying SecColor does not match any VERTEX varying"):
    #    Ogre's stencil-shadow extrusion program, i.e. all 2008 stencil shadows;
    #  - a leftover debug printf of every custom vertex shader.
    # ARB semantics: result.color.* the program does not write is undefined; write the program's
    # own outputs when it has them, else 0.
    'fpe_shader.c': [
        (r'''if(default_fragment) printf("fpe_CustomVertexShader(%p, %p, %d)\n%s\ncolor=%d\n", initial, state, default_fragment, initial, color);
''', '', 1),
        (r'''    // wrap main if needed
    if(planes || color) {''',
         r'''    int seccolor = default_fragment && !strstr(initial, "SecColor");
    if(seccolor) {
        ShadAppend("varying lowp vec4 SecColor;\n");
        ++headline;
    }
    // wrap main if needed
    if(planes || color || seccolor) {''', 1),
        (r'''        if(color) {
            sprintf(buff, "Color = _gl4es_Color;\n");
        }''',
         r'''        if(color) {
            sprintf(buff, "Color = %s;\n", strstr(initial, "gl_FrontColor")?"gl_FrontColor":"_gl4es_Color");
            ShadAppend(buff);
        }
        if(seccolor)
            ShadAppend(strstr(initial, "gl_FrontSecondaryColor")?"SecColor = gl_FrontSecondaryColor;\n":"SecColor = vec4(0.);\n");''', 1),
    ],
    # glx/hardext.c GetHardwareExtensions(notest): Emscripten installs no gles_getProcAddress hook, so gl4es takes the
    # "Hardware test disabled" branch, which never sets maxcolorattach (the tested branch floors it at 1). It stayed 0,
    # so every glFramebufferTexture2D(GL_COLOR_ATTACHMENT0) returned GL_INVALID_ENUM and no FBO ever got a color
    # attachment. GLES 2.0 core guarantees exactly one color attachment.
    'hardext.c': [(
        '''            hardext.maxdrawbuffers = 1;
#ifdef AMIGAOS4
            hardext.glsl300es = 1;''',
        '''            hardext.maxdrawbuffers = 1;
            hardext.maxcolorattach = 1;
#ifdef AMIGAOS4
            hardext.glsl300es = 1;''',
        1)],
    # texture.c gl4es_glTexSubImage2D with GL_GENERATE_MIPMAP on a GLES2 backend rebuilt the chain in software with
    # glTexSubImage2D into levels 1..n, which only exist when the app allocated them. Desktop GL allocates and fills
    # the whole chain from level 0. Ogre GLTextureBuffer::blitFromMemory's temporary source texture sets
    # GL_TEXTURE_MAX_LEVEL 1000 + GL_GENERATE_MIPMAP and allocates level 0 only, so every sub-upload failed
    # (INVALID_OPERATION), the texture stayed mip-incomplete and the trilinear FBO blit sampled opaque black. Use the
    # backend's glGenerateMipmap (allocates every level) when the texture is mipmappable there.
    'texture.c': [(
        '''        if(genmipmap && (globals4es.automipmap!=3)) {''',
        '''        if(genmipmap && callgeneratemipmap && (globals4es.automipmap!=3) && !(bound->npot && hardext.npot<2)) {
            extern void APIENTRY_GL4ES gl4es_glGenerateMipmap(GLenum target);
            gl4es_glGenerateMipmap(target);
        } else if(genmipmap && (globals4es.automipmap!=3)) {''',
        1)],
    # framebuffers.c gl4es_glFramebufferTexture2D skipped the attach when the FBO's recorded attachment had the same
    # app texture name. A texture deleted and re-created under that name (Ogre GLTextureBuffer::blitFromMemory makes
    # a fresh tempTex per scaled NPOT blit on its one temporary FBO) stayed attached to the deleted GL object, so every
    # hardware-scaled upload (80x80 hotbar icons, 24x24 camera buttons) drew into an incomplete FBO. Skip only when
    # that same texture object is still the one bound to this attachment.
    'framebuffers.c': [
        ('''    if(old_attachment) {
        gltexture_t* old = gl4es_getTexture(old_attachment_type, old_attachment);
        if(old) {''',
         '''    int still_attached = 0;
    if(old_attachment) {
        gltexture_t* old = gl4es_getTexture(old_attachment_type, old_attachment);
        still_attached = old && old->binded_fbo == fb->id && old->binded_attachment == attachment;
        if(old) {''', 1),
        ('''    if ((old_attachment_type == textarget) && (old_attachment == (tex?tex->texture:texture)))
    {''',
         '''    if (still_attached && (old_attachment_type == textarget) && (old_attachment == (tex?tex->texture:texture)))
    {''', 1),
    ],
    # DECAL DEPTH BIAS (enable.c). The 2008 GL path is Ogre GLRenderSystem::_setDepthBias, verified in the original
    # rggl.dll at 1001a2e0: enable/disable GL_POLYGON_OFFSET_FILL, _POINT (0x2A01), _LINE, then glPolygonOffset(-slope,
    # -constant). Decal chunks use polygonOffset -0.2 (Roblox.exe 0082d1c8, Texture -0.1 at 0082d1cc) * -16
    # (RenderSceneNew2008) = constantBias 3.2 -> glPolygonOffset(0, -3.2): 3.2 * r with r = 2^-24 on the 24-bit depth
    # buffer the GL path asks for; WebGL here also has 24 depth bits, so offset FILL reaches WebGL unchanged.
    # GL_POLYGON_OFFSET_POINT is desktop-only: gl4es forwarded it (default case), so every pass raised a WebGL
    # INVALID_ENUM (~36 per frame, "too many errors" hides real ones). Desktop GL accepts it and only points use it;
    # Roblox draws no points, so it is shadowed in gl4es state like GL_POLYGON_OFFSET_LINE above.
    'enable.c': [
        ('#ifndef GL_POLYGON_OFFSET_LINE\n#define GL_POLYGON_OFFSET_LINE 0x2A02\n#endif\n',
         '#ifndef GL_POLYGON_OFFSET_LINE\n#define GL_POLYGON_OFFSET_LINE 0x2A02\n#endif\n'
         '#ifndef GL_POLYGON_OFFSET_POINT\n#define GL_POLYGON_OFFSET_POINT 0x2A01\n#endif\n'
         'static GLboolean rbx_polypoint_offset;   // desktop-only cap: shadowed, never forwarded to GLES\n', 1),
        ('        GO(GL_POLYGON_OFFSET_LINE, polyline_offset);\n',
         '        GO(GL_POLYGON_OFFSET_LINE, polyline_offset);\n'
         '        case GL_POLYGON_OFFSET_POINT: rbx_polypoint_offset = enable; break;\n', 1),
        ('        isenabled(GL_POLYGON_OFFSET_LINE, polyline_offset);\n',
         '        isenabled(GL_POLYGON_OFFSET_LINE, polyline_offset);\n'
         '        case GL_POLYGON_OFFSET_POINT: return rbx_polypoint_offset;\n', 1),
    ],
    # D3D9 render-system depth bias (owner choice 2026-12-07), replaces rggl.dll glPolygonOffset(0,-3.2).
    # rggl.dll 1001a2e0 (Ogre GLRenderSystem::_setDepthBias) issues glPolygonOffset(-slope, -constant); decals reach
    # it as constant 3.2 (Roblox.exe 0082d1c8 -0.2 * -16), i.e. 3.2 depth units = 3.2 * 2^-24 of the 24-bit range,
    # which z-fights up close and at grazing angles (flick.cjs: front decal 74-99% speckle at 4-25 studs).
    # Ogre 1.4.5 D3D9RenderSystem::_setDepthBias (the D3D9 render system that 2008 Windows machines rendered
    # with) sets D3DRS_DEPTHBIAS = -constant / 250000 as an absolute fraction of the depth range and
    # D3DRS_SLOPESCALEDEPTHBIAS = -slope. GL polygon-offset units are r = 2^-24 of that range on the 24-bit WebGL
    # depth buffer, so the identical absolute bias is units * 2^24 / 250000 (3.2 -> 214.7 units); factor (slope
    # scale) has the same meaning in both APIs and passes unchanged. Applied where gl4es forwards to WebGL only:
    # the GL-visible state (glGetFloatv, glPushAttrib/glPopAttrib) keeps the values Ogre set.
    # Staged gles.c lives outside gl/wrap, so its relative includes are made absolute.
    'gles.c': [
        *[(f'#include "{rel}"\n', f'#include "{(GL4ES / "src/gl/wrap" / rel).resolve().as_posix()}"\n', 1)
          for rel in ('gles.h', '../gl4es.h', '../loader.h', '../depth.h', '../../glx/hardext.h', 'skips.h')],
        ('    gles_glPolygonOffset(factor, units);\n',
         '    gles_glPolygonOffset(factor, units * (16777216.0f / 250000.0f));   // D3D9 DEPTHBIAS, see build_gl4es_ogre.py\n', 1),
    ],
}

# PERF (buffers.c gl4es_glBufferData): ShadowCaster::generateShadowVolume locks Ogre's shared 102400-byte shadow index
# buffer HBL_DISCARD once per caster, i.e. glBufferData(GL_ELEMENT_ARRAY_BUFFER, 102400, NULL) ~840 times a frame on
# crossroads, and gl4es forwarded each one to WebGL: 86 MB of fresh, zero-filled GPU-process allocations per frame.
# glBufferData(NULL) at the same size and usage only declares the old contents undefined; the store keeps its size
# and usage. Element buffers orphaned that way are tracked by rbx_lazy (above): every indexed draw first uploads the
# CPU copy up to the last index it reads, and unmap of an untracked buffer re-uploads the whole store, so no draw
# reads a byte the app did not write. The WebGL re-allocation is therefore skipped when it would change nothing
# the app can observe; the first allocation, any size/usage change and every call with data still reach WebGL.
GL4ES_FIXES['buffers.c'].append((
    '        if(!buff->real_buffer) {\n'
    '            LOAD_GLES(glGenBuffers);\n'
    '            gles_glGenBuffers(1, &buff->real_buffer);\n'
    '        }\n'
    '        LOAD_GLES(glBufferData);\n'
    '        LOAD_GLES(glBindBuffer);\n'
    '        bindBuffer(target, buff->real_buffer);\n'
    '        gles_glBufferData(target, size, data, usage);\n',
    '        int rbx_fresh = !buff->real_buffer;\n'
    '        if(!buff->real_buffer) {\n'
    '            LOAD_GLES(glGenBuffers);\n'
    '            gles_glGenBuffers(1, &buff->real_buffer);\n'
    '        }\n'
    '        LOAD_GLES(glBufferData);\n'
    '        LOAD_GLES(glBindBuffer);\n'
    '        bindBuffer(target, buff->real_buffer);\n'
    '        if (data || rbx_fresh || target != GL_ELEMENT_ARRAY_BUFFER || size != buff->size || usage != buff->usage)\n'
    '            gles_glBufferData(target, size, data, usage);   // else: orphan of an unchanged store, see build_gl4es_ogre.py\n',
    1))


def stage_gl4es(source):
    fixes = GL4ES_FIXES.get(source.name)
    if not fixes:
        return source
    text = source.read_text()
    for old, new, count in fixes:
        if text.count(old) != count:
            raise SystemExit(f'gl4es fix anchor changed in {source.name}: {old}')
        text = text.replace(old, new)
    staged = OUT / 'gl4es-staged' / source.name
    staged.parent.mkdir(parents=True, exist_ok=True)
    if not staged.is_file() or staged.read_text() != text:
        staged.write_text(text)
    return staged


def gl4es_sources():
    text = (GL4ES / 'src/CMakeLists.txt').read_text()
    block = text[text.index('SET(GL_SRC'):text.index(')', text.index('SET(GL_SRC'))]
    names = re.findall(r'\$\{CMAKE_CURRENT_SOURCE_DIR\}/([\w/]+\.c)', block)
    # Non-Linux branch of the same CMakeLists: only hardext.c from glx/.
    return [stage_gl4es(GL4ES / 'src' / n) for n in names] + [stage_gl4es(GL4ES / 'src/glx/hardext.c')]


# Ogre GL RenderSystem staged fixes (D3D9 semantics of the 2008 default render system, owner request 2026-12-07 for black text).
# GLRenderSystem::_setTextureBlendMode maps LBX_SOURCE2 to GL_REPLACE but still feeds GL_SOURCE0 from source1. TwoDManager::
# render (OgreRbxNodeTwoDManager.cpp 'ft0 / PF_A8': source1=TEXTURE, source2=DIFFUSE, LBX_SOURCE2) therefore got the A8
# texture's RGB (0,0,0), i.e. every font glyph black whatever colour drawFont2D was given; D3D9 (D3DTOP_SELECTARG2) takes the
# diffuse colour, which carries the requested text colour, with the glyph alpha from the texture.
OGRE_GL_FIXES = {
    'OgreGLRenderSystem.cpp': [(
        '\t\tglActiveTextureARB(GL_TEXTURE0 + stage);\n\t\tglTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);\n\n\t    if (bm.blendType == LBT_COLOUR)',
        '\t\tif (bm.operation == LBX_SOURCE2)\n\t\t\tsrc1op = src2op;   // D3DTOP_SELECTARG2, see build_gl4es_ogre.py\n\n\t\tglActiveTextureARB(GL_TEXTURE0 + stage);\n\t\tglTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);\n\n\t    if (bm.blendType == LBT_COLOUR)', 1)],
}


def stage_ogre_gl(source):
    fixes = OGRE_GL_FIXES.get(source.name)
    if not fixes:
        return source
    text = source.read_text(encoding='utf-8', errors='replace')
    for old, new, count in fixes:
        if text.count(old) != count:
            raise SystemExit(f'Ogre GL fix anchor changed in {source.name}')
        text = text.replace(old, new)
    staged = OUT / 'ogre-gl-staged' / source.name
    staged.parent.mkdir(parents=True, exist_ok=True)
    if not staged.is_file() or staged.read_text(encoding='utf-8') != text:
        staged.write_text(text, encoding='utf-8')
    return staged


def ogre_gl_sources():
    src = OGRE_GL / 'src'
    names = makefile_names(src)
    files = sorted(stage_ogre_gl(p) for p in src.glob('*.cpp') if p.name in names)
    for folder in (src / 'GLSL/src', src / 'nvparse', src / 'atifs/src'):
        names = makefile_names(folder)
        files += sorted(p for p in folder.glob('*.cpp') if p.name in names)
    return files + [HERE / 'BrowserGL4ESSupport.cpp']


def compile_one(job):
    compiler, flags, source, obj = job
    if obj.is_file() and obj.stat().st_mtime > source.stat().st_mtime:
        return source, True, ''
    r = subprocess.run([sys.executable, str(compiler), *flags, '-c', str(source), '-o', str(obj)],
                       env=env, text=True, capture_output=True)
    return source, r.returncode == 0, r.stdout + r.stderr


def build(name, compiler, flags, sources):
    objdir = OUT / name
    objdir.mkdir(parents=True, exist_ok=True)
    jobs = [(compiler, flags, s, objdir / (s.parent.name + '_' + s.stem + '.o')) for s in sources]
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        results = list(pool.map(compile_one, jobs))
    failed = [(s, log) for s, ok, log in results if not ok]
    for s, log in failed:
        print('FAIL', s.name)
        print('\n'.join(l for l in log.splitlines() if 'error' in l)[:2000])
    if failed:
        raise SystemExit(f'{name}: {len(failed)} of {len(jobs)} sources failed')
    lib = OUT / f'lib{name}.a'
    lib.unlink(missing_ok=True)
    subprocess.run([sys.executable, str(EMAR), 'rcs', str(lib), *[str(j[3]) for j in jobs]],
                   env=env, check=True)
    print(f'PASS {lib.name}: {len(jobs)} objects')
    return lib


def stage_win32_buffer_threshold():
    """The 2008 client's rggl.dll is the OGRE_PLATFORM_WIN32 build: OGRE_GL_MAP_BUFFER_THRESHOLD is 32 KB, so locks
    under 32 KB (per-caster shadow-volume index writes, ShadowCaster::generateShadowVolume) go through the scratch
    pool and glBufferSubData of the locked range. The Emscripten build takes the non-Win32 branch (0: always
    glMapBuffer), which gl4es emulates by re-uploading the whole buffer on every unmap. Header copy, value only."""
    src = OGRE_GL / 'include/OgreGLHardwareBufferManager.h'
    text = src.read_text(encoding='utf-8', errors='replace')
    text, n = re.subn(r'#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32(\r?\n#\s*define OGRE_GL_MAP_BUFFER_THRESHOLD \(1024 \* 32\))',
                      r'#if 1 // OGRE_PLATFORM_WIN32 configuration (rggl.dll)\1', text)
    if n != 1:
        raise SystemExit('OgreGLHardwareBufferManager.h threshold block changed; review Win32 staging')
    dest = OUT / 'ogre-gl-win32/OgreGLHardwareBufferManager.h'
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(text, encoding='utf-8')


if __name__ == '__main__':
    if not (GL4ES / 'src/CMakeLists.txt').is_file():
        raise SystemExit(f'Missing gl4es source at {GL4ES}')
    build('gl4es', EMCC, GL4ES_FLAGS, gl4es_sources())
    stage_win32_buffer_threshold()
    build('OgreGLVanilla', EMXX, OGRE_FLAGS, ogre_gl_sources())
    pfx = OGRE_PFX / 'src'
    build('OgreParticleFX', EMXX, OGRE_FLAGS + ['-I' + str(OGRE_PFX / 'include')],
          # OgreParticleFX.cpp is only the DLL entry point (extern "C" dllStartPlugin, same name as the GL plugin's);
          # the static build installs ParticleFXPlugin directly (BrowserOgreRenderer.cpp).
          sorted(p for p in pfx.glob('*.cpp') if p.name in makefile_names(pfx) and p.name != 'OgreParticleFX.cpp'))
