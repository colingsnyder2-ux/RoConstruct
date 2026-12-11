// =============================================================================
// SpatialHash__ContactManagerBatch.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash__ContactManagerBatch.cpp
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

#include "v8world/ContactManager2008.h"
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	void ContactManager::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	void SpatialHash::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		for (int i = 0; i < primitives.size(); i++)
			onPrimitiveExtentsChanged(primitives[i], primitives[i]->fuzzyExtents);
	}
}
