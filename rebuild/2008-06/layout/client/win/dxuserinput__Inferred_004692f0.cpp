// =============================================================================
// dxuserinput__Inferred_004692f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/dxuserinput__Inferred_004692f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_004692f0 (placeholder name for 004692f0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <G3D/Vector2.h>
#include "util/Name.h"

void sub_004692f0(const G3D::Vector2& input, G3D::Vector2& first, G3D::Vector2& second)
{
    const G3D::Vector2& zero = G3D::Vector2::zero();
    first.x = zero.x;
    first.y = zero.y;
    second.x = input.x + second.x;
    second.y = input.y + second.y;
}
