// =============================================================================
// Ball.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Ball.cpp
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

#include "v8world/Ball2008.h"
#include "util/Math.h"
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>

namespace RBX
{
	G3D::Matrix3 Ball::getMoment(float mass) const
	{
		return getMomentSolid(mass);
	}

	G3D::Matrix3 Ball::getMomentSolid(float mass) const
	{
		G3D::Vector3 diagonal;
		diagonal.z = diagonal.y = diagonal.x = realRadius * realRadius * mass * 0.4f;
		return Math::fromDiagonal(diagonal);
	}

	float Ball::getGridVolume() const
	{
		float radius = gridSize.x * 0.5f;
		return radius * radius * radius * ((4.0f / 3.0f) * Math::pi());
	}

	void Ball::onSetSize()
	{
		realRadius = gridSize.x * 0.5f;
	}

	bool Ball::hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside)
	{
		float distanceSquared = rayInMe.origin.squaredMagnitude();
		inside = distanceSquared <= realRadius * realRadius;

		G3D::Sphere sphere(G3D::Vector3::zero(), realRadius);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
			rayInMe.origin,
			rayInMe.direction,
			sphere,
			localHitPoint) != G3D::inf();
	}
}
