// native-flags: /O2 /GS- /EHsc /MD /I{headers}/../../../tools/libs/g3d-6.09/source/GLG3Dcpp /I{headers}/../../../tools/libs/g3d-6.09/source /I{headers}/../../../tools/rbxgs/Client/App
// server-exact (byte-verified) unit copy of tools/libs/g3d-6.09/source/GLG3Dcpp/roc_line_c1ec18302c3703eb.cpp for 004711a0
#line 1 ".\\glg3dcpp\\GLCaps.cpp"
/**
  @file GLCaps.cpp

  @maintainer Morgan McGuire, matrix@graphics3d.com
  @created 2004-03-28
  @edited  2006-05-10
*/

#include "G3D/TextOutput.h"
#include "GLG3D/GLCaps.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/glcalls.h"
#include "GLG3D/TextureFormat.h"
#include "GLG3D/getOpenGLState.h"
#include "GLG3D/RenderDevice.h"
#include "G3D/NetworkDevice.h"
#include "G3D/Log.h"

#include <sstream>

namespace G3D {

// Global init flags for GLCaps.  Because this is an integer constant (equal to zero),
// we can safely assume that it will be initialized before this translation unit is
// entered.
bool GLCaps::_loadedExtensions = false;
bool GLCaps::_initialized = false;
bool GLCaps::_checkedForBugs = false;

int GLCaps::_numTextureCoords = 0;
int GLCaps::_numTextures = 0;
int GLCaps::_numTextureUnits = 0;

bool GLCaps::bug_glMultiTexCoord3fvARB = false;
bool GLCaps::bug_normalMapTexGen = false;
bool GLCaps::bug_redBlueMipmapSwap = false;
bool GLCaps::bug_mipmapGeneration = false;
bool GLCaps::bug_slowVBO = false;

/**
 Dummy function to which unloaded extensions can be set.
 */
static void __stdcall glIgnore(GLenum e) {
    (void)e;
}

/** Cache of values supplied to supportsTextureFormat.
    Works on pointers since there is no way for users
    to construct their own TextureFormats.
 */
static Table<const TextureFormat*, bool>      _supportedTextureFormat;

Set<std::string> GLCaps::extensionSet;


// dedup: GLCaps::computeVendor defined in G3DGLCaps.obj
#ifdef G3D_WIN32
/**
 Used by the Windows version of getDriverVersion().
 @cite Based on code by Ted Peck tpeck@roundwave.com http://www.codeproject.com/dll/ShowVer.asp
 */
struct VS_VERSIONINFO { 
    WORD                wLength; 
    WORD                wValueLength; 
    WORD                wType; 
    WCHAR               szKey[1]; 
    WORD                Padding1[1]; 
    VS_FIXEDFILEINFO    Value; 
    WORD                Padding2[1]; 
    WORD                Children[1]; 
};
#endif

// dedup: GLCaps::init defined in G3DGLCaps.obj
// We're going to need exactly the same code for each of 
// several extensions.
#define DECLARE_EXT(extname)    bool GLCaps::_supports_##extname = false; 
    DECLARE_EXT(GL_ARB_texture_non_power_of_two);
    DECLARE_EXT(GL_EXT_texture_rectangle);
    DECLARE_EXT(GL_ARB_vertex_program);
    DECLARE_EXT(GL_NV_vertex_program2);
    DECLARE_EXT(GL_ARB_vertex_buffer_object);
    DECLARE_EXT(GL_ARB_fragment_program);
    DECLARE_EXT(GL_ARB_multitexture);
    DECLARE_EXT(GL_EXT_texture_edge_clamp);
    DECLARE_EXT(GL_ARB_texture_border_clamp);
    DECLARE_EXT(GL_EXT_texture_3D);
    DECLARE_EXT(GL_EXT_stencil_wrap);
    DECLARE_EXT(GL_EXT_stencil_two_side);
    DECLARE_EXT(GL_ATI_separate_stencil);    
    DECLARE_EXT(GL_EXT_texture_compression_s3tc);
    DECLARE_EXT(GL_EXT_texture_cube_map);
    DECLARE_EXT(GL_ARB_shadow);
    DECLARE_EXT(GL_ARB_shader_objects);
    DECLARE_EXT(GL_ARB_shading_language_100);
    DECLARE_EXT(GL_ARB_fragment_shader);
    DECLARE_EXT(GL_ARB_vertex_shader);
    DECLARE_EXT(GL_EXT_framebuffer_object);
#undef DECLARE_EXT

void GLCaps::loadExtensions(Log* debugLog) {

    debugAssert(glGetString(GL_VENDOR) != NULL);

    if (_loadedExtensions) {
        return;
    } else {
        _loadedExtensions = true;
    }

    alwaysAssertM(! _initialized, "Internal error.");

    // Require an OpenGL context to continue
    alwaysAssertM(glGetCurrentContext(), "Unable to load OpenGL extensions without a current context.");

    // Initialize statically cached strings
	vendor();
    renderer();
    glVersion();
    driverVersion();

    #define LOAD_EXTENSION(name) \
        *((void**)&name) = glGetProcAddress(#name);

    // Don't load the multitexture extensions when they are
    // statically linked
    #ifndef G3D_GL_ARB_multitexture_static
        LOAD_EXTENSION(glMultiTexCoord2fARB);
        LOAD_EXTENSION(glMultiTexCoord1fARB);
        LOAD_EXTENSION(glMultiTexCoord2fvARB);
        LOAD_EXTENSION(glMultiTexCoord3fvARB);
        LOAD_EXTENSION(glMultiTexCoord4fvARB);
        LOAD_EXTENSION(glMultiTexCoord1dARB);
        LOAD_EXTENSION(glMultiTexCoord2dvARB);
        LOAD_EXTENSION(glMultiTexCoord3dvARB);
        LOAD_EXTENSION(glMultiTexCoord4dvARB);
        LOAD_EXTENSION(glActiveTextureARB);
        LOAD_EXTENSION(glClientActiveTextureARB);
    #endif

    LOAD_EXTENSION(glBlendEquationEXT);

    #ifdef G3D_WIN32
        LOAD_EXTENSION(wglSwapIntervalEXT);
        LOAD_EXTENSION(wglChoosePixelFormatARB);
        LOAD_EXTENSION(wglAllocateMemoryNV);
        LOAD_EXTENSION(wglFreeMemoryNV);
    #endif
    LOAD_EXTENSION(glVertexArrayRangeNV);
    LOAD_EXTENSION(glCompressedTexImage2DARB);
    LOAD_EXTENSION(glGetCompressedTexImageARB);
    LOAD_EXTENSION(glGenFencesNV);
    LOAD_EXTENSION(glDeleteFencesNV);
    LOAD_EXTENSION(glSetFenceNV);
    LOAD_EXTENSION(glFlushVertexArrayRangeNV);
    LOAD_EXTENSION(glFinishFenceNV);
    LOAD_EXTENSION(glGenProgramsARB);
    LOAD_EXTENSION(glBindProgramARB);
    LOAD_EXTENSION(glDeleteProgramsARB);
    LOAD_EXTENSION(glProgramStringARB);
    LOAD_EXTENSION(glProgramEnvParameter4fARB);
    LOAD_EXTENSION(glProgramLocalParameter4fARB);
    LOAD_EXTENSION(glProgramLocalParameter4fvARB);
    LOAD_EXTENSION(glProgramEnvParameter4dvARB);
    LOAD_EXTENSION(glProgramLocalParameter4dvARB);
    LOAD_EXTENSION(glVertexAttribPointerARB);
    LOAD_EXTENSION(glEnableVertexAttribArrayARB);
    LOAD_EXTENSION(glDisableVertexAttribArrayARB);
    LOAD_EXTENSION(glPointParameterfARB);
    LOAD_EXTENSION(glPointParameterfvARB);
    LOAD_EXTENSION(glMultiDrawArraysEXT);
    LOAD_EXTENSION(glMultiDrawElementsEXT);
    LOAD_EXTENSION(glCombinerParameterfvNV);
    LOAD_EXTENSION(glCombinerParameterfNV);
    LOAD_EXTENSION(glCombinerParameterivNV);
    LOAD_EXTENSION(glCombinerParameteriNV);
    LOAD_EXTENSION(glCombinerInputNV);
    LOAD_EXTENSION(glCombinerOutputNV);
    LOAD_EXTENSION(glFinalCombinerInputNV);
    LOAD_EXTENSION(glGetCombinerInputParameterfvNV);
    LOAD_EXTENSION(glGetCombinerInputParameterivNV);
    LOAD_EXTENSION(glGetCombinerOutputParameterfvNV);
    LOAD_EXTENSION(glGetCombinerOutputParameterivNV);
    LOAD_EXTENSION(glGetFinalCombinerInputParameterfvNV);
    LOAD_EXTENSION(glGetFinalCombinerInputParameterivNV);
    LOAD_EXTENSION(glCombinerStageParameterfvNV);
    LOAD_EXTENSION(glGetCombinerStageParameterfvNV);
    LOAD_EXTENSION(glGenProgramsNV);
    LOAD_EXTENSION(glDeleteProgramsNV);
    LOAD_EXTENSION(glBindProgramNV);
    LOAD_EXTENSION(glLoadProgramNV);
    LOAD_EXTENSION(glTrackMatrixNV);
    LOAD_EXTENSION(glProgramParameter4fvNV);
    LOAD_EXTENSION(glActiveStencilFaceEXT);
    LOAD_EXTENSION(glGetProgramParameterfvNV);
    LOAD_EXTENSION(glGetProgramParameterdvNV);
    LOAD_EXTENSION(glBindBufferARB);
    LOAD_EXTENSION(glDeleteBuffersARB);
    LOAD_EXTENSION(glGenBuffersARB);
    LOAD_EXTENSION(glIsBufferARB);
    LOAD_EXTENSION(glBufferDataARB);
    LOAD_EXTENSION(glBufferSubDataARB);
    LOAD_EXTENSION(glGetBufferSubDataARB);
    LOAD_EXTENSION(glMapBufferARB);
    LOAD_EXTENSION(glUnmapBufferARB);
    LOAD_EXTENSION(glGetBufferParameterivARB);
    LOAD_EXTENSION(glGetBufferPointervARB);
    LOAD_EXTENSION(glDrawRangeElements);

    LOAD_EXTENSION(glDeleteObjectARB);
    LOAD_EXTENSION(glGetHandleARB);
    LOAD_EXTENSION(glDetachObjectARB);
    LOAD_EXTENSION(glCreateShaderObjectARB);
    LOAD_EXTENSION(glShaderSourceARB);
    LOAD_EXTENSION(glCompileShaderARB);
    LOAD_EXTENSION(glCreateProgramObjectARB);
    LOAD_EXTENSION(glAttachObjectARB);
    LOAD_EXTENSION(glLinkProgramARB);
    LOAD_EXTENSION(glUseProgramObjectARB);
    LOAD_EXTENSION(glValidateProgramARB);
    LOAD_EXTENSION(glUniform1fvARB);
    LOAD_EXTENSION(glUniform2fvARB);
    LOAD_EXTENSION(glUniform3fvARB);
    LOAD_EXTENSION(glUniform4fvARB);
    LOAD_EXTENSION(glUniform1iARB);
    LOAD_EXTENSION(glUniform2iARB);
    LOAD_EXTENSION(glUniform3iARB);
    LOAD_EXTENSION(glUniform4iARB);
    LOAD_EXTENSION(glUniformMatrix2fvARB);
    LOAD_EXTENSION(glUniformMatrix3fvARB);
    LOAD_EXTENSION(glUniformMatrix4fvARB);
    LOAD_EXTENSION(glGetInfoLogARB);
    LOAD_EXTENSION(glGetUniformLocationARB);
    LOAD_EXTENSION(glGetAttribLocationARB);
    LOAD_EXTENSION(glGetObjectParameterivARB);
    LOAD_EXTENSION(glGetActiveUniformARB);

    LOAD_EXTENSION(glGenFragmentShadersATI);
    LOAD_EXTENSION(glDeleteFragmentShaderATI);
    LOAD_EXTENSION(glBindFragmentShaderATI);
    LOAD_EXTENSION(glBeginFragmentShaderATI);
    LOAD_EXTENSION(glEndFragmentShaderATI);
    LOAD_EXTENSION(glPassTexCoordATI);
    LOAD_EXTENSION(glSampleMapATI);
    LOAD_EXTENSION(glSetFragmentShaderConstantATI);
    LOAD_EXTENSION(glColorFragmentOp1ATI);
    LOAD_EXTENSION(glColorFragmentOp2ATI);
    LOAD_EXTENSION(glColorFragmentOp3ATI);
    LOAD_EXTENSION(glAlphaFragmentOp1ATI);
    LOAD_EXTENSION(glAlphaFragmentOp2ATI);
    LOAD_EXTENSION(glAlphaFragmentOp3ATI);

    LOAD_EXTENSION(glDrawBuffersARB);
    
    LOAD_EXTENSION(glTexImage3DEXT);

    LOAD_EXTENSION(glStencilFuncSeparateATI);
    LOAD_EXTENSION(glStencilOpSeparateATI);

    #ifdef G3D_WIN32
        
        LOAD_EXTENSION(wglEnableGenlockI3D);
        LOAD_EXTENSION(wglCreatePbufferEXT);
        LOAD_EXTENSION(wglDestroyPbufferEXT);
        
    #elif defined(G3D_LINUX)

        LOAD_EXTENSION(glXJoinSwapGroupNV);
        LOAD_EXTENSION(glXBindSwapBarrierNV);
        LOAD_EXTENSION(glXQuerySwapGroupNV);
        LOAD_EXTENSION(glXQueryMaxSwapGroupsNV);
        LOAD_EXTENSION(glXQueryFrameCountNV);
        LOAD_EXTENSION(glXResetFrameCountNV);

        LOAD_EXTENSION(glXCreateGLXPbufferSGIX);
        LOAD_EXTENSION(glXDestroyGLXPbufferSGIX);
        LOAD_EXTENSION(glXQueryGLXPbufferSGIX);
        LOAD_EXTENSION(glXChooseFBConfigSGIX);
        LOAD_EXTENSION(glXCreateContextWithConfigSGIX);
    #endif

    // Frame buffer object
    LOAD_EXTENSION(glIsRenderBufferEXT);
    LOAD_EXTENSION(glBindRenderbufferEXT);
    LOAD_EXTENSION(glDeleteRenderbuffersEXT);
    LOAD_EXTENSION(glGenRenderbuffersEXT);
    LOAD_EXTENSION(glRenderbufferStorageEXT);
    LOAD_EXTENSION(glGetRenderbufferParameterivEXT);
    LOAD_EXTENSION(glIsFramebufferEXT);
    LOAD_EXTENSION(glBindFramebufferEXT);
    LOAD_EXTENSION(glDeleteFramebuffersEXT);
    LOAD_EXTENSION(glGenFramebuffersEXT);
    LOAD_EXTENSION(glCheckFramebufferStatusEXT);
    LOAD_EXTENSION(glFramebufferTexture1DEXT);
    LOAD_EXTENSION(glFramebufferTexture2DEXT);
    LOAD_EXTENSION(glFramebufferTexture3DEXT);
    LOAD_EXTENSION(glFramebufferRenderbufferEXT);
    LOAD_EXTENSION(glGetFramebufferAttachmentParameterivEXT);
    LOAD_EXTENSION(glGenerateMipmapEXT);

    // Occlusion query
    LOAD_EXTENSION(glBeginQueryARB);
    LOAD_EXTENSION(glDeleteQueriesARB);
    LOAD_EXTENSION(glEndQueryARB);
    LOAD_EXTENSION(glGenQueriesARB);
    LOAD_EXTENSION(glGetQueryivARB);
    LOAD_EXTENSION(glGetQueryObjectivARB);
    LOAD_EXTENSION(glGetQueryObjectuivARB);
    LOAD_EXTENSION(glIsQueryARB);

    // Depth bounds
    LOAD_EXTENSION(glDepthBoundsEXT);

    #undef LOAD_EXTENSION

    std::istringstream extensions;
	std::string extStringCopy = (char*)glGetString(GL_EXTENSIONS);
    extensions.str(extStringCopy.c_str());
    {
        // Parse the extensions into the supported set
        std::string s;
        while (extensions >> s) {
	        extensionSet.insert(s);
        }

        // We're going to need exactly the same code for each of 
        // several extensions.
        #define DECLARE_EXT(extname) _supports_##extname = supports(#extname)
            DECLARE_EXT(GL_ARB_texture_non_power_of_two);
            DECLARE_EXT(GL_EXT_texture_rectangle);
            DECLARE_EXT(GL_ARB_vertex_program);
            DECLARE_EXT(GL_NV_vertex_program2);
            DECLARE_EXT(GL_ARB_vertex_buffer_object);
            DECLARE_EXT(GL_EXT_texture_edge_clamp);
            DECLARE_EXT(GL_ARB_texture_border_clamp);
            DECLARE_EXT(GL_EXT_texture_3D);
            DECLARE_EXT(GL_ARB_fragment_program);
            DECLARE_EXT(GL_ARB_multitexture);
            DECLARE_EXT(GL_EXT_stencil_wrap);
            DECLARE_EXT(GL_EXT_stencil_two_side);
            DECLARE_EXT(GL_ATI_separate_stencil);            
            DECLARE_EXT(GL_EXT_texture_compression_s3tc);
            DECLARE_EXT(GL_EXT_texture_cube_map);
            DECLARE_EXT(GL_ARB_shadow);
            DECLARE_EXT(GL_ARB_shader_objects);
            DECLARE_EXT(GL_ARB_shading_language_100);
            DECLARE_EXT(GL_ARB_fragment_shader);
            DECLARE_EXT(GL_ARB_vertex_shader);
            DECLARE_EXT(GL_EXT_framebuffer_object);
        #undef DECLARE_EXT

        // Verify that multitexture loaded correctly
        if (supports_GL_ARB_multitexture() &&
            ((glActiveTextureARB == NULL) ||
            (glMultiTexCoord4fvARB == NULL))) {
            _supports_GL_ARB_multitexture = false;
            #ifdef G3D_WIN32
                *((void**)&glActiveTextureARB) = (void*)glIgnore;
            #endif
        }

        _supports_GL_EXT_texture_rectangle = 
            _supports_GL_EXT_texture_rectangle ||
            supports("GL_NV_texture_rectangle");


        // GL_ARB_texture_cube_map doesn't work on Radeon Mobility
        // GL Renderer:    MOBILITY RADEON 9000 DDR x86/SSE2
        // GL Version:     1.3.4204 WinXP Release
        // Driver version: 6.14.10.6430

		// GL Vendor:      ATI Technologies Inc.
		// GL Renderer:    MOBILITY RADEON 7500 DDR x86/SSE2
		// GL Version:     1.3.3842 WinXP Release
		// Driver version: 6.14.10.6371

		if (beginsWith(renderer(), "MOBILITY RADEON") &&
			beginsWith(driverVersion(), "6.14.10.6")) {
            Log::common()->printf("WARNING: This ATI Radeon Mobility card has a known bug with cube maps.\n"
                "   Put cube map texture coordinates in the normals and use ARB_NORMAL_MAP to work around.\n\n");
        }
    }

    // Don't use more texture units than allowed at compile time.
    if (GLCaps::supports_GL_ARB_multitexture()) {
        _numTextureUnits = iMin(G3D_MAX_TEXTURE_UNITS, 
                                glGetInteger(GL_MAX_TEXTURE_UNITS_ARB));
    } else {
        _numTextureUnits = 1;
    }

    // NVIDIA cards with GL_NV_fragment_program have different 
    // numbers of texture coords, units, and textures
    if (GLCaps::supports("GL_NV_fragment_program")) {
        glGetIntegerv(GL_MAX_TEXTURE_COORDS_NV, &_numTextureCoords);
        _numTextureCoords = iClamp(_numTextureCoords,
                                   _numTextureUnits,
                                   G3D_MAX_TEXTURE_UNITS);

        glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS_NV, &_numTextures);
        _numTextures = iClamp(_numTextures,
                              _numTextureUnits, 
                              G3D_MAX_TEXTURE_UNITS);
    } else {
        _numTextureCoords = _numTextureUnits;
        _numTextures      = _numTextureUnits;
    }

    if (! GLCaps::supports_GL_ARB_multitexture()) {
        // No multitexture
        if (debugLog) {
            debugLog->println("No GL_ARB_multitexture support: "
                              "forcing number of texture units "
                              "to no more than 1");
        }
        _numTextureCoords = iMax(1, _numTextureCoords);
        _numTextures      = iMax(1, _numTextures);
        _numTextureUnits  = iMax(1, _numTextureUnits);
    }
    debugAssertGLOk();

    checkAllBugs();

    _initialized = true;
}


// dedup: GLCaps::checkAllBugs defined in G3DGLCaps.obj
bool GLCaps::hasBug_glMultiTexCoord3fvARB() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_glMultiTexCoord3fvARB;
}

