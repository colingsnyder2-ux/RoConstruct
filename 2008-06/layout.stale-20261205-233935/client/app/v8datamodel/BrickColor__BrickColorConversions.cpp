// =============================================================================
// BrickColor__BrickColorConversions.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BrickColor__BrickColorConversions.cpp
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

#include "v8datamodel/BrickColor.h"

G3D::Color3uint8 RBX::BrickColor::color3uint8() const
{
	G3D::Color4uint8 color = color4uint8();
	return G3D::Color3uint8(color.r, color.g, color.b);
}

RBX::BrickColor RBX::BrickColor::closest(G3D::Color3uint8 color)
{
	return closest(G3D::Color4uint8(color, 0));
}

namespace RBX
{
G3D::Color4uint8 BrickColor::color4uint8() const
{
	return BrickMap::singleton().map1.find(number)->second;
}
}
