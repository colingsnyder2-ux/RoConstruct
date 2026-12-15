// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /Ob0
// NOTE: the PropDescriptor ctor instance (005da980) is a functional near miss (getset auto_ptr handling differs), not exact; getMaxHealth 005d74c0 is exact.
// Out-of-line instances the exe's 'propMaxHealth' dynamic initializer (007f6750, PropMaxHealthT ctor in the layout object)
// calls by address: PropDescriptor<Humanoid, float> constructor 005da980 and Humanoid::getMaxHealth 005d74c0 (address taken
// as the property getter; inline in the header, so its out-of-line copy is forced by taking its address).
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
	}
	float (Humanoid::* const forceGetMaxHealth)() const = &Humanoid::getMaxHealth;

	// Forces the out-of-line (/Ob0) PropDescriptor<Humanoid, float> constructor instance 005da980 (a member template, so an
	// explicit class instantiation emits nothing). Never called.
	Reflection::PropDescriptor<Humanoid, float>* forcePropDescriptorCtor()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth,
		                                                       Reflection::PropertyDescriptor::STANDARD);
	}
}