bool GLCaps::hasBug_normalMapTexGen() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_normalMapTexGen;
}


bool GLCaps::hasBug_redBlueMipmapSwap() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_redBlueMipmapSwap;
}


bool GLCaps::hasBug_mipmapGeneration() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_mipmapGeneration;
}


bool GLCaps::hasBug_slowVBO() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_slowVBO;
}


bool GLCaps::supports(const std::string& extension) {
    return extensionSet.contains(extension);
}


bool GLCaps::supports(const TextureFormat* fmt) {

    // First, check if we've already tested this format
    if (! _supportedTextureFormat.containsKey(fmt)) {
        uint8 bytes[8 * 8 * 4];

        glPushAttrib(GL_TEXTURE_BIT);

            // See if we can create a texture in this format
            unsigned int id;
            glGenTextures(1, &id);
            glBindTexture(GL_TEXTURE_2D, id);

            // Clear the old error flag
            glGetError();
            // 2D texture, level of detail 0 (normal), internal format, x size from image, y size from image, 
            // border 0 (normal), rgb color data, unsigned byte data, and finally the data itself.
            glTexImage2D(GL_TEXTURE_2D, 0, fmt->OpenGLFormat, 8, 8, 0, fmt->OpenGLBaseFormat, GL_UNSIGNED_BYTE, bytes);

            bool success = (glGetError() == GL_NO_ERROR);
            _supportedTextureFormat.set(fmt, success);

            glDeleteTextures(1, &id);
        // Restore old texture state
        glPopAttrib();
    }

    return _supportedTextureFormat[fmt];
}


