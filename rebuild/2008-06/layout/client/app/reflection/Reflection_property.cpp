// Reflection_property.cpp
// Reflection: registry of enum descriptors and the Type singletons for property value types.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "Network/Players.h"
#include "v8datamodel/Hopper.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"
#include "CRenderSettings.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Tool.h"
#include "util/Sound.h"

namespace RBX
{
	namespace Reflection
	{
		std::vector<const EnumDescriptor*>& EnumDescriptor::allEnums()
		{
			static std::vector<const EnumDescriptor*> enums;
			return enums;
		}

		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsBegin()
		{
			return allEnums().begin();
		}

		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsEnd()
		{
			return allEnums().end();
		}

		std::map<const Name*, const EnumDescriptor*>& EnumDescriptor::allEnumsByName()
		{
			static std::map<const Name*, const EnumDescriptor*> enums;
			return enums;
		}

		EnumDescriptor::EnumDescriptor(const char* typeName, const type_info& type)
		    : Type(typeName, type, "token"), allItems(), enumCount(0), enumCountMSB(0)
		{
			allEnums().push_back(this);
			allEnumsByName()[&name] = this;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		template <>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		template <>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		template <>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		template <>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		template <>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		template <>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		template <>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}

		template <>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}

		// Serializes the property to an XML element, returning null if it may not be written.
		XmlElement* PropertyDescriptor::write(const DescribedBase* instance, bool ignoreWriteProtection) const
		{
			if (!ignoreWriteProtection)
			{
				if (isReadOnly())
				{
					return NULL;
				}

				if (!canStreamWrite())
				{
					return NULL;
				}
			}

			XmlElement* element = new XmlElement(type.tag);

			element->addAttribute<const RBX::Name*>(name_name, &name);

			writeValue(instance, element);

			return element;
		}

		PropertyDescriptor::PropertyDescriptor(ClassDescriptor& classDescriptor, const Type& type, const char* name,
		    const char* category, Functionality flags)
		    : MemberDescriptor(classDescriptor, name, category),
		      bIsPublic(flags & UI),
		      bCanStreamWrite((flags & STREAMING) >> 2),
		      type(type)
		{
			classDescriptor.PropertyContainer::declare(this);
		}

		EnumDescriptor::~EnumDescriptor()
		{
			allEnums().erase(std::find(allEnums().begin(), allEnums().end(), this));
		}

		std::string PropertyDescriptor::getStringValue(const DescribedBase* instance) const
		{
			hasStringValue();
			return std::string("");
		}

		// INFERRED: ModelInstance* is a reference-typed value; the Type is the generic "Object" type of the reference
		// family
		template <>
		const Type& Type::singleton<ModelInstance*>()
		{
			static Type type("Object", typeid(ModelInstance*));
			return type;
		}

		// An enum property's type descriptor is the enum's own descriptor.
		template <>
		const Type& Type::singleton<HopperBin::BinType>()
		{
			return EnumDesc<HopperBin::BinType>::singleton();
		}
	}

	template <>
	std::string StringConverter<G3D::Vector2int16>::convertToString(const G3D::Vector2int16& value)
	{
		std::string result = StringConverter<int>::convertToString(value.x);
		result += ", ";
		result += StringConverter<int>::convertToString(value.y);
		return result;
	}

	namespace Reflection
	{
		// INFERRED: header-inline in the exe (no address); returns the member.
		const SignatureDescriptor& SignalDescriptor::getSignature() const
		{
			return signature;
		}

		bool PropertyDescriptor::isPublic() const
		{
			return bIsPublic;
		}

		bool EnumPropertyDescriptor::isWriteOnly() const
		{
			return false;
		}
		void EnumPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = getEnumValue(instance);
		}
		void EnumPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const
		{
			setEnumValue(instance, value.get<int>());
		}
	}

	SimBody::~SimBody() {}

	namespace Reflection
	{
		bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

// INFERRED: generates the dynamic atexit destructor.

		void PropertyDescriptor::read(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			readValue(instance, element, binder);
		}
	}
}

#include "reflection/property.h"
#include "script/ThreadRef.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<const PropertyDescriptor*>()
		{
			static Type type("Property", typeid(const PropertyDescriptor*));
			return type;
		}

		template<>
		const Type& Type::singleton<Lua::FunctionRef>()
		{
			static Type type("Function", typeid(Lua::FunctionRef));
			return type;
		}

		template<>
		const Type& Type::singleton<void>()
		{
			static Type type("void", typeid(void));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::CoordinateFrame>()
		{
			static Type type("CoordinateFrame", typeid(G3D::CoordinateFrame));
			return type;
		}

		Value::Value() : _type(&Type::singleton<void>()) {}

		SignatureDescriptor::SignatureDescriptor() : resultType(&Type::singleton<void>()) {}

		void SignatureDescriptor::addArgument(const Name& name, const Type& type, const Value& defaultValue)
		{
			Item item = {&name, &type, defaultValue};
			arguments.push_back(item);
		}
	}
}

inline CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner) : grid(owner)
{
	addClass(&descriptor->owner);
}
