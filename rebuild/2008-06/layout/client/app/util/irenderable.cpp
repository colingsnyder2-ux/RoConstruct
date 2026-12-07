// =============================================================================
// irenderable.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/irenderable.cpp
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

#include "v8world/SpatialHash.h"

void RBX::SpatialHash::doStats() const {}

#undef _RELEASEASSERT
#include "util/IRenderable.h"

namespace RBX
{
	IRenderable::~IRenderable()
	{
		RBXASSERT(index2d == -1);
		RBXASSERT(index3d == -1);
		RBXASSERT(bucket == NULL);
	}

// removed: dead (OPT:REF), no original identity: IRenderable::shouldRenderSetDirty
	IRenderableBucket::~IRenderableBucket()
	{
		RBXASSERT(renderable2ds.size() == 0);
		RBXASSERT(renderable3ds.size() == 0);
	}

// removed: dead (OPT:REF), no original identity: IRenderableBucket::onAdded
// removed: dead (OPT:REF), no original identity: IRenderableBucket::recomputeShouldRender
// removed: dead (OPT:REF), no original identity: IRenderableBucket::render3dAdornItems
}
