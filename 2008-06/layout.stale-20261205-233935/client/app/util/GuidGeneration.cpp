// =============================================================================
// GuidGeneration.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/GuidGeneration.cpp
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

#include "util/Guid.h"
#include <windows.h>
#include <objbase.h>

namespace RBX
{
__declspec(noinline) void makeGuidString(std::string& result)
{
    GUID guid;
    CoCreateGuid(&guid);
    wchar_t wide[64] = {0};
    StringFromGUID2(guid, wide, 64);
    char ansi[64];
    WideCharToMultiByte(0, 0, wide, 64, ansi, 64, 0, 0);
    result = ansi;
}
void Guid::generateGUID(std::string& result)
{
    makeGuidString(result);
    result = "RBX" + result;
    result.erase(40, 1);
    result.erase(27, 1);
    result.erase(22, 1);
    result.erase(17, 1);
    result.erase(12, 1);
    result.erase(3, 1);
}
}
