// =============================================================================
// AutoRecover_004729d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004729d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <windows.h>
#include <GL/gl.h>

// INFERRED: the G3D/GLCaps.h include path is not available, so only the two
// static members this function calls are declared here (no definitions emitted).
namespace G3D
{
class GLCaps {
public:
    static bool hasBug_mipmapGeneration();
    static bool hasBug_redBlueMipmapSwap();
};
}

#ifndef GL_EXTENSIONS
#define GL_EXTENSIONS 0x1F03
#endif

// INFERRED: static-cached "supports generate mipmap" check; the function is unnamed, so it uses the fn_ convention.
extern "C" bool fn_004729d0()
{
    static bool initialized = false;
    static bool value;

    if (!initialized) {
        initialized = true;
        std::string ext((const char*)glGetString(GL_EXTENSIONS));
        if (ext.find("GL_SGIS_generate_mipmap") == std::string::npos
            || G3D::GLCaps::hasBug_mipmapGeneration()
            || G3D::GLCaps::hasBug_redBlueMipmapSwap()) {
            value = false;
        } else {
            value = true;
        }
    }
    return value;
}