const std::string& GLCaps::glVersion() {
    alwaysAssertM(_loadedExtensions, "Cannot call GLCaps::glVersion before GLCaps::init().");
    static std::string _glVersion = (char*)glGetString(GL_VERSION);
    return _glVersion;
}


const std::string& GLCaps::driverVersion() {
    alwaysAssertM(_loadedExtensions, "Cannot call GLCaps::driverVersion before GLCaps::init().");
    static std::string _driverVersion = getDriverVersion().c_str();
	return _driverVersion;
}


const std::string& GLCaps::vendor() {
    alwaysAssertM(_loadedExtensions, "Cannot call GLCaps::vendor before GLCaps::init().");
    static std::string _driverVendor = (char*)glGetString(GL_VENDOR);
	return _driverVendor;
}


const std::string& GLCaps::renderer() {
    alwaysAssertM(_loadedExtensions, "Cannot call GLCaps::renderer before GLCaps::init().");
    static std::string _glRenderer = (char*)glGetString(GL_RENDERER);
	return _glRenderer;
}

 
// dedup: GLCaps::supports_two_sided_stencil defined in G3DGLCaps.obj
void GLCaps::checkBug_cubeMapBugs() {
    bool hasCubeMap = strstr((char*)glGetString(GL_EXTENSIONS), "GL_EXT_texture_cube_map") != NULL;

    if (! hasCubeMap) {
        bug_glMultiTexCoord3fvARB = false;
        bug_normalMapTexGen = false;
        // No cube map == no bug.
        return;
    }

    // Save current GL state
    unsigned int id;
    glGenTextures(1, &id);
    glPushAttrib(GL_ALL_ATTRIB_BITS);

        glDrawBuffer(GL_BACK);
        glReadBuffer(GL_BACK);
        glClearColor(0,1,1,1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glDisable(GL_DEPTH_TEST);

        GLenum target[] = {
            GL_TEXTURE_CUBE_MAP_POSITIVE_X_ARB,
            GL_TEXTURE_CUBE_MAP_NEGATIVE_X_ARB,
            GL_TEXTURE_CUBE_MAP_POSITIVE_Y_ARB,
            GL_TEXTURE_CUBE_MAP_NEGATIVE_Y_ARB,
            GL_TEXTURE_CUBE_MAP_POSITIVE_Z_ARB,
            GL_TEXTURE_CUBE_MAP_NEGATIVE_Z_ARB};


        // Face colors
        unsigned char color[6];

        // Create a cube map
        glActiveTextureARB(GL_TEXTURE0_ARB);
        glBindTexture(GL_TEXTURE_CUBE_MAP_ARB, id);
        glEnable(GL_TEXTURE_CUBE_MAP_ARB);
    
        {

            const int N = 16;
            unsigned int image[N * N];
            for (int f = 0; f < 6; ++f) {

                color[f] = f * 40;

                // Fill each face with a different color
                memset(image, color[f], N * N * sizeof(unsigned int));

                // 2D texture, level of detail 0 (normal), internal format, x size from image, y size from image, 
                // border 0 (normal), rgb color data, unsigned byte data, and finally the data itself.
                glTexImage2D(target[f], 0, GL_RGBA, N, N, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
                debugAssertGLOk();
            }

            glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_MAG_FILTER, GL_NEAREST); 
            glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_WRAP_S, GL_CLAMP);
            glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_WRAP_T, GL_CLAMP);
            glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_WRAP_R, GL_CLAMP);
        }
    

        // Set orthogonal projection
        float viewport[4];
        glGetFloatv(GL_VIEWPORT, viewport);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(viewport[0], viewport[0] + viewport[2], viewport[1] + viewport[3], viewport[1], -1, 10);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glActiveTextureARB(GL_TEXTURE0_ARB + 0);
        glMatrixMode(GL_TEXTURE);
        glLoadIdentity();

        glDisable(GL_TEXTURE_GEN_S);
        glDisable(GL_TEXTURE_GEN_T);
        glDisable(GL_TEXTURE_GEN_R);

        // Render one sample from each cube map face
        glDisable(GL_LIGHTING);
        glDisable(GL_CULL_FACE);
        glColor3f(1, 1, 1);

        static const float corner[] = {
            1.000000, -1.000000, 1.000000,
            1.000000, -1.000000, -1.000000,
            1.000000, 1.000000, -1.000000,
            1.000000, 1.000000, 1.000000,

            -1.000000, 1.000000, 1.000000,
            -1.000000, 1.000000, -1.000000,
            -1.000000, -1.000000, -1.000000,
            -1.000000, -1.000000, 1.000000,

            1.000000, 1.000000, 1.000000,
            1.000000, 1.000000, -1.000000,
            -1.000000, 1.000000, -1.000000,
            -1.000000, 1.000000, 1.000000,

            1.000000, -1.000000, 1.000000,
            -1.000000, -1.000000, 1.000000,
            -1.000000, -1.000000, -1.000000,
            1.000000, -1.000000, -1.000000,

            -1.000000, -1.000000, 1.000000,
            1.000000, -1.000000, 1.000000,
            1.000000, 1.000000, 1.000000,
            -1.000000, 1.000000, 1.000000,

            -1.000000, 1.000000, -1.000000,
            1.000000, 1.000000, -1.000000,
            1.000000, -1.000000, -1.000000,
            -1.000000, -1.000000, -1.000000};

        for (int i = 0; i < 2; ++i) {
            // First time through, use multitex coord
            if (i == 1) {
                // Second time through, use normal map generation
                glActiveTextureARB(GL_TEXTURE0_ARB + 0);
                glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
                glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
                glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
                glEnable(GL_TEXTURE_GEN_S);
                glEnable(GL_TEXTURE_GEN_T);
                glEnable(GL_TEXTURE_GEN_R);
            }

            glBegin(GL_QUADS);

                for (int f = 0; f < 6; ++f) {
                    const float s = 10.0f;

                    glMultiTexCoord3fvARB(GL_TEXTURE0_ARB, corner + 12 * f + 0);
                    glNormal3fv(corner + 12 * f + 0);
                    glVertex4f(f * s, 0, -1, 1);

                    glMultiTexCoord3fvARB(GL_TEXTURE0_ARB, corner + 12 * f + 3);
                    glNormal3fv(corner + 12 * f + 3);
                    glVertex4f(f * s, s, -1, 1);

                    glMultiTexCoord3fvARB(GL_TEXTURE0_ARB, corner + 12 * f + 6);
                    glNormal3fv(corner + 12 * f + 6);
                    glVertex4f((f + 1) * s, s, -1, 1);

                    glMultiTexCoord3fvARB(GL_TEXTURE0_ARB, corner + 12 * f + 9);
                    glNormal3fv(corner + 12 * f + 9);
                    glVertex4f((f + 1) * s, 0, -1, 1);
                }
            glEnd();

            // Read back results
            unsigned int readback[60];
            glReadPixels(0, (int)(viewport[3] - 5), 60, 1, GL_RGBA, GL_UNSIGNED_BYTE, readback);

            // Test result for errors
            bool texbug = false;
            for (int f = 0; f < 6; ++f) {
                if ((readback[f * 10 + 5] & 0xFF) != color[f]) {
                    texbug = true;
                    break;
                }
            }

            if (i == 0) {
                bug_glMultiTexCoord3fvARB = texbug;
            } else {
                bug_normalMapTexGen = texbug;
            }
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

    glPopAttrib();

    glDeleteTextures(1, &id);
}


