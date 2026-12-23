// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Hopper.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"
#include "RefPropDescriptorMembers.impl.h"
#include "RefPropDescriptorRefIO.impl.h"

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: ModelInstance* is a reference-typed value; the Type is the generic "Object" type of the reference family
		template<>
		const Type& Type::singleton<ModelInstance*>()
		{
			static Type type("Object", typeid(ModelInstance*));
			return type;
		}

		// Enum type descriptor of an enum property is the enum's own descriptor (same as NativeLinkReflectionBodies.cpp).
		template<>
		const Type& Type::singleton<HopperBin::BinType>()
		{
			return EnumDesc<HopperBin::BinType>::singleton();
		}

// Enum-valued, same bodies as the RBX_ENUM_TPD macro of NativeLinkReflectionBodies.cpp.
#define E HopperBin::BinType

		template<>
		bool TypedPropertyDescriptor<E>::isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		template<>
		void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = (int)getset->getValue(instance);
		}

		template<>
		void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const
		{
			getset->setValue(instance, (E)value.get<int>());
		}

		template<>
		std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const
		{
			return EnumDesc<E>::singleton().convertToString(getValue(instance));
		}

		template<>
		bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			E v;
			if (EnumDesc<E>::singleton().convertToValue(text, v))
			{
				getset->setValue(instance, v);
				return true;
			}
			return false;
		}

		template<>
		void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue((int)getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<E>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int v;
				if (element->getValue(v))
					getset->setValue(instance, (E)v);
			}
		}

#undef E

		template void RefPropDescriptor<Network::Players, Network::Player>::readValue(
		    DescribedBase*, const XmlElement*, IReferenceBinder&) const;
		template void RefPropDescriptor<Network::Players, Network::Player>::writeValue(
		    const DescribedBase*, XmlElement*) const;
		template bool RefPropDescriptor<Network::Players, Network::Player>::isReadOnly() const;
		template bool RefPropDescriptor<Network::Players, Network::Player>::equalValues(
		    const DescribedBase*, const DescribedBase*) const;
	}
}
