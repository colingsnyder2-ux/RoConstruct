// =============================================================================
// DxUserInput__Inferred_0046a100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DxUserInput__Inferred_0046a100.cpp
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

// INFERRED: sub_0046a100 (placeholder name for 0046a100 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include <G3D/Vector2.h>

// INFERRED: signature spelled as DxUserInput.h declares it (callers 00467f10..: input, output, last, size); the four cdecl stack
void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f); // 0046a010 (Inferred_0046a010.cpp)

void __cdecl sub_0046a100(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
    sub_0046a010(a, b, c, d, 6, 0.0f);
}
