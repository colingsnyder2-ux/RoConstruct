// =============================================================================
// AutoRecover_0067d3d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067d3d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <vector>

namespace RBX { namespace LDraw2Lua { class LDrawItem; } }

// INFERRED: no class header was provided, so Resource is declared locally.
// The vector<LDrawItem*> sits at +0xd8 (its end pointer at +0xe8), and the
// disassembly is a checked-iterator erase(begin(), end()), i.e. clear().
class Resource {
public:
    void release();
private:
    char pad[0xd8];
    std::vector<RBX::LDraw2Lua::LDrawItem*> drawItems;
};

void Resource::release()
{
    drawItems.erase(drawItems.begin(), drawItems.end());
}
