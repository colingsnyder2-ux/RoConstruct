// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "CRenderSettings.h"
#include "reflection/reflection.h"
#include "reflection/signal.h"
#include "v8xml/XmlElement.h"
#include "util/Utilities.h"
#include <G3D/Vector2int16.h>
#include <cstdio>

namespace RBX
{
	namespace Reflection
	{
		void EnumPropertyDescriptor::sub_004485b0(const DescribedBase* instance, Value& value) const
		{
			value = getEnumValue(instance);
		}

	}
}

namespace RBX
{
	template<> std::string StringConverter<G3D::Vector2int16>::convertToString(const G3D::Vector2int16& value) {
		char buf[64]; std::sprintf(buf, "%d, %d", (int)value.x, (int)value.y); return buf;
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

		template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
		template bool TypedPropertyDescriptor<std::string>::isWriteOnly() const;
		template bool TypedPropertyDescriptor<G3D::Vector2int16>::isWriteOnly() const;

		// Explicit instantiations: they give this file the same symbols as the original object,
		// where other files used them. Likely removable once the whole client links and those users exist.
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode>::hasStringValue() const;
		template bool EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode>::hasStringValue() const;

}}

namespace RBX
{
	class SimBody { public: ~SimBody(); };
	SimBody::~SimBody() {}
}

namespace RBX { namespace Reflection {
		bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}
	} }
