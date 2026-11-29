// =============================================================================
// AutoRecover_00549030.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00549030.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace G3D
{
class RenderDevice {
public:
    void endIndexedPrimitives();
};
}

// INFERRED: global byte flag at 0x009738a1, name invented
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00549030(G3D::RenderDevice* device)
{
    if (g_flag_009738a1 == 0) {
        device->endIndexedPrimitives();
    }
}
