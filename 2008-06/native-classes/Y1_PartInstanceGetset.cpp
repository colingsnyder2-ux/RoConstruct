// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
// Out-of-line PropDescriptor<PartInstance, T>::getset instances (explicit instantiation keeps the out-of-line copy while the
// GetSetImpl constructor inlines): PartType 0059a5e0, FormFactor 0059a820 (sibling PartInstancePropCtors.cpp forces the
// EnumPropDescriptor constructors). Inactive.
#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"

namespace RBX { namespace Reflection {
	typedef bool (PartInstance::*Y1B)() const;
	template std::auto_ptr<PropDescriptor<PartInstance, Part::PartType>::GetSet>
		PropDescriptor<PartInstance, Part::PartType>::getset<Part::PartType (PartInstance::*)() const, void (PartInstance::*)(Part::PartType)>(
			Part::PartType (PartInstance::*)() const, void (PartInstance::*)(Part::PartType));
	template std::auto_ptr<PropDescriptor<PartInstance, PartInstance::FormFactor>::GetSet>
		PropDescriptor<PartInstance, PartInstance::FormFactor>::getset<PartInstance::FormFactor (PartInstance::*)() const, void (PartInstance::*)(PartInstance::FormFactor)>(
			PartInstance::FormFactor (PartInstance::*)() const, void (PartInstance::*)(PartInstance::FormFactor));
	template std::auto_ptr<PropDescriptor<PartInstance, G3D::CoordinateFrame>::GetSet>
		PropDescriptor<PartInstance, G3D::CoordinateFrame>::getset<const G3D::CoordinateFrame& (PartInstance::*)() const, void (PartInstance::*)(const G3D::CoordinateFrame&)>(
			const G3D::CoordinateFrame& (PartInstance::*)() const, void (PartInstance::*)(const G3D::CoordinateFrame&));
} }
