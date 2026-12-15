// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Out-of-line PropDescriptor<Humanoid, T> constructor instances called by the Humanoid property initializers (same family as
// HumanoidMaxHealthProp.cpp 005da980): 005da640 (Vector3, const& getter: WalkToPoint 007f6494, TargetPoint 007f6614), 005da710
// (Vector3, by-value getter: WalkDirection 007f64f4) and 005da8b0 (bool getter: Jump 007f65b4, Sit 007f6674 ...). The ctor is a member
// template, so a never-called function that constructs one keeps the out-of-line (/Ob0) copy.
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* forcePropVector3RefCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkToPoint", "Control", &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* forcePropVector3ValueCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkDirection", "Control", &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, bool>* forcePropBoolCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, bool>("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
		                                                      Reflection::PropertyDescriptor::STREAMING);
	}
}
