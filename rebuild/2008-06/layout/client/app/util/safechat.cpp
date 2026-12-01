// =============================================================================
// Inferred_00657c40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Inferred_00657c40.cpp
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

// INFERRED: sub_00657c40 (placeholder name for 00657c40 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

namespace RBX
{
namespace LDraw2Lua
{
std::string resolveMapPath(const char* path);
}

static __declspec(noinline) std::string sub_00657c40()
{
    return LDraw2Lua::resolveMapPath("Fonts\\safechat.xml");
}

void use(const char* path);

void loadSafeChat()
{
    std::string path = sub_00657c40();
    use(path.c_str());
}
}
