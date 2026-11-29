// =============================================================================
// LDrawParser__LDrawParser.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/LDrawParser__LDrawParser.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/LDrawParser.h"
#include "util/LDrawMapRoot.h"
#include <memory>

namespace RBX { namespace LDraw2Lua {
extern std::auto_ptr<LDraw2RobloxMapRoot> currentMap;
std::string resolveMapPath(const char*);
typedef char MapRootSize[sizeof(LDraw2RobloxMapRoot) == 0x7c ? 1 : -1];
typedef char ParserSize[sizeof(LDrawParser) == 0x20 ? 1 : -1];

LDrawParser::LDrawParser(const char* path) : fileName(path)
{
    if (!currentMap.get())
        currentMap.reset(new LDraw2RobloxMapRoot(resolveMapPath("fonts\\LDraw2RobloxMap.xml")));
}

LDrawParser::~LDrawParser() {}

} }
