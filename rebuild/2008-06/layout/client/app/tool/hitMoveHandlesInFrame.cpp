// =============================================================================
// hitMoveHandlesInFrame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/hitMoveHandlesInFrame.cpp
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

#include "util/Extents.h"
#include <G3D/Ray.h>
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>
#include <G3D/Vector3.h>
namespace RBX
{
	float moveHandleRadius(const G3D::Vector3&, const G3D::Vector3&);
	bool hitMoveHandlesInFrame(const Extents& box, const G3D::CoordinateFrame& frame,
		const G3D::Ray& ray, G3D::Vector3& result, NormalId& face) {
		for (int i = 0; i < 6; ++i) {
			G3D::Vector3 center = box.faceCenter(static_cast<NormalId>(i));
			center += normalIdToVector3(static_cast<NormalId>(i)) * 3.f;
			G3D::Vector3 point = frame.pointToWorldSpace(center);
			float radius = moveHandleRadius(ray.origin, point);
			G3D::Vector3 hit;
			bool found = G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
				ray.origin, ray.direction, G3D::Sphere(point, radius), hit) != G3D::inf();
			if (found) { face = static_cast<NormalId>(i); result = point; return true; }
		}
		return false;
	}
	bool hitMoveHandles(const Extents& box, const G3D::Ray& ray, G3D::Vector3& point, NormalId& face) {
		G3D::CoordinateFrame frame(box.center());
		Extents local = Extents::fromCenterCorner(G3D::Vector3::zero(), box.size() * 0.5f);
		return hitMoveHandlesInFrame(local, frame, ray, point, face);
	}
	// ---- END MoveHandleHit.cpp ----

	float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point) {
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f)) radius = distance * (3.14f / 180.0f);
		return radius;
	}
}
// ---- END MoveHandleRadius.cpp ----
