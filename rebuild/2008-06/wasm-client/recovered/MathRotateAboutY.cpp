// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// RBX::Math::rotateAboutYLocal 005df0c0 and rotateAboutYGlobal 005df140 (util/Math.cpp unit 005dd780..005df47f).
// Bodies: the byte-exact units native-classes/V2_pan_005df0c0.cpp (look/side lookAt) and Unit_005df140.cpp /
// Inferred_005df140.cpp (rotation = fromAxisAngle(Y, angle) * rotation; CoordinateFrame::rotation is at +0).
// Names: HumanoidStates3.cpp MovingNoPhysicsBase::onStep calls 005df0c0(&frame, angle * dt) as rotateAboutYLocal
// (donor util/Math.h declaration order rotateAboutYLocal, rotateAboutYGlobal; 005df140 follows it in the unit).
#include "util/Math.h"

namespace RBX
{
	void Math::rotateAboutYLocal(G3D::CoordinateFrame& frame, float amount)                    // 005df0c0
	{
		G3D::Vector3 look = frame.lookVector();
		G3D::Vector3 side(look.z, look.y, -look.x);
		frame.lookAt(frame.translation + (look + amount * side));
	}

	void Math::rotateAboutYGlobal(G3D::CoordinateFrame& frame, float angle)                    // 005df140
	{
		frame.rotation = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), angle) * frame.rotation;
	}
}
