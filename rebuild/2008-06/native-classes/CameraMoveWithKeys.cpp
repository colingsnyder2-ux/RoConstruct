// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /fp:fast /U_RELEASEASSERT /I{headers}/_scratch_adorn
// 2008-06 native RBX::Camera::moveWithKeys(const MovementKeys&, int) 005ce6e0 (640 B), inactive recovery.
// Scratch Camera.h (native-headers/_scratch_adorn/v8datamodel/Camera.h) only turns `private:` into `public:`.
// Body: any key held -> speed 2 / 4 (count > 0x3c) / 8 (count > 0x78); the camera coordinate frame moves along its look and
// right vectors (up|w forward, down|s back, right|d right, left|a left); the camera type is forced to FIXED (setCameraType
// inline), the goal takes the frame (cameraGoal +0x174), goalToCamera 005cdf70, and the focus becomes translation + look * 20
// (setCameraFocus 005cdf00).
#include "v8datamodel/Camera.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/MovementKeys.h"
#include "util/Math.h"

namespace RBX
{
	// 00979ab0 (defined in Camera.cpp)
	extern Reflection::EnumPropDescriptor<Camera, Camera::CameraType> desc_cameraType;

	void Camera::moveWithKeys(const MovementKeys& keys, int count)
	{
		if (!keys.up && !keys.down && !keys.left && !keys.right && !keys.w && !keys.s && !keys.a && !keys.d && !keys.space)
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
		// component-wise: Vector3::operator+= codegen differs (x87 order); measured byte-exact only this way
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
