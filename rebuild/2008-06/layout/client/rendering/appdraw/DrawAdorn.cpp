#include "tool/SurfaceTool.h"
#include "AppDraw/DrawAdorn.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ICameraOwner.h"
#include <AppDraw/HitTest.h>
#include <G3D/Ray.h>
#include "util/Rect.h"
#include "AppDraw/Draw.h"
#include "AppDraw/HitTest.h"
#include "util/Math.h"

namespace RBX {
// SurfaceTool::onMouseHover (00619e50) and SurfaceTool::render3dAdorn (00619c30) are defined once, in
// SurfaceToolInteractions.cpp with their binary neighbour onMouseDown 00619f00 (all byte-exact there).

// 00677630 (identity registry ?partSurface@DrawAdorn@RBX@@SAXABVPart@2@HPAVAdorn@2@ABVColor4@G3D@@@Z; it directly
// follows the AppDraw range 006770b0..00677629 of DrawPartAdorn.cpp, which does not define it, and no other native
// file does). Adorn::setObjectToWorldMatrix (vtable +0x38) on part.coordinateFrame (+0x38), gridSize (+0x04) times
// AppDraw/DrawAdorn.cpp body. Owner note: it belongs with DrawPartAdorn.cpp's AppDraw unit if that file is extended.
// /fp:fast (file flags) follows the AppDraw unit DrawPartAdorn.cpp; rejected variant: without it 0.5f loads as
// `fld qword` (double constant) at insn 12 instead of the original `fld dword ptr [0x819bac]`.
void DrawAdorn::partSurface(const Part& part, int surfaceId, Adorn* adorn, const G3D::Color4& color)
{
    adorn->setObjectToWorldMatrix(part.coordinateFrame);
    G3D::Vector3 halfRealSize = part.gridSize * 0.5f;

    surfaceBorder(adorn, halfRealSize, 0.2f, surfaceId, color);
}

}

namespace RBX {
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

namespace RBX {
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

namespace RBX {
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

namespace RBX
{

	void DrawAdorn::cylinder(Adorn* adorn, const G3D::CoordinateFrame& worldC, int axis, float length, float radius, const G3D::Color3& color)
	{
		const G3D::Matrix3& axisRotation = Math::getAxisRotationMatrix(axis);
		G3D::CoordinateFrame rotatedWorldC(worldC.rotation * axisRotation, worldC.translation);

		adorn->setObjectToWorldMatrix(rotatedWorldC);
		adorn->cylinderAlongX(radius, length, color, G3D::Color4::clear());
	}

	void DrawAdorn::surfaceBorder(Adorn* adorn, const G3D::Vector3& halfRealSize, float highlight, int surfaceId, const G3D::Color4& color)
	{
		int cX = surfaceId % 3;

		int polarity = (surfaceId < 3) ? 1 : -1;
		float direction = polarity * halfRealSize[cX];

		G3D::Vector3 p0;
		G3D::Vector3 p1;

		p0[cX] = direction - highlight;
		p1[cX] = direction + highlight;

		int cY = (cX + 1) % 3;
		int cZ = (cX + 2) % 3;

		for (int i = 0; i < 2; i++)
		{
			int c2 = i ? cY : cZ;
			int c3 = i ? cZ : cY;

			for (int polarity = -1; polarity <= 1; polarity += 2)
			{
				p0[c2] = polarity * halfRealSize[c2] - highlight;
				p1[c2] = polarity * halfRealSize[c2] + highlight;

				p0[c3] = -halfRealSize[c3] - highlight;
				p1[c3] = halfRealSize[c3] + highlight;

				adorn->box(G3D::AABox(p0, p1), color, G3D::Color4::clear());
			}
		}
	}
}
