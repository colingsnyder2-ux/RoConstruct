// =============================================================================
// AutoRecover_004711a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/AddrRange_00470000-00471fff.cpp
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

// INFERRED: callees are declared with the fn_ convention because no headers were visible.
extern "C" const std::string* fn_004709a0(void);   // G3D::GLCaps::renderer()
extern "C" char __fastcall fn_00470600(void* table, int unusedEdx, const std::string& key); // Table<string,int>::containsKey
extern "C" bool fn_005120b0(const std::string& s, const std::string& prefix); // G3D::beginsWith

// INFERRED: unknown globals: the extension table object and a result flag byte.
extern "C" char g_009336b0[];
extern "C" bool g_0096ee76;

extern "C" void fn_004711a0(void)
{
    const std::string& renderer = *fn_004709a0();

    bool result;
    if (fn_00470600((void*)g_009336b0, 0, std::string("GL_SGIS_generate_mipmap"))) {
        result = fn_005120b0(renderer, std::string("MOBILITY RADEON 90"))
              || fn_005120b0(renderer, std::string("MOBILITY RADEON 57"))
              || fn_005120b0(renderer, std::string("Intel 845G"))
              || fn_005120b0(renderer, std::string("Intel 854G"));
    } else {
        result = false;
    }
    g_0096ee76 = result;
}
