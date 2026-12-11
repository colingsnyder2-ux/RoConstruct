// =============================================================================
// ResizeToolRender.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ResizeToolRender.cpp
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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ICameraOwner.h"
#include "AppDraw/DrawAdorn.h"
namespace RBX
{
const G3D::Color3& DrawAdorn::resizeColor() {
    static G3D::Color3 c(0.1f, 0.6f, 1.0f);
    return c;
}
void ResizeTool::render3dAdorn(Adorn* adorn) {
    ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
    std::vector<boost::shared_ptr<Instance> >::const_iterator it;
    for (it = selection->selection->begin(); it != selection->selection->end(); ++it) {
        if (PartInstance* part = dynamic_cast<PartInstance*>(it->get())) {
            DrawAdorn::handles3d(part->getPartSizeXml(), part->getCoordinateFrame(), adorn, HANDLE_RESIZE,
                workspace->getGCamera().getCoordinateFrame().translation);
        }
    }
}
void ResizeTool::render2d(Adorn* adorn) {
    ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
    std::vector<boost::shared_ptr<Instance> >::const_iterator it;
    for (it = selection->selection->begin(); it != selection->selection->end(); ++it) {
        if (PartInstance* part = dynamic_cast<PartInstance*>(it->get())) {
            DrawAdorn::handles2d(part->getPartSizeXml(), part->getCoordinateFrame(),
                workspace->getGCamera(), adorn, DrawAdorn::resizeColor());
        }
    }
}
}

#include <AppDraw/DrawAdorn.h>
#include <AppDraw/HitTest.h>
#include <G3D/Ray.h>
#include "util/Rect.h"
namespace RBX
{
void DrawAdorn::handles3d(const G3D::Vector3& size, const G3D::CoordinateFrame& frame,
                         Adorn* adorn, HandleType type, const G3D::Vector3& camera) {
    G3D::Vector3 halfSize = size * 0.5f;
    for (int side = 0; side < 2; ++side) {
        float sign = side < 1.0f ? -1.0f : 1.0f;
        for (int axis = 0; axis < 3; ++axis) {
            switch (type) {
            case HANDLE_RESIZE:
            case HANDLE_VELOCITY: {
                G3D::Vector3 point(0, 0, 0);
                point[axis] = (halfSize[axis] + 3.0f) * sign;
                G3D::Vector3 worldPoint = frame.pointToWorldSpace(point);
                float radius = HitTest::distanceToHandleRadius(camera, worldPoint);
                adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(worldPoint));
                adorn->sphere(G3D::Sphere(G3D::Vector3::zero(), radius), resizeColor(), G3D::Color4::clear());
                break;
            }
            case HANDLE_MOVE: {
                G3D::Ray ray;
                ray.origin[axis] = halfSize[axis] * sign;
                ray.direction[axis] = sign * 3.5f;
                G3D::Vector3 worldPoint = frame.pointToWorldSpace(ray.origin);
                float scale = HitTest::distanceToHandleRadius(camera, worldPoint) * 4.0f;
                adorn->setObjectToWorldMatrix(frame);
                adorn->ray(ray, G3D::Color3::orange(), scale);
                break;
            }
            default: {
                G3D::Vector3 point(0, 0, 0);
                point[axis] = (halfSize[axis] + 4.0f) * sign;
                adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(frame.translation + point));
                cylinder(adorn, frame, 0, 1.0f, 0.5f, G3D::Color3::red());
                break;
            }
            }
        }
    }
}
}

namespace RBX
{
void DrawAdorn::handles2d(const G3D::Vector3& size, const G3D::CoordinateFrame& frame,
                         const G3D::GCamera& camera, Adorn* adorn, const G3D::Color3& color) {
    G3D::Vector3 halfSize = size * 0.5f;
    for (int side = 0; side < 2; ++side) {
        float sign = side < 1.0f ? -1.0f : 1.0f;
        for (int axis = 0; axis < 3; ++axis) {
            G3D::Vector3 point(0, 0, 0);
            point[axis] = (halfSize[axis] + 3.0f) * sign;
            G3D::Vector2 screen = camera.project(frame.pointToWorldSpace(point), adorn->getViewport()).xy();
            adorn->rect2d(Rect::fromCenterSize(screen, 6.0f).toRect2D(), color);
        }
    }
}
}
