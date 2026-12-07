// RBX::Camera control methods (unit RBX::Camera, 005cbf20-005ce430). Layout from the binary (lookAt 005cc010,
// zoom 005cce80, setCameraSubject 005cde10): gCamera +0x130, cameraGoal +0x174, cameraFocus +0x1a4,
// cameraType +0x1d4, animationType +0x1d8, cameraSubject +0x1dc (shared_count +0x1e0).
// Callees kept out of line in the original: getCameraOwner 005cbf50, getNewZoomDistance 005cc240,
// nonCharacterZoom 005cc480, characterZoom 005cc560, tiltRadians 005cc740, panRadians 005cc810,
// tryZoomExtents 005cdff0. tellCameraMoved / setGCameraCoordinateFrame have no out-of-line copy in the binary:
// every caller inlines them (getCameraOwner + vtable slot 0xc; legalCameraCoord 005dd9b0 + GCamera 005107e0).
#include "v8datamodel/Camera.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/ICameraSubject.h"
#include "util/Math.h"
#include "util/Object.h"

namespace RBX
{
	// Raised by setCameraType 005cddd0 (00979ab0), setCameraSubject 005cde10 (00979a90), setCameraFocus 005cdf00
	// (00979a74). Taking &getCameraCoordinateFrame here is what emits the in-class body 0045af00.
	static Reflection::EnumPropDescriptor<Camera, Camera::CameraType> desc_cameraType("CameraType", "Camera", &Camera::getCameraType, &Camera::setCameraType, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_CoordFrame("CoordinateFrame", "Data", &Camera::getCameraCoordinateFrame, &Camera::setCameraCoordinateFrameNoLerp, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_Focus("Focus", "Data", &Camera::getCameraFocus, &Camera::setCameraFocus, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::RefPropDescriptor<Camera, Instance> cameraSubjectProp("CameraSubject", "Camera", &Camera::getCameraSubjectInstance, &Camera::setCameraSubject, Reflection::PropertyDescriptor::STANDARD);

// removed: dead (OPT:REF), no original identity: Camera::getCameraSubjectInstance
// removed: dead (OPT:REF), no original identity: Camera::askSetParent
	// 005cbf90 ?canZoom@Camera@RBX@@QBE_NH@Z
	bool Camera::canZoom(int in) const
	{
		if (in > 0)
			return goalToFocusDistance() > distanceMin();
		else
			return goalToFocusDistance() < distanceMax();
	}

// removed: dead (OPT:REF), no original identity: Camera::lookAt
	// 005cc040 ?canTilt@Camera@RBX@@QBE_NH@Z (elevationAngle 005de190; limits -/+pi/2 0081e370 / 0081e374)
	bool Camera::canTilt(int up) const
	{
		float elevation = Math::elevationAngle(cameraGoal.lookVector());
		if (up < 0)
			return elevation >= -1.5707964f;
		else
			return elevation <= 1.5707964f;
	}

// removed: dead (OPT:REF), no original identity: Camera::getCameraSubject
// removed: dead (OPT:REF), no original identity: Camera::autoMode
	// 005cce40 ?onWrapMouse@Camera@RBX@@QAEXABVVector2@G3D@@@Z (factors 0083a448 / 0083a444)
	void Camera::onWrapMouse(const G3D::Vector2& wrapMouseDelta)
	{
		tiltRadians(wrapMouseDelta.y * -0.0052359882f);
		panRadians(wrapMouseDelta.x * -0.0069813174f);
	}

// removed: dead (OPT:REF), no original identity: Camera::setCameraSubject
// removed: dead (OPT:REF), no original identity: Camera::setCameraFocus
	// 005ce0d0 ?zoomExtents@Camera@RBX@@QAEXVExtents@2@ABVRect2D@G3D@@W4ZoomType@12@@Z
	// (expand 0.1f 0081e704, scale 1.1f 0083a6e4, G3D::isFinite 004a5940)
	void Camera::zoomExtents(Extents extents, const G3D::Rect2D& viewPort, Camera::ZoomType zoomType)
	{
		G3D::CoordinateFrame currentCoord = gCamera.getCoordinateFrame();
		extents.expand(0.1f);

		if (zoomType != ZOOM_CHAR_PART_DRAG || cameraType == CUSTOM_CAMERA)
		{
			if (cameraType == FIXED_CAMERA)
			{
				G3D::Vector3 scaler = extents.center() - cameraFocus.translation;
				cameraFocus.translation += scaler;
				cameraGoal.translation += scaler;
			}

			float low;
			if (zoomType == ZOOM_OUT_ONLY || zoomType == ZOOM_CHAR_PART_DRAG)
				low = goalToFocusDistance();
			else
				low = distanceMin();

			float current = goalToFocusDistance();

			if (zoomType == ZOOM_CHAR_PART_DRAG)
				extents.scale(1.1f);

			if (G3D::isFinite(low) && G3D::isFinite(current) && G3D::isFinite(distanceMax()))
				tryZoomExtents(low, current, distanceMax(), extents, viewPort);

			cameraGoal = gCamera.getCoordinateFrame();
			setGCameraCoordinateFrame(currentCoord);
			tellCameraMoved();
		}
	}

	// 005ce400 ?zoomExtents@Camera@RBX@@QAE_NABVRect2D@G3D@@@Z (computeCameraOwnerExtents is vtable slot 0x10)
	bool Camera::zoomExtents(const G3D::Rect2D& viewPort)
	{
		if (ICameraOwner* owner = getCameraOwner())
		{
			zoomExtents(owner->computeCameraOwnerExtents(), viewPort, ZOOM_IN_OR_OUT);
			return true;
		}
		return false;
	}
}

// 005ccb50: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

// removed: dead (OPT:REF), no original identity: Camera::updateFocus
}

#include "v8datamodel/ICharacterSubject.h"

namespace RBX {
bool Camera::isFirstPersonCamera() const
{
    ICameraSubject* subject = cameraSubject.get() ? dynamic_cast<ICameraSubject*>(cameraSubject.get()) : 0;
    ICharacterSubject* character = dynamic_cast<ICharacterSubject*>(subject);
    if (character) return character->getCursorCenterLocked();
    return false;
}
}

#include "G3D/g3dmath.h"
#include <math.h>
#pragma intrinsic(atan2)

namespace RBX {
extern const float cameraRadiansToDegrees;
void Camera::panUnits(int steps) {
    G3D::Vector3 look = cameraGoal.lookVector();
    float heading = atan2(-look.z, -look.x);
    int current = G3D::iRound(heading * 1.2732394933700562f + steps);
    panRadians(heading - current * 0.7853981852531433f);
}

bool Camera::tiltUnits(int steps) {
    float elevation = Math::getElevation(cameraGoal.lookVector());
    int current = G3D::iRound(elevation * cameraRadiansToDegrees * 0.1f);
    return tiltRadians((current + steps) * 0.1745329350233078f - elevation);
}
}
