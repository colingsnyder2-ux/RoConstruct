// =============================================================================
// G3DColor4uint8Lerp2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/G3DColor4uint8Lerp2008.cpp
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

// INFERRED: name, free-function form and the (a * t) + (b * (1 - t)) arithmetic come from the disassembly only; no
#include "G3D/platform.h"
#include "G3D/Color4uint8.h"

namespace G3D
{

Color4uint8 lerp(Color4uint8 a, Color4uint8 b, float t) {
    float s = 1.0f - t;
    return Color4uint8(
        (uint8)((int)(a.r * t) + b.r * s),
        (uint8)((int)(a.g * t) + b.g * s),
        (uint8)((int)(a.b * t) + b.b * s),
        (uint8)((int)(a.a * t) + b.a * s));
}

}
