// =============================================================================
// Vector3__DonorCtx_004d6f80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__DonorCtx_004d6f80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <G3D/Vector3.h>

struct CSHA1 {
    char padding[0x270];
    float x, y, z;
    G3D::Vector3 getVector() const;
};

G3D::Vector3 CSHA1::getVector() const
{
    G3D::Vector3 result;
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}