#if 0
/** Called from hasBug_slowVBO */
static void configureCameraAndLights() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float w = 0.8, h = 0.6;
    glFrustum(-w/2, w/2, -h/2, h/2, 0.5, 100);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glShadeModel(GL_SMOOTH);

    glCullFace(GL_BACK);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    {
        float pos[4] = {-1.0, 1.0, 1.0, 0.0};
        glLightfv(GL_LIGHT0, GL_POSITION, pos);

        float col[4] = {1.0, 1.0, 1.0, 1.0};
        glLightfv(GL_LIGHT0, GL_DIFFUSE, col);

    }

    glEnable(GL_LIGHT1);
    {
        float pos[4] = {1.0, -1.0, 1.0, 0.0};
        glLightfv(GL_LIGHT1, GL_POSITION, pos);

        float col[4] = {0.4, 0.1, 0.1, 1.0};
        glLightfv(GL_LIGHT1, GL_DIFFUSE, col);
    }

    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    {
        float amb[4] = {0.5, 0.5, 0.5, 1.0};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);
    }

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);
}
#endif


// dedup: GLCaps::checkBug_mipmapGeneration defined in G3DGLCaps.obj
// dedup: GLCaps::checkBug_slowVBO defined in G3DGLCaps.obj
void describeSystem(
    class RenderDevice*  rd, 
    class NetworkDevice* nd, 
    TextOutput& t) {

	System::describeSystem(t);
	rd->describeSystem(t);
	nd->describeSystem(t);
}


void describeSystem(
    class RenderDevice*  rd, 
    class NetworkDevice* nd, 
    std::string&        s) {
    
    TextOutput t;
    describeSystem(rd, nd, t);
    t.commitString(s);
}

}

