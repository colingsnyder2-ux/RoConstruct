// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
// One-build link TU: the four PartInstance static property descriptors that PartInstance.h declares and that no layout
// or native unit defines (PartInstance.cpp references them; startup-gaps.json). Each is a dynamic initializer in Roblox.exe
// seg_007f0000 calling the PropDescriptor / EnumPropDescriptor ctor with (name, category, getter, setter, flags); the
// category is "Behavior" (literal) or the .data pointer category_Part at 0094a248 ("Part"). Same shape as the neighbours in
// InitStatics_PartInstance.cpp (Transparency / Locked) and PartInstance.cpp (prop_Color).
#include "v8datamodel/PartInstance.h"
#include "reflection/reflection.h"
namespace RBX {
	// 009760a8: "shape" (initializer 007f4570: getter getPartType 005cc410, setter setPartTypeXml 0059eb50, ctor 0059d130, flags 4 = STREAMING)
	const Reflection::EnumPropDescriptor<PartInstance, Part::PartType> PartInstance::prop_shapeXml(
		"shape", "Part", &PartInstance::getPartType, &PartInstance::setPartTypeXml, Reflection::PropertyDescriptor::STREAMING);
	// 00976148: "size" (initializer 007f4990: getter getPartSizeXml 00598cd0, setter setPartSizeXml 0059db90, flags 4)
	const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_Size(
		"size", "Part", &PartInstance::getPartSizeXml, &PartInstance::setPartSizeXml, Reflection::PropertyDescriptor::STREAMING);   // 00976148
	// 00975fe4: "Anchored" (initializer 007f4810: getter 00598d40, setter 0059ddc0, "Behavior" 0082d944, flags 5)
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Anchored(
		"Anchored", "Behavior", &PartInstance::getAnchored, &PartInstance::setAnchored, Reflection::PropertyDescriptor::STANDARD);
	// 00976000: "CanCollide" (initializer 007f4870: getter 00598d20, setter 0059dd80, "Behavior", flags 5)
	const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_CanCollide(
		"CanCollide", "Behavior", &PartInstance::getCanCollide, &PartInstance::setCanCollide, Reflection::PropertyDescriptor::STANDARD);
	// 00976164: event_Touched (initializer 007f4b70: SignalDesc ctor 0059ce10 with "Touched" 008331d4 and arg name "part" 0081c960)
	Reflection::SignalDesc<PartInstance, void(boost::shared_ptr<Instance>)> PartInstance::event_Touched("Touched", "part");
}
