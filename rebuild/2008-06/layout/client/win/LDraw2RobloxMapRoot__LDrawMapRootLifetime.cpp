// =============================================================================
// LDraw2RobloxMapRoot__LDrawMapRootLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/LDraw2RobloxMapRoot__LDrawMapRootLifetime.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/LDrawMapRoot.h"

namespace RBX { namespace LDraw2Lua {
LDraw2RobloxMapRoot::~LDraw2RobloxMapRoot()
{
    std::map<int, LDraw2RobloxColorMap*>::iterator color;
    for (color = colors.begin(); color != colors.end(); ++color) delete color->second;
    std::map<std::string, LDraw2RobloxPartMap*>::iterator part;
    for (part = parts.begin(); part != parts.end(); ++part) delete part->second;
}
} }

template class std::map<int,RBX::LDraw2Lua::LDraw2RobloxColorMap *,std::less<int>,std::allocator<std::pair<int const ,RBX::LDraw2Lua::LDraw2RobloxColorMap *> > >;
