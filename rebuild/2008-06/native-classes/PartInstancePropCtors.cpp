// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/part-embedded /I{headers}/engine-world
// Out-of-line reflection helper instances of the PartInstance property initializers (no other native definition; same trick as
// HumanoidPropCtors.cpp): PropDescriptor<PartInstance, PartType>::getset 0059a5e0 and PropDescriptor<PartInstance, FormFactor>::getset
// 0059a820 (reached through the EnumPropDescriptor constructors), and the PropDescriptor<PartInstance, CoordinateFrame> constructor
// 0059c860 ("CFrame", initializer 007f4371). Never-called functions that construct one keep the /Ob0 out-of-line copies.
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType>* forcePartTypeProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, Part::PartType>(
			"Shape", "Part", &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>* forceFormFactorProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>(
			"formFactor", "Part", &PartInstance::getFormFactor, &PartInstance::setFormFactorUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>* forceCFrameProp()
	{
		return new Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>(
			"CFrame", "Data", &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame, Reflection::PropertyDescriptor::STANDARD);
	}
}
