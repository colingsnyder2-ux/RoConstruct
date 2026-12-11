// native-flags: /O2 /Ob1 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Humanoid PropDescriptor instances: getset 005d8170/005d81d0/005d8290/005d82f0 (explicit instantiation keeps the out-of-line copy)
// and the constructors 005da640 (Vector3 const&), 005da710 (Vector3 by value), 005da8b0 (bool), 005da980 (float; the sibling
// HumanoidMaxHealthProp.cpp /Ob0 file is a near miss). Constructors are member templates, forced by never-called functions. Inactive.
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet>
			PropDescriptor<Humanoid, G3D::Vector3>::getset<const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
				const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet>
			PropDescriptor<Humanoid, G3D::Vector3>::getset<G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
				G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, bool>::GetSet>
			PropDescriptor<Humanoid, bool>::getset<bool (Humanoid::*)() const, void (Humanoid::*)(bool)>(
				bool (Humanoid::*)() const, void (Humanoid::*)(bool));
		template std::auto_ptr<PropDescriptor<Humanoid, float>::GetSet>
			PropDescriptor<Humanoid, float>::getset<float (Humanoid::*)() const, void (Humanoid::*)(float)>(
				float (Humanoid::*)() const, void (Humanoid::*)(float));
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecRef()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkToPoint", "Control", &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecVal()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkDirection", "Control", &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
		                                                              Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, bool>* y1Bool()
	{
		return new Reflection::PropDescriptor<Humanoid, bool>("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
		                                                      Reflection::PropertyDescriptor::STREAMING);
	}
	Reflection::PropDescriptor<Humanoid, float>* y1Float()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth,
		                                                       Reflection::PropertyDescriptor::STANDARD);
	}
}
