// =============================================================================
// color4__Q1RegionRenderer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/color4__Q1RegionRenderer.cpp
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

#include "RbxGraphics/Adorn.h"
#include "G3D/Array.h"
#include "G3D/Vector4.h"
#include "G3D/AABox.h"
#include "G3D/Color4.h"
#include "G3D/CoordinateFrame.h"

// INFERRED: Vector4 = (minX, minZ, maxX, maxZ) of a region (asm builds AABox((x,0,y),(z,20,w))).
class RegionRenderer
{
public:
	G3D::Array<G3D::Vector4> regions;
	void render(RBX::Adorn* adorn);
};

void RegionRenderer::render(RBX::Adorn* adorn)
{
	adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
	for (int i = 0; i < regions.size(); ++i)
	{
		const G3D::Vector4& r = regions[i];
		adorn->box(G3D::AABox(G3D::Vector3(r.x, 0.0f, r.y), G3D::Vector3(r.z, 20.0f, r.w)),
			G3D::Color4(1.0f, 0.2f, 0.2f, 0.5f), G3D::Color4::clear());
	}
}
