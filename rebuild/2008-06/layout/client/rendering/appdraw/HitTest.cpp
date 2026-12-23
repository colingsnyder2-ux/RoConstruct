// =============================================================================
// HitTest.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/HitTest.cpp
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

#include <AppDraw/HitTest.h>
#include "G3D/CollisionDetection.h"
#include "G3D/AABox.h"
#include "G3D/Capsule.h"
#include "G3D/Sphere.h"
#include <G3D/Vector3.h>

namespace RBX
{
	float HitTest::distanceToHandleRadius(const G3D::Vector3& a, const G3D::Vector3& b) {
		float distance = (a - b).magnitude();
		float result = 0.5f;
		if (distance > 28.66242027282715f) result = distance * 0.017444444820284843f;
		return result;
	}
}

namespace RBX
{
	bool HitTest::hitTestBox(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
			rayInPartCoords.origin, rayInPartCoords.direction,
			G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords);
	}

	bool HitTest::hitTestBall(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.x * gridToReal * 0.5;
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
			rayInPartCoords.origin, rayInPartCoords.direction,
			G3D::Sphere(G3D::Vector3::ZERO3, radius), hitPointInPartCoords) != G3D::inf();
	}

	bool HitTest::hitTestCylinder(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		float radius = part.gridSize.z * gridToReal * 0.5;
		G3D::Vector3 p0(part.gridSize.x * gridToReal * 0.5, 0, 0);
		return G3D::CollisionDetection::collisionTimeForMovingPointFixedCapsule(
			rayInPartCoords.origin, rayInPartCoords.direction,
			G3D::Capsule(G3D::Vector3::ZERO3, p0, radius), hitPointInPartCoords) != G3D::inf();
	}

	bool HitTest::hitTest(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
	{
		switch (part.type)
		{
			case Part::BALL_PART:
			return hitTestBall(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

			case Part::BLOCK_PART:
			return hitTestBox(part, rayInPartCoords, hitPointInPartCoords, gridToReal);

			case Part::CYLINDER_PART:
			return hitTestCylinder(part, rayInPartCoords, hitPointInPartCoords, gridToReal);
		}

		return false;
	}
}

namespace RBX
{
	inline float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point) {
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f)) radius = distance * (3.14f / 180.0f);
		return radius;
	}
}
