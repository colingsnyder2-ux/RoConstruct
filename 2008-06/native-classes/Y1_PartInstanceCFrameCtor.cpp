// native-flags: /O2 /Ob1 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
// PropDescriptor<PartInstance, CoordinateFrame> constructor 0059c860 ("CFrame", initializer 007f4371): getset stays a call to
// 0059a520 while the auto_ptr plumbing inlines. Inactive.
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	typedef Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> Y1CFrameProp;
	Y1CFrameProp* y1ForceCFrame(Reflection::PropertyDescriptor::Functionality f)
	{
		return new Y1CFrameProp("CFrame", "Data", &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame, f);
	}
}
