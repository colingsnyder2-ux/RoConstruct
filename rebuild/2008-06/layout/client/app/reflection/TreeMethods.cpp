// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// One-build link TU (generated shape, link_autoresolve residue class "templates"): TypedPropertyDescriptor<T> virtual members for
// the enum and object-pointer property types whose `template class` instantiation in the layout sources emits only the vtable.
// Same bodies as OneBuildReflectionInst.cpp / NativeLinkReflectionBodies.cpp (RBX_ENUM_TPD): enum members go through
// EnumDesc<E>, pointer members forward to the getset and are inert for text/XML. No exe address is known: no byte proof.
#include "Network/NetworkSettings.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/PartInstance.h"
#include "util/Debug.h"
#include "util/NormalId.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"

namespace RBX { namespace Reflection {
#define RBX_ENUM_TPD(E) \
template<> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const { value = (int)getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, (E)value.get<int>()); } \
template<> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const { return EnumDesc<E>::singleton().convertToString(getValue(instance)); } \
template<> bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const \
{ E v; if (EnumDesc<E>::singleton().convertToValue(text, v)) { getset->setValue(instance, v); return true; } return false; } \
template<> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const { element->setValue((int)getValue(instance)); } \
template<> void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const \
{ if (!element->isXsiNil()) { int v; if (element->getValue(v)) getset->setValue(instance, (E)v); } }

#define RBX_PTR_TPD(P) \
template<> bool TypedPropertyDescriptor<P>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<P>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<P>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<P>()); } \
template<> std::string TypedPropertyDescriptor<P>::getStringValue(const DescribedBase*) const { return std::string(); } \
template<> bool TypedPropertyDescriptor<P>::setStringValue(DescribedBase*, const std::string&) const { return false; } \
template<> void TypedPropertyDescriptor<P>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const {} \
template<> void TypedPropertyDescriptor<P>::writeValue(const DescribedBase*, XmlElement*) const {}

RBX_ENUM_TPD(Controller::ControllerType)
RBX_ENUM_TPD(DebugSettings::ErrorReporting)
RBX_ENUM_TPD(Debugable::AssertAction)
RBX_ENUM_TPD(Feature::InOut)
RBX_ENUM_TPD(Feature::LeftRight)
RBX_ENUM_TPD(Feature::TopBottom)
RBX_ENUM_TPD(NetworkSettings::PhysicsReceiveMethod)
RBX_ENUM_TPD(NetworkSettings::PhysicsSendMethod)
RBX_ENUM_TPD(NormalId)
RBX_ENUM_TPD(SpecialShape::MeshType)

#undef RBX_ENUM_TPD
#undef RBX_PTR_TPD

// Type::singleton<T>: an enum property's Type is its EnumDesc (same as OneBuildReflectionInst.cpp's BinType); object
// pointers share the generic "Object" reference type (INFERRED, same shape as Type::singleton<ModelInstance*>).
#define RBX_ENUM_TYPE(E) template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); }
#define RBX_PTR_TYPE(P) template<> const Type& Type::singleton<P>() { static Type type("Object", typeid(P)); return type; }
RBX_ENUM_TYPE(Controller::ControllerType)
RBX_ENUM_TYPE(DebugSettings::ErrorReporting)
RBX_ENUM_TYPE(Debugable::AssertAction)
RBX_ENUM_TYPE(Feature::InOut)
RBX_ENUM_TYPE(Feature::LeftRight)
RBX_ENUM_TYPE(Feature::TopBottom)
RBX_ENUM_TYPE(NetworkSettings::PhysicsReceiveMethod)
RBX_ENUM_TYPE(NetworkSettings::PhysicsSendMethod)
RBX_ENUM_TYPE(NormalId)
RBX_ENUM_TYPE(SpecialShape::MeshType)
RBX_PTR_TYPE(Hole*)
RBX_PTR_TYPE(Instance*)
RBX_PTR_TYPE(PartInstance*)
#undef RBX_ENUM_TYPE
#undef RBX_PTR_TYPE

}}
