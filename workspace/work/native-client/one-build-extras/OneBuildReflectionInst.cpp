// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// One-build link TU: reflection template members the exe emitted but no layout/native unit defines (startup-fatal
// unresolved symbols, out/one-build/startup-need.json). No exe address is known for these, so no byte proof.
//    NetworkPlayer.cpp / Hopper.cpp only emit the vtable; reflection/property.h declares these bodies).
//  * Type::singleton<ModelInstance*> / <HopperBin::BinType>.
//  * RefPropDescriptor<Players, Player> isReadOnly / equalValues / readValue / writeValue, taken from the shared
//    RefPropDescriptorMembers.cpp / RefPropDescriptorRefIO.cpp template bodies (same shape as <Instance, Instance>).
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Hopper.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"
#include "../../../../../rebuild/2008-06/native-classes/RefPropDescriptorMembers.cpp"
#include "../../../../../rebuild/2008-06/native-classes/RefPropDescriptorRefIO.cpp"

namespace RBX { namespace Reflection {

template void RefPropDescriptor<Network::Players, Network::Player>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
template void RefPropDescriptor<Network::Players, Network::Player>::writeValue(const DescribedBase*, XmlElement*) const;
template bool RefPropDescriptor<Network::Players, Network::Player>::isReadOnly() const;
template bool RefPropDescriptor<Network::Players, Network::Player>::equalValues(const DescribedBase*, const DescribedBase*) const;

// INFERRED: ModelInstance* is a reference-typed value; the Type is the generic "Object" type of the reference family
// (same name/typeid shape as Type::singleton<shared_ptr<DescribedBase> > 0056ca70).
template<> const Type& Type::singleton<ModelInstance*>()
{
	static Type type("Object", typeid(ModelInstance*));
	return type;
}
// Enum type descriptor of an enum property is the enum's own descriptor (same as NativeLinkReflectionBodies.cpp).
template<> const Type& Type::singleton<HopperBin::BinType>() { return EnumDesc<HopperBin::BinType>::singleton(); }


// Enum-valued, same bodies as the RBX_ENUM_TPD macro of NativeLinkReflectionBodies.cpp.
#define E HopperBin::BinType
template<> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); }
template<> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const { value = (int)getset->getValue(instance); }
template<> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, (E)value.get<int>()); }
template<> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const { return EnumDesc<E>::singleton().convertToString(getValue(instance)); }
template<> bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const
{ E v; if (EnumDesc<E>::singleton().convertToValue(text, v)) { getset->setValue(instance, v); return true; } return false; }
template<> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const { element->setValue((int)getValue(instance)); }
template<> void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{ if (!element->isXsiNil()) { int v; if (element->getValue(v)) getset->setValue(instance, (E)v); } }
#undef E

}}
