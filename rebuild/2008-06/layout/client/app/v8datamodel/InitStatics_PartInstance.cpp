// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include "reflection/reflection.h"
namespace RBX
{
	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_RenderImportance("RenderImportance", "Behavior", &PartInstance::getRenderImportance, &PartInstance::setRenderImportance, Reflection::PropertyDescriptor::LEGACY);   // 0097626c
	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Transparency("Transparency", "Appearance", &PartInstance::getTransparencyXml, &PartInstance::setTransparency, Reflection::PropertyDescriptor::STANDARD);   // 00976128 (init 007f46f0)
	const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Reflectance("Reflectance", "Appearance", &PartInstance::getReflectance, &PartInstance::setReflectance, Reflection::PropertyDescriptor::STANDARD);   // 0097601c (init 007f4750)
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Locked("Locked", "Behavior", &PartInstance::getPartLocked, &PartInstance::setPartLocked, Reflection::PropertyDescriptor::STANDARD);   // 009760cc (init 007f47b0)
}
