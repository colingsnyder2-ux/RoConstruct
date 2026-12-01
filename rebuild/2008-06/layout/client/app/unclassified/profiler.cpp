// =============================================================================
// AutoRecover_005011d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005011d0.cpp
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

// INFERRED: byte flags and float constants identified by address.
extern "C" unsigned char g_0096ee88;
extern "C" unsigned char g_0096ee89;
extern "C" unsigned char g_0096ee8a;
extern "C" unsigned char g_0096ee8b;
extern "C" const float g_0081c434;
extern "C" const float g_00827298;
extern "C" const float g_00827278;

// INFERRED: callee receives a reference to a temporary string and returns bool.
extern "C" bool __cdecl fn_00471060(const std::string&);

namespace RBX { namespace Render {

float __cdecl getShaderModel()
{
    if ((g_0096ee8a && g_0096ee8b) || (g_0096ee88 && g_0096ee89))
        return g_0081c434;

    if (fn_00471060("GL_ATI_fragment_shader") ||
        fn_00471060("GL_NV_fragement_program"))
        return g_0081c434;

    if (fn_00471060("GL_ATI_texture_env_combine3") ||
        fn_00471060("GL_NV_texture_shader3"))
        return g_00827298;

    if (fn_00471060("GL_NV_register_combiners"))
        return g_00827278;

    return 1.0f;
}

} }
