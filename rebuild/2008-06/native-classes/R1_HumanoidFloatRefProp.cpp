// native-flags: /O2 /Ob1 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// R1 native: 005da7e0 PropDescriptor<Humanoid, float> ctor with the setter `void (Humanoid::*)(const float&)` (WalkRotationalVelocity).
// Member template, forced by a never-called function.
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	namespace Reflection
	{
		template std::auto_ptr<PropDescriptor<Humanoid, float>::GetSet>
			PropDescriptor<Humanoid, float>::getset<float (Humanoid::*)() const, void (Humanoid::*)(const float&)>(
				float (Humanoid::*)() const, void (Humanoid::*)(const float&));
	}
	Reflection::PropDescriptor<Humanoid, float>* r1FloatRef()
	{
		return new Reflection::PropDescriptor<Humanoid, float>("WalkRotationalVelocity", "Control", &Humanoid::getWalkRotationalVelocity, &Humanoid::setWalkRotationalVelocity,
		                                                       Reflection::PropertyDescriptor::STREAMING);
	}
}
