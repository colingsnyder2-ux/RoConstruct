// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	Reflection::EnumPropDescriptor<PartInstance, Part::PartType>* forcePartTypeProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, Part::PartType>("Shape", "Part",
		    &PartInstance::getPartType, &PartInstance::setPartTypeUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>* forceFormFactorProp()
	{
		return new Reflection::EnumPropDescriptor<PartInstance, PartInstance::FormFactor>("formFactor", "Part",
		    &PartInstance::getFormFactor, &PartInstance::setFormFactorUi, Reflection::PropertyDescriptor::UI);
	}

	Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>* forceCFrameProp()
	{
		return new Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame>("CFrame", "Data",
		    &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame,
		    Reflection::PropertyDescriptor::STANDARD);
	}
}
