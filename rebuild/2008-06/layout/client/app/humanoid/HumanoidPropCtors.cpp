// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
