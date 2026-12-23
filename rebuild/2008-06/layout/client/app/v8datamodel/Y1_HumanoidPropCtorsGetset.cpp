// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet> PropDescriptor<Humanoid, G3D::Vector3>::
		    getset<const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
		        const G3D::Vector3& (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, G3D::Vector3>::GetSet> PropDescriptor<Humanoid, G3D::Vector3>::
		    getset<G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&)>(
		        G3D::Vector3 (Humanoid::*)() const, void (Humanoid::*)(const G3D::Vector3&));
		template std::auto_ptr<PropDescriptor<Humanoid, bool>::GetSet> PropDescriptor<Humanoid,
		    bool>::getset<bool (Humanoid::*)() const, void (Humanoid::*)(bool)>(bool (Humanoid::*)() const,
		    void (Humanoid::*)(bool));
		template std::auto_ptr<PropDescriptor<Humanoid, float>::GetSet> PropDescriptor<Humanoid,
		    float>::getset<float (Humanoid::*)() const, void (Humanoid::*)(float)>(float (Humanoid::*)() const,
		    void (Humanoid::*)(float));
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecRef()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkToPoint", "Control",
		    &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint, Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3>* y1VecVal()
	{
		return new Reflection::PropDescriptor<Humanoid, G3D::Vector3>("WalkDirection", "Control",
		    &Humanoid::getWalkDirection, &Humanoid::setWalkDirection, Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, bool>* y1Bool()
	{
		return new Reflection::PropDescriptor<Humanoid, bool>(
		    "Jump", "Control", &Humanoid::getJump, &Humanoid::setJump, Reflection::PropertyDescriptor::STREAMING);
	}

	Reflection::PropDescriptor<Humanoid, float>* y1Float()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth,
		    &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD);
	}
}
