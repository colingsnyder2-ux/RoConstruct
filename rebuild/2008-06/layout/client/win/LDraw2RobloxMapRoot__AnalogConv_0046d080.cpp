// =============================================================================
// LDraw2RobloxMapRoot__AnalogConv_0046d080.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/LDraw2RobloxMapRoot__AnalogConv_0046d080.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/LDrawMapRoot.h"
extern "C" int __stdcall g(int);
int RBX::LDraw2Lua::LDraw2RobloxMapRoot::mapColor(int a)
{
    RBX::LDraw2Lua::LDraw2RobloxMapRoot *p = (RBX::LDraw2Lua::LDraw2RobloxMapRoot *)g(a);
    if (p)
        return *(int *)((char *)p + 8);
    return 1;
}
