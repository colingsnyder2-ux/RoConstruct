// =============================================================================
// Primitive__AppUnit5E4PrimitiveParts.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/PrimitiveParts.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded /I{headers}/engine-world
// 2008-06 v8world/Primitive.cpp rows of the application range 005e4000..005e8000 (inactive native unit) declared by the
// committed part-embedded Primitive declaration (native-headers/part-embedded/v8world/Primitive.h, read-only, put first
// on the include path as for the app-unit5ec / app-unit5f0 surface rows) and the engine-world v8world/World.h
// (read-only). /fp:fast. The bodies follow the bytes (2008 setCanCollide / setCanSleep have no drag test and
// setCanSleep no world notification). Verified by tests/record_native_app_unit5e4.py.
#undef _RELEASEASSERT
#include "v8world/Primitive.h"
#include "v8world/World.h"
#include "v8kernel/Body.h"
#include "util/NormalId.h"

namespace RBX
{
	// 005e7450: Guid::assign(Data) 005a8200 on guid +0x8 (Data passed by value), then guidSetExternally +0x10.
	// dedup: RBX::Primitive::setGuid defined in PrimitiveLifetime.obj





	// 005e7550: clump +0x5c.
	void Primitive::setClump(Clump* set)
	{
		if (set != clump)
			clump = set;
	}

	// 005e75b0: canCollide +0xac; world +0x58 -> World 005e9460 (tail jump).
	void Primitive::setCanCollide(bool value)
	{
		if (value != canCollide)
		{
			canCollide = value;
			if (world)
				world->onPrimitiveCanCollideChanged(this);
		}
	}

	// 005e75e0: +0xab, no notification.
	void Primitive::setCanSleep(bool _canSleep)
	{
		if (_canSleep != canSleep)
			canSleep = _canSleep;
	}

	// 005e7600: friction +0xb0; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).
	// dedup: RBX::Primitive::setFriction defined in PrimitiveLifetime.obj









	// 005e7640: elasticity +0xb4; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).
	// dedup: RBX::Primitive::setElasticity defined in PrimitiveLifetime.obj









	// 005e7680: normalIdToMatrix3 005ec800, normalIdToVector3 005ec570, gridSize at geometry (+0x9c) +0x4.
	G3D::CoordinateFrame Primitive::getFaceCoordInObject(NormalId objectFace)
	{
		return G3D::CoordinateFrame(normalIdToMatrix3(objectFace), normalIdToVector3(objectFace) * geometry->getGridSize());
	}

	// 005e76f0: Face::fromExtentsSide of the local extents (+-gridSize / 2).
	Face Primitive::getFaceInObject(NormalId objectFace)
	{
		return Face::fromExtentsSide(getExtentsLocal(), objectFace);
	}

	// 005e7760: body +0xa0, Body::setVelocity 00614040 (tail jump).
	void Primitive::setVelocity(const Velocity& vel)
	{
		body->setVelocity(vel);
	}
}
