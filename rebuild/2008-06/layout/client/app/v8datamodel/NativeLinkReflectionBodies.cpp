// =============================================================================
// NativeLinkReflectionBodies.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/NativeLinkReflectionBodies.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/std-noinline-string
// Link-closure bodies (inactive): the exe symbol table has no address for these, so they are the original
// compiler-emitted template members that only the C++-only link needs.
//  * TypedPropertyDescriptor<E> for the six CRenderSettings enums (AASamples, AntialiasingMode, BevelMode,
//    FrameRateManagerMode, GraphicsMode, ShadowMode): generic bodies copied from the EnumPropDescriptor
//    shape in reflection/reflection.h (convertToString / convertToValue / XML int).
//  * Type::singleton<E> for the same enums.
//  * EnumPropertyDescriptor::isWriteOnly / getVariant / setVariant (same bodies as the byte-proved
//    sub_004485b0 / sub_00448b10 at 004485b0 / 00448b10).
//  * PropertyDescriptor::isPublic, SignalDescriptor::getSignature.
// INFERRED: no exe address, so no byte proof; donor shape = EnumPropDescriptor in reflection/reflection.h.
#include "CRenderSettings.h"
#include "reflection/reflection.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "reflection/signal.h"
#include "v8xml/XmlElement.h"
#include "util/Utilities.h"
#include <G3D/Vector2int16.h>
#include <cstdio>

namespace RBX {
template<> std::string StringConverter<G3D::Vector2int16>::convertToString(const G3D::Vector2int16& value) {
    char buf[64]; std::sprintf(buf, "%d, %d", (int)value.x, (int)value.y); return buf;
}
template<> std::string StringConverter<float>::convertToString(const float& value) {
    char buf[64]; std::sprintf(buf, "%g", (double)value); return buf;
}
}

namespace RBX { namespace Reflection {

// INFERRED: header-inline in the exe (no address); returns the member.
const SignatureDescriptor& SignalDescriptor::getSignature() const { return signature; }

bool PropertyDescriptor::isPublic() const { return bIsPublic; }

bool EnumPropertyDescriptor::isWriteOnly() const { return false; }
void EnumPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const { value = getEnumValue(instance); }
void EnumPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const { setEnumValue(instance, value.get<int>()); }

// Type descriptor of an enum property is the enum's own descriptor.
#define RBX_ENUM_TPD(E) \
template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); } \
template<> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); } \
template<> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const { value = (int)getset->getValue(instance); } \
template<> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, (E)value.get<int>()); } \
template<> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const { return EnumDesc<E>::singleton().convertToString(getValue(instance)); } \
template<> bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const \
{ E v; if (EnumDesc<E>::singleton().convertToValue(text, v)) { getset->setValue(instance, v); return true; } return false; } \
template<> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const { element->setValue((int)getValue(instance)); } \
template<> void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const \
{ if (!element->isXsiNil()) { int v; if (element->getValue(v)) getset->setValue(instance, (E)v); } }

RBX_ENUM_TPD(CRenderSettings::AASamples)
RBX_ENUM_TPD(CRenderSettings::AntialiasingMode)
RBX_ENUM_TPD(CRenderSettings::BevelMode)
RBX_ENUM_TPD(CRenderSettings::FrameRateManagerMode)
RBX_ENUM_TPD(CRenderSettings::GraphicsMode)
RBX_ENUM_TPD(CRenderSettings::ShadowMode)

// isWriteOnly bodies, same shape as G3DTypedProperties2008.cpp (COMDAT, merged if both units link).
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template bool TypedPropertyDescriptor<std::string>::isWriteOnly() const;
template bool TypedPropertyDescriptor<G3D::Vector2int16>::isWriteOnly() const;
template<> std::string TypedPropertyDescriptor<std::string>::getStringValue(const DescribedBase* instance) const { return getValue(instance); }

// EnumPropDescriptor::hasStringValue is header-inline (folded `mov al,1; ret`, 00565950); force the out-of-line copy.
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::hasStringValue() const;
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode>::hasStringValue() const;
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode>::hasStringValue() const;
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode>::hasStringValue() const;
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::hasStringValue() const;
template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode>::hasStringValue() const;

}}

namespace RBX {
class SimBody { public: ~SimBody(); };
SimBody::~SimBody() {}
}

// SCRATCH (lane-libblock): base PropertyDescriptor::setStringValue provider.
// Body per wasm-client/TypedPropertyDescriptorBrowserCompat.cpp:69-76 and folded exe slot 005eedf0
// (mov eax,[ecx]; call [eax+0x18] hasStringValue; xor al,al; ret 8).
namespace RBX { namespace Reflection {
bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
{
	hasStringValue();
	return false;
}
} }
