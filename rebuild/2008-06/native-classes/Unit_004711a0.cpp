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


    DECLARE_EXT(GL_ARB_fragment_shader);
    DECLARE_EXT(GL_ARB_vertex_shader);
    DECLARE_EXT(GL_EXT_framebuffer_object);
#undef DECLARE_EXT

// dedup: G3D::GLCaps::loadExtensions defined in G3DGLCaps.obj






































































































































































































































































































































// dedup: GLCaps::checkAllBugs defined in G3DGLCaps.obj
bool GLCaps::hasBug_glMultiTexCoord3fvARB() {
    alwaysAssertM(_initialized, "GLCaps has not been initialized.");
    return bug_glMultiTexCoord3fvARB;
}

// dedup: G3D::GLCaps::hasBug_normalMapTexGen defined in G3DGLCaps.obj





// dedup: G3D::GLCaps::hasBug_redBlueMipmapSwap defined in G3DGLCaps.obj





// dedup: G3D::GLCaps::hasBug_mipmapGeneration defined in G3DGLCaps.obj





// dedup: G3D::GLCaps::hasBug_slowVBO defined in G3DGLCaps.obj





// dedup: G3D::GLCaps::supports defined in G3DGLCaps.obj




// dedup: G3D::GLCaps::supports defined in G3DGLCaps.obj






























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
// dedup: G3D::GLCaps::checkBug_cubeMapBugs defined in G3DGLCaps.obj




















































































































































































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

