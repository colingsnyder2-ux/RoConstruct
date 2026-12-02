// =============================================================================
// NativeDragProviders.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/NativeDragProviders.cpp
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

// UNSPLIT CANDIDATE (2026-11-08): drag/handle/megadragger native providers
// Provides: DragUtilities::getPrimitives, Dragger::computeExtents, hitMoveHandles, MegaDragger::safeMoveAlongLine, anyDragPartAlive
// Do not compile alongside originals (duplicate symbols). Review before promotion.

// ---- BEGIN DragPrimitiveBounds.cpp ----
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded
#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
namespace RBX {
__declspec(noinline) void collectPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    if (const PartInstance* part = dynamic_cast<const PartInstance*>(object))
        output.push_back(const_cast<Primitive*>(part->getPrimitive()));
    for (size_t i = 0; i < object->numChildren(); ++i)
        collectPrimitives(object->getChild(i), output);
}
void DragUtilities::getPrimitives(const Instance* object, std::vector<Primitive*>& output) {
    collectPrimitives(object, output);
}
Extents Dragger::computeExtents(const std::vector<Primitive*>& primitives) {
    Extents result = Extents::negativeInfiniteExtents();
    for (unsigned i = 0; i < primitives.size(); ++i) {
        Primitive* primitive = primitives[i];
        G3D::Vector3 half = primitive->getGeometry()->getGridSize() * 0.5f;
        Extents world = Extents(-half, half).toWorldSpace(primitive->getCoordinateFrame());
        result.unionWith(world);
    }
    return result;
}
}
// ---- END DragPrimitiveBounds.cpp ----

// ---- BEGIN MoveHandleHit.cpp ----
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Extents.h"
#include <G3D/Ray.h>
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>
namespace RBX {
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
}
// ---- END MoveHandleHit.cpp ----

// ---- BEGIN MoveHandleRadius.cpp ----
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include <G3D/Vector3.h>
namespace RBX {
float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point) {
    float distance = (origin - point).magnitude();
    float radius = 0.5f;
    if (distance > 0.5f / (3.14f / 180.0f)) radius = distance * (3.14f / 180.0f);
    return radius;
}
}
// ---- END MoveHandleRadius.cpp ----

// ---- BEGIN MegaDraggerMovement.cpp ----
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "tool/Dragger.h"
namespace RBX {
bool MegaDragger::anyDragPartAlive() { return DragUtilities::anyPartAlive(dragParts); }
G3D::Vector3 MegaDragger::safeMoveAlongLine(const G3D::Vector3& delta) {
    G3D::Array<Primitive*> primitives;
    DragUtilities::partsToPrimitives(dragParts, primitives);
    if (primitives.size() > 0) {
        G3D::Vector3 result = Dragger::safeMoveAlongLine(primitives, delta, contactManager);
        return result;
    }
    return G3D::Vector3::zero();
}
}
// ---- END MegaDraggerMovement.cpp ----

