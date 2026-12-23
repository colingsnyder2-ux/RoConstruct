// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
	}
	float (Humanoid::* const forceGetMaxHealth)() const = &Humanoid::getMaxHealth;

	Reflection::PropDescriptor<Humanoid, float>* forcePropDescriptorCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth,
		                                                       Reflection::PropertyDescriptor::STANDARD);
	}
}
