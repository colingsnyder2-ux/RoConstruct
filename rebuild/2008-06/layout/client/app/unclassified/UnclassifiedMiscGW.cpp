// =============================================================================
// AutoRecover_00549030.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00549030.cpp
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
