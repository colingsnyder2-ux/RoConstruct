// =============================================================================
// ContactManager.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <algorithm>
#include "v8world/ContactManager2008.h"
#include "v8world/Contact2008.h"
#include "leaves2008/BlockBlockContact2008.h"
#include "v8world/Geometry2008.h"
#include "v8world/Primitive2008.h"

#include "v8world/World2008.h"

#include "v8world/SpatialHash2008.h"

namespace RBX
{
	Contact* ContactManager::createContact(Primitive* p0, Primitive* p1)
	{
		Geometry::GeometryType type0 = p0->getGeometry()->getGeometryType();
		Geometry::GeometryType type1 = p1->getGeometry()->getGeometryType();

		if (type0 > type1)
			std::swap(p0, p1);

		type0 = p0->getGeometry()->getGeometryType();
		type1 = p1->getGeometry()->getGeometryType();

		switch (type0)
		{
			case Geometry::GEOMETRY_BALL:
			switch (type1)
			{
				case Geometry::GEOMETRY_BALL:
				return new BallBallContact(p0, p1);
				case Geometry::GEOMETRY_BLOCK:
				return new BallBlockContact(p0, p1);
			}
			case Geometry::GEOMETRY_BLOCK:
			return new BlockBlockContact(p0, p1);
			default:
			return NULL;
		}
	}

	void ContactManager::getPrimitivesTouchingExtents(const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		candidates.resize(0, false);
		spatialHash->getPrimitivesTouchingExtents(extents, ignore, candidates);

		for (int i = 0; i < candidates.size(); ++i)
		{
			const Extents& bounds = candidates[i]->getFastFuzzyExtents();
			if (!(extents.min().x > bounds.max().x) &&
				!(extents.min().y > bounds.max().y) &&
				!(extents.min().z > bounds.max().z) &&
				!(extents.max().y < bounds.min().y) &&
				!(extents.max().x < bounds.min().x) &&
				!(extents.max().z < bounds.min().z))
				found.append(candidates[i]);
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void G3D::Array<RBX::Contact*>::resize(int, bool);
template void G3D::Array<RBX::Contact*>::append(RBX::Contact* const&);
