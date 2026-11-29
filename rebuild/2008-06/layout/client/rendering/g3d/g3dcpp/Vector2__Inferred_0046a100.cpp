// =============================================================================
// Vector2__Inferred_0046a100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector2__Inferred_0046a100.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_0046a100 (placeholder name for 0046a100 from the identity tier): forwards to sub_0046a010 with count 6 and 0.0f; body byte-proved
#include "G3D/Vector2.h"
#include "util/Rect.h"

// INFERRED: argument roles from the disassembly (a1 delta, a2 accumulated overshoot, a3 position, a4 window size).
void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f)
{
	G3D::Vector2 half = d * 0.5f;
	RBX::Rect bounds = RBX::Rect(-half, half).inset(n);

	G3D::Vector2 position = c;
	bounds.unionWith(RBX::Rect(position, position));

	G3D::Vector2 moved = a + position;
	G3D::Vector2 clamped = moved.clamp(bounds.low, bounds.high);

	G3D::Vector2 overshoot = moved - clamped;
	c = clamped + overshoot * f;
	b += overshoot;
}

void sub_0046a100(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	sub_0046a010(a, b, c, d, 6, 0.0f);
}
