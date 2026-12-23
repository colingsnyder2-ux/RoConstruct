// =============================================================================
// CameraMoveWithKeys.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CameraMoveWithKeys.cpp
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
