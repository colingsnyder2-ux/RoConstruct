// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Camera.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/MovementKeys.h"
#include "util/Math.h"

namespace RBX
{
	extern Reflection::EnumPropDescriptor<Camera, Camera::CameraType> desc_cameraType;

	void Camera::moveWithKeys(const MovementKeys& keys, int count)
	{
		if (!keys.up && !keys.down && !keys.left && !keys.right && !keys.w && !keys.s && !keys.a && !keys.d &&
		    !keys.space)
			return;

		float speed = 2.0f;
		if (count > 0x78)
			speed = 8.0f;
		else if (count > 0x3c)
			speed = 4.0f;

		G3D::CoordinateFrame cf = getCameraCoordinateFrame();
		G3D::Vector3 look = cf.lookVector();
		G3D::Vector3 right = cf.rightVector();

		G3D::Vector3 move(0, 0, 0);
		if (keys.up || keys.w)
			move += look * speed;
		if (keys.down || keys.s)
			move -= look * speed;
		if (keys.right || keys.d)
			move += right * speed;
		if (keys.left || keys.a)
			move -= right * speed;
		cf.translation.x += move.x;
		cf.translation.y += move.y;
		cf.translation.z += move.z;

		if (cameraType != FIXED_CAMERA)
		{
			cameraType = FIXED_CAMERA;
			raisePropertyChanged(desc_cameraType);
			if (ICameraOwner* owner = getCameraOwner())
				owner->cameraMoved();
		}

		cameraGoal = cf;
		goalToCamera();
		setCameraFocus(cf.translation + look * 20.0f);
	}
}
