// Reflection_object.cpp
// Core reflection descriptors: class root, member ownership and descriptor dictionaries.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/SpecialShape.h"
#include "reflection/PropertyRegistry.h"

namespace RBX
{
	namespace Reflection
	{
		ClassDescriptor::ClassDescriptor()
		    : Descriptor("<<<ROOT>>>"),
		      PropertyContainer(NULL),
		      SignalContainer(NULL),
		      FunctionContainer(NULL),
		      derivedClasses(),
		      base(NULL)
		{
		}

		// Reports whether the given class or one of its bases declares this member.
		bool MemberDescriptor::isMemberOf(const ClassDescriptor& classDescriptor) const
		{
			const ClassDescriptor* p = &classDescriptor;
			do
			{
				if (p == &owner)
					return true;
				p = p->getBase();
			} while (p != &ClassDescriptor::rootDescriptor());

			return false;
		}

		bool MemberDescriptor::isMemberOf(const DescribedBase* instance) const
		{
			return isMemberOf(instance->getDescriptor());
		}

// INFERRED: no address recorded yet for these three.

		bool ClassDescriptor::operator==(const ClassDescriptor& other) const
		{
			return this == &other;
		}

		bool ClassDescriptor::operator!=(const ClassDescriptor& other) const
		{
			return this != &other;
		}

		bool ClassDescriptor::lockedDown = false;

		// INFERRED: 0056ff60, the registry of all ClassDescriptors (accessor called for begin and again for end).
		// INFERRED: 004a7d00 once-init + 004a7ca0 accessor of the Descriptor registry.
	}

	namespace Network
	{
		static std::vector<Reflection::ClassDescriptor*>& registry(const Reflection::ClassDescriptor*)
		{
			return Reflection::allClassDescriptors();
		}

		static std::vector<Reflection::PropertyDescriptor*>& registry(const Reflection::PropertyDescriptor*)
		{
			boost::call_once(&Reflection::initPropertyRegistry, Reflection::propertyRegistryOnce);
			return Reflection::allPropertyDescriptors();
		}

		// Numbers every registered descriptor and works out how many bits an index needs.
		template<class Descriptor>
		DescriptorDictionaryBase<Descriptor>::DescriptorDictionaryBase()
		{
			typename std::vector<Descriptor*>::const_iterator iter = registry((const Descriptor*)0).begin();
			typename std::vector<Descriptor*>::const_iterator end = registry((const Descriptor*)0).end();
			for (; iter != end; iter++)
			{
				const Descriptor* key = *iter;
				dictionary[key] = (int)dictionary.size();
				unsigned int n = dictionary.size();
				int b = -1;
				if (n > 0)
				{
					do
					{
						n >>= 1;
						b++;
					} while (n > 0);
				}
				bits = b + 1;
			}
		}

		template<class Descriptor>
		DescriptorDictionary<Descriptor>::DescriptorDictionary()
		{
		}

		template DescriptorDictionary<Reflection::ClassDescriptor>::DescriptorDictionary();
		template DescriptorDictionary<Reflection::PropertyDescriptor>::DescriptorDictionary();
	}
}

#pragma float_control(precise, on, push)
// TypedPropertyDescriptor<T> virtual members for the enum and object-pointer property types whose `template class`
// instantiation emits only the vtable. Enum members go through EnumDesc<E>; pointer members forward to the getset
// and are inert for text/XML. No exe address is known.

namespace RBX { namespace Reflection {
#define RBX_ENUM_TPD(E)                                                                                                \
		template <> bool TypedPropertyDescriptor<E>::isWriteOnly() const { return getset->isWriteOnly(); }                 \
	template <> void TypedPropertyDescriptor<E>::getVariant(const DescribedBase* instance, Value& value) const         \
		{                                                                                                                  \
		value = (int)getset->getValue(instance);                                                                       \
		}                                                                                                                  \
	template <> void TypedPropertyDescriptor<E>::setVariant(DescribedBase* instance, const Value& value) const         \
		{                                                                                                                  \
		getset->setValue(instance, (E)value.get<int>());                                                               \
		}                                                                                                                  \
	template <> std::string TypedPropertyDescriptor<E>::getStringValue(const DescribedBase* instance) const            \
		{                                                                                                                  \
		return EnumDesc<E>::singleton().convertToString(getValue(instance));                                           \
		}                                                                                                                  \
	template <>                                                                                                        \
	bool TypedPropertyDescriptor<E>::setStringValue(DescribedBase* instance, const std::string& text) const            \
		{                                                                                                                  \
		E v;                                                                                                           \
		if (EnumDesc<E>::singleton().convertToValue(text, v))                                                          \
			{                                                                                                              \
			getset->setValue(instance, v);                                                                             \
			return true;                                                                                               \
			}                                                                                                              \
		return false;                                                                                                  \
		}                                                                                                                  \
	template <> void TypedPropertyDescriptor<E>::writeValue(const DescribedBase* instance, XmlElement* element) const  \
		{                                                                                                                  \
		element->setValue((int)getValue(instance));                                                                    \
		}                                                                                                                  \
	template <>                                                                                                        \
	void TypedPropertyDescriptor<E>::readValue(DescribedBase* instance, const XmlElement* element,                     \
											   IReferenceBinder& binder) const                                         \
		{                                                                                                                  \
		if (!element->isXsiNil())                                                                                      \
			{                                                                                                              \
			int v;                                                                                                     \
			if (element->getValue(v))                                                                                  \
				getset->setValue(instance, (E)v);                                                                      \
			}                                                                                                              \
		}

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

		// Type::singleton<T>: an enum property's Type is its EnumDesc; object pointers share the generic "Object"
		// reference type (INFERRED).
#define RBX_ENUM_TYPE(E) template<> const Type& Type::singleton<E>() { return EnumDesc<E>::singleton(); }
#define RBX_PTR_TYPE(P)                                                                                                \
		template <> const Type& Type::singleton<P>()                                                                       \
		{                                                                                                                  \
		static Type type("Object", typeid(P));                                                                         \
		return type;                                                                                                   \
		}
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
		}}
#pragma float_control(pop)
