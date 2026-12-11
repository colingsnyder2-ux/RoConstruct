// =============================================================================
// Primitive__AppUnit5E4PrimitiveParts.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Primitive__AppUnit5E4PrimitiveParts.cpp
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

#undef _RELEASEASSERT
#include "v8world/Primitive.h"
#include "v8world/World.h"
#include "v8kernel/Body.h"
#include "util/NormalId.h"

namespace RBX
{
	void Primitive::setGuid(const Guid& value)
	{
		guid.copyDataFrom(value);
		guidSetExternally = true;
	}

	void Primitive::setClump(Clump* set)
	{
		if (set != clump)
			clump = set;
	}

	void Primitive::setCanCollide(bool value)
	{
		if (value != canCollide)
		{
			canCollide = value;
			if (world)
				world->onPrimitiveCanCollideChanged(this);
		}
	}

	void Primitive::setCanSleep(bool _canSleep)
	{
		if (_canSleep != canSleep)
			canSleep = _canSleep;
	}

	void Primitive::setFriction(float _friction)
	{
		if (_friction != friction)
		{
			friction = _friction;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	void Primitive::setElasticity(float _elasticity)
	{
		if (_elasticity != elasticity)
		{
			elasticity = _elasticity;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	G3D::CoordinateFrame Primitive::getFaceCoordInObject(NormalId objectFace)
	{
		return G3D::CoordinateFrame(normalIdToMatrix3(objectFace), normalIdToVector3(objectFace) * geometry->getGridSize());
	}

	Face Primitive::getFaceInObject(NormalId objectFace)
	{
		return Face::fromExtentsSide(getExtentsLocal(), objectFace);
	}

	void Primitive::setVelocity(const Velocity& vel)
	{
		body->setVelocity(vel);
	}
}
