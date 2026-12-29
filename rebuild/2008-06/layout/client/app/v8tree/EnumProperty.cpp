// EnumProperty.cpp
// Enum property descriptors, GUID registry, and network value streaming.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MeshId.h"
#include "util/Sound.h"
#include "script/LuaEnumBridge.h"

#include "v8datamodel/Clothing.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Teams.h"
#include "script/ScriptContext.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/FlagStandService.h"
#include "v8tree/ServiceFind.h"
namespace boost
{
	template <>
	G3D::Vector3 any_cast<G3D::Vector3>(const any&);
}

namespace RBX
{
	namespace Reflection
	{
		// Converts a stored value to a string.
		template <>
		std::string& Value::convert<std::string>()
		{
			if (isType<bool>())
			{
				value = StringConverter<bool>::convertToString(cast<bool>());
				_type = &Type::singleton<bool>();
			}
			if (isType<int>())
			{
				value = StringConverter<int>::convertToString(cast<int>());
				_type = &Type::singleton<int>();
			}
			if (isType<float>())
			{
				value = StringConverter<float>::convertToString(cast<float>());
				_type = &Type::singleton<float>();
			}
			if (isType<double>())
			{
				value = StringConverter<double>::convertToString(cast<double>());
				_type = &Type::singleton<double>();
			}
			if (isType<G3D::Vector3>())
			{
				value = StringConverter<G3D::Vector3>::convertToString(
				    boost::any_cast<G3D::Vector3>(static_cast<const boost::any&>(value)));
				_type = &Type::singleton<G3D::Vector3>();
			}
			std::string* result = boost::any_cast<std::string>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to std::string");
			return *result;
		}

		template <>
		std::string TypedPropertyDescriptor<bool>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<bool>::convertToString(getValue(instance));
		}

		// Parses text into a boolean property.
		template <>
		bool TypedPropertyDescriptor<bool>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			bool value;
			if (StringConverter<bool>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		std::string TypedPropertyDescriptor<float>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<float>::convertToString(getValue(instance));
		}

		template <>
		std::string TypedPropertyDescriptor<int>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<int>::convertToString(getValue(instance));
		}

		// Parses text into an integer property.
		template <>
		bool TypedPropertyDescriptor<int>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			int value;
			if (StringConverter<int>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Parses text into a vector property.
		template <>
		bool TypedPropertyDescriptor<G3D::Vector3>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			G3D::Vector3 value;
			if (StringConverter<G3D::Vector3>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		std::string TypedPropertyDescriptor<G3D::Vector2int16>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Vector2int16>::convertToString(getValue(instance));
		}

		// Loads a float property from XML.
		template <>
		void TypedPropertyDescriptor<float>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				float value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template <>
		void TypedPropertyDescriptor<float>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template <>
		void TypedPropertyDescriptor<bool>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template <>
		void TypedPropertyDescriptor<int>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// Loads a brick colour property from XML as its number.
		template <>
		void TypedPropertyDescriptor<BrickColor>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				int value;
				if (element->getValue(value))
					setValue(instance, BrickColor(value));
			}
		}

		template <>
		void TypedPropertyDescriptor<BrickColor>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance).asInt());
		}

		template <>
		inline bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			const float value = getValue(a);
			return getValue(b) == value;
		}

		// Loads a string property from XML.
		template <>
		void TypedPropertyDescriptor<std::string>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				std::string value;
				if (element->getValue(value))
				{
					setValue(instance, value);
				}
			}
		}

		template <>
		void TypedPropertyDescriptor<std::string>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template <>
		bool TypedPropertyDescriptor<std::string>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			setValue(instance, text);
			return true;
		}

		// Loads a vector property from its X, Y and Z child elements.
		template <>
		void TypedPropertyDescriptor<G3D::Vector3>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				if (const XmlElement* X = element->findFirstChildByTag(tag_X))
				{
					const XmlElement* Y = element->findFirstChildByTag(tag_Y);
					const XmlElement* Z = element->findFirstChildByTag(tag_Z);

					G3D::Vector3 value;

					X->getValue(value.x);
					Y->getValue(value.y);
					Z->getValue(value.z);

					setValue(instance, value);
				}
			}
		}

		template <>
		const Type& Type::singleton<DescribedBase*>()
		{
			static Type type("Object", typeid(DescribedBase*));
			return type;
		}

		template <>
		std::string TypedPropertyDescriptor<G3D::Color3>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<G3D::Color3>::convertToString(getValue(instance));
		}

		// Parses text into a colour property.
		template <>
		bool TypedPropertyDescriptor<G3D::Color3>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			G3D::Color3 value;
			if (StringConverter<G3D::Color3>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		std::string TypedPropertyDescriptor<ContentId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<ContentId>::convertToString(getValue(instance));
		}

		// Parses text into a content ID property.
		template <>
		bool TypedPropertyDescriptor<ContentId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			ContentId value;
			if (StringConverter<ContentId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		// Parses text into a texture ID property.
		template <>
		bool TypedPropertyDescriptor<TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			TextureId value;
			if (StringConverter<TextureId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		std::string TypedPropertyDescriptor<MeshId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<MeshId>::convertToString(getValue(instance));
		}

		// Parses text into a mesh ID property.
		template <>
		bool TypedPropertyDescriptor<MeshId>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			MeshId value;
			if (StringConverter<MeshId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		std::string TypedPropertyDescriptor<Soundscape::SoundId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<Soundscape::SoundId>::convertToString(getValue(instance));
		}

		// Parses text into a sound ID property.
		template <>
		bool TypedPropertyDescriptor<Soundscape::SoundId>::setStringValue(
		    DescribedBase* instance, const std::string& text) const
		{
			Soundscape::SoundId value;
			if (StringConverter<Soundscape::SoundId>::convertToValue(text, value))
			{
				getset->setValue(instance, value);
				return true;
			}
			return false;
		}

		template <>
		void TypedPropertyDescriptor<G3D::Color3>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			G3D::Color3uint8 color(getValue(instance));
			element->setValue((unsigned)(0xff000000 + (color.r << 16) + (color.g << 8) + color.b));
		}

		// Loads a colour from a packed integer or from R, G and B child elements.
		template <>
		void TypedPropertyDescriptor<G3D::Color3>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				unsigned packed;
				if (element->getValue(packed))
				{
					G3D::Color3uint8 bytes;
					bytes.r = (unsigned char)(packed >> 16);
					bytes.g = (unsigned char)(packed >> 8);
					bytes.b = (unsigned char)packed;
					G3D::Color3 value(bytes);
					getset->setValue(instance, value);
				}
				else
				{
					const XmlElement* R = element->findFirstChildByTag(tag_R);
					const XmlElement* G = element->findFirstChildByTag(tag_G);
					const XmlElement* B = element->findFirstChildByTag(tag_B);
					G3D::Color3 legacy;
					R->getValue(legacy.r);
					G->getValue(legacy.g);
					B->getValue(legacy.b);
					getset->setValue(instance, legacy);
				}
			}
		}

		// Loads a content ID property from XML.
		template <>
		void TypedPropertyDescriptor<ContentId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		// Loads a texture ID property from XML.
		template <>
		void TypedPropertyDescriptor<TextureId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId contentId;
				if (element->getValue(contentId))
				{
					TextureId value(contentId);
					getset->setValue(instance, value);
				}
			}
		}

		// Loads a mesh ID property from XML.
		template <>
		void TypedPropertyDescriptor<MeshId>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				ContentId contentId;
				if (element->getValue(contentId))
				{
					MeshId value(contentId);
					getset->setValue(instance, value);
				}
			}
		}

		// Converts a stored value to an instance pointer.
		template <>
		boost::shared_ptr<Instance>& Value::convert<boost::shared_ptr<Instance> >()
		{
			if (isType<void>())
			{
				value = boost::shared_ptr<Instance>();
				_type = &Type::singleton<boost::shared_ptr<Instance> >();
			}
			if (isType<boost::shared_ptr<DescribedBase> >())
			{
				boost::shared_ptr<DescribedBase>* base = boost::any_cast<boost::shared_ptr<DescribedBase> >(&value);
				if (base)
				{
					Instance* instance = dynamic_cast<Instance*>(base->get());
					if (!instance)
						throw std::runtime_error("Unable to cast value to Object");

					value = shared_from(instance);
				}
				else
				{
					value = boost::shared_ptr<Instance>();
				}

				_type = &Type::singleton<boost::shared_ptr<Instance> >();
			}

			boost::shared_ptr<Instance>* val = boost::any_cast<boost::shared_ptr<Instance> >(&value);
			if (!val)
				throw std::runtime_error("Unable to cast value to Object");

			return *val;
		}

		// Converts a stored number to float.
		template <>
		float& Value::convert<float>()
		{
			if (isType<int>())
			{
				value = (float)boost::any_cast<int>(value);
				_type = &Type::singleton<float>();
			}
			if (isType<double>())
			{
				value = (float)boost::any_cast<double>(value);
				_type = &Type::singleton<float>();
			}
			if (isType<bool>())
			{
				value = (float)(int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<float>();
			}
			return genericConvert<float>();
		}
	}
}

namespace boost
{
	template <>
	shared_ptr<RBX::Reflection::DescribedBase> __cdecl static_pointer_cast<RBX::Reflection::DescribedBase,
	    RBX::Instance>(const shared_ptr<RBX::Instance>& r)
	{
		return shared_ptr<RBX::Reflection::DescribedBase>(r, boost::detail::static_cast_tag());
	}
}

namespace RBX
{
	namespace Reflection
	{
		// Converts a stored value to a reflected object pointer.
		template <>
		boost::shared_ptr<DescribedBase>& Value::convert<boost::shared_ptr<DescribedBase> >()
		{
			typedef boost::shared_ptr<DescribedBase> Shared;
			typedef boost::shared_ptr<Instance> SourceShared;
			if (isType<void>())
			{
				value = Shared();
				_type = &Type::singleton<Shared>();
			}
			if (isType<SourceShared>())
			{
				SourceShared* source = boost::any_cast<SourceShared>(&value);
				if (source)
					value = boost::static_pointer_cast<DescribedBase>(*source);
				else
					value = Shared();
				_type = &Type::singleton<Shared>();
			}
			Shared* result = boost::any_cast<Shared>(&value);
			if (!result)
				throw std::runtime_error("Unable to cast value to Object");
			return *result;
		}

		template <>
		std::string TypedPropertyDescriptor<TextureId>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<TextureId>::convertToString(getValue(instance));
		}

		template <>
		void TypedPropertyDescriptor<Soundscape::SoundId>::writeValue(
		    const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template <>
		inline bool TypedPropertyDescriptor<std::string>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template <>
		inline bool TypedPropertyDescriptor<TextureId>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template <>
		inline bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template <>
		inline bool TypedPropertyDescriptor<G3D::Vector3>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		// Registers the face names for part surfaces.
		template <>
		EnumDesc<NormalId>::EnumDesc() : EnumDescriptor("NormalId", typeid(NormalId))
		{
			addPair(NORM_Y, "Top");
			addPair(NORM_Y_NEG, "Bottom");
			addPair(NORM_Z, "Back");
			addPair(NORM_Z_NEG, "Front");
			addPair(NORM_X, "Right");
			addPair(NORM_X_NEG, "Left");
		}
	}

	namespace Lua
	{
		// Formats an enum item as "Enum.Type.Name" for Lua tostring.
		template <>
		int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
		{
			std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
			lua_pushstring(L, name.c_str());
			return 1;
		}
	}
}

// Returns the registered service with a class name, or null.
boost::shared_ptr<RBX::Instance> RBX::ServiceProvider::findServiceByClassName(const Name& name) const
{
	std::map<const Name*, boost::shared_ptr<Instance> >::const_iterator it = serviceMap.find(&name);
	if (it != serviceMap.end())
		return it->second;
	return boost::shared_ptr<Instance>();
}

namespace RBX
{
	ServiceRemoving::ServiceRemoving(const ServiceRemoving& other) : service(other.service) {}

	ServiceAdded::ServiceAdded(const ServiceAdded& other) : service(other.service) {}

	// Registers a newly added service by class name and notifies listeners.
	void ServiceProvider::onChildAdded(Instance* child) // 00572ca0 (272 B)
	{
		if (dynamic_cast<Service*>(child))
		{
			// The argument (getNullName) is evaluated before the object.
			if (child->getClassName() != Name::getNullName())
				serviceMap[&child->getClassName()] = shared_from(child);
			Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded(child));
		}
	}

	// Notifies listeners when a registered service is being removed.
	void ServiceProvider::onChildRemoving(Instance* child) // 00572b40 (120 B)
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = serviceMap.find(&child->getClassName());
		if (iter != serviceMap.end())
			Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving(child));
	}

	// Finds the service provider above a context and returns or creates the named service.
	Instance* ServiceProvider::create(Instance* context, const Name& name)
	{
		ServiceProvider* provider = NULL;
		for (Instance* item = context; item != NULL; item = item->getParent())
		{
			provider = dynamic_cast<ServiceProvider*>(item);
			if (provider)
				break;
		}
		if (!provider)
			return NULL;

		boost::shared_ptr<Instance> child = provider->createChild(name);
		if (child)
			child->setParent(provider);

		return child.get();
	}

	// Script entry for GetService that throws on an unknown class name.
	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassNameString(std::string className)
	{
		const Name& name = Name::lookup(className);
		if (&Name::getNullName() == &name)
			throw std::runtime_error(G3D::format("'%s' is not a valid Service name", className.c_str()));
		return shared_from(create(this, name));
	}

	// Tells a new listener about every service that already exists.
	void ServiceProvider::onAddListener(Listener<ServiceProvider, ServiceAdded>* listener) const
	{
		// The 2008 Instance exposes the CopyOnWrite children member (+0x108) in place of the 2007 getChildren().
		if (children)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = children->begin(); iter != end;
			    ++iter)
			{
				if (dynamic_cast<Service*>(iter->get()))
				{
					Notifier<ServiceProvider, ServiceAdded>::raise(iter->get(), listener);
				}
			}
		}
	}

	void ServiceProvider::clearServices() // 00572db0 (129 B)
	{
		serviceArray.clear();
		serviceMap.clear();
	}

	// Walks up the parents to find the service provider.
	const ServiceProvider* ServiceProvider::findServiceProvider(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider;
			context = context->getParent();
		}
		return NULL;
	}

	// INFERRED: Workspace has no default constructor (Workspace(IDataState*)); create<Workspace>() can only find the
	// existing one.
	template<>
	Workspace* ServiceProvider::create<Workspace>() const
	{
		return find<Workspace>();
	}

	bool ServiceProvider::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Service*>(instance) != NULL;
	}

	template<>
	inline const Name& Name::doDeclare<sChangeHistoryService>()
	{
		static const Name& name = declare(RBX::sChangeHistoryService, -1);
		return name;
	}

	const char sServiceProvider[] = "ServiceProvider";

	void ServiceProvider::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);
		instance->onServiceProvider(NULL, this);
	}

	void ServiceProvider::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		instance->onServiceProvider(this, NULL);
		Instance::onDescendentRemoving(instance);
	}

	// Returns the existing service of that class, or constructs a new instance.
	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className)
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}

	size_t ServiceProvider::newIndex()
	{
		static size_t index = 0xffffffff;
		return InterlockedIncrement(reinterpret_cast<LONG*>(&index));
	}

	Reflection::BoundFuncDesc<ServiceProvider, boost::shared_ptr<Instance>(std::string), 1>
	    ServiceProvider::func_service(&ServiceProvider::findServiceByClassNameString, "service", "name",
	        Reflection::FunctionDescriptor::NeedTrustedCaller);
	Reflection::BoundFuncDesc<ServiceProvider, boost::shared_ptr<Instance>(std::string), 1>
	    ServiceProvider::func_GetService(&ServiceProvider::findServiceByClassNameString, "GetService", "name",
	        Reflection::FunctionDescriptor::NeedTrustedCaller);

	// Deletes all registered verbs.
	VerbContainer::~VerbContainer()
	{
		while (verbs.begin() != verbs.end())
		{
			delete verbs.begin()->second;
		}
	}

	Verb* VerbContainer::getVerb(std::string name)
	{
		return getVerb(Name::lookup(name));
	}

	// Finds a verb by name here or in a parent container.
	Verb* VerbContainer::getVerb(const Name& name)
	{
		if (Name::getNullName() == name)
			return NULL;

		std::map<const Name*, Verb*>::iterator iter = verbs.find(&name);

		if (iter != verbs.end())
			return iter->second;

		if (!parent)
			return NULL;

		return parent->getVerb(name);
	}
}

RBX::Verb::~Verb()
{
	if (container)
		container->verbs.erase(&name);
}

RBX::VerbContainer::VerbContainer(VerbContainer* parent) : parent(parent) {}

void RBX::VerbContainer::setVerbParent(VerbContainer* parent)
{
	this->parent = parent;
}

RBX::Verb::Verb(VerbContainer* container, std::string name)
    : name(Name::declare(name.c_str(), -1)),
      container(container)
{
	container->verbs[&this->name] = this;
}

#include "util/Streaming.h"
#include "v8datamodel/BrickColor.h"
#include <BitStream.h>
#include <StringCompressor.h>
#include <G3D/vectorMath.h>
#include "util/Math.h"
#include "util/Quaternion.h"
#include "Network/IdSerializer.h"
#include "util/GuidItemRegistry.h"

namespace RBX
{
	namespace Network
	{
		// Writes an enum property using only as many bits as needed.
		void serializeEnum(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			const Reflection::EnumPropertyDescriptor& prop =
			    static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = prop.getIndexValue(property.getInstance());
			bitStream.WriteBits((unsigned char*)&value, static_cast<int>(prop.enumDescriptor.getEnumCountMSB()) + 1);
		}

		// Reads an enum property written that way.
		void deserializeEnum(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			const Reflection::EnumPropertyDescriptor& prop =
			    static_cast<const Reflection::EnumPropertyDescriptor&>(property.getDescriptor());
			int value = 0;
			if (!bitStream.ReadBits((unsigned char*)&value, static_cast<int>(prop.enumDescriptor.getEnumCountMSB()) + 1))
				throw std::runtime_error("deserializeEnum failed");
			if (property.getInstance())
				prop.setIndexValue(property.getInstance(), value);
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value)
		{
			stream.Write(value);
			return stream;
		}

		// Reads a bool, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, bool& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> bool failed");
			return stream;
		}

		bool brickEq(float a, float b)
		{
			return a == b || fabs(a - b) <= 0.0005f;
		}

		// Checks a position lies on the brick grid in range and returns its packed coordinates.
		static bool isBrickLocation(const G3D::Vector3& v, short& x, unsigned short& y, short& z)
		{
			if (v.x >= 512.0f)
				return false;

			if (v.x <= -512.0f)
				return false;

			if (v.z >= 512.0f)
				return false;

			if (v.z <= -512.0f)
				return false;

			if (v.y >= 204.8f)
				return false;

			if (v.y < 0.0f)
				return false;

			float dx = v.x * 2.0f;
			x = static_cast<short>(dx);

			if (static_cast<float>(x) != dx)
				return false;

			float dz = v.z * 2.0f;
			z = static_cast<short>(dz);

			if (static_cast<float>(z) != dz)
				return false;

			float dy = v.y * 10.0f;
			y = static_cast<unsigned short>(dy);

			return brickEq(static_cast<float>(y), dy);
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value)
		{
			stream.Write(value);
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value)
		{
			stream.Write(value);
			return stream;
		}

		// Reads a long, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> long failed");
			return stream;
		}

		// Reads an int, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> int failed");
			return stream;
		}

		// Reads an unsigned int, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> size_t failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value)
		{
			stream.Write(value);
			return stream;
		}

		// Reads a byte, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> unsigned char failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value)
		{
			stream.Write(value);
			return stream;
		}

		// Reads a float, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, float& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> float failed");
			return stream;
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value)
		{
			stream.Write(value);
			return stream;
		}

		// Reads a double, throwing on failure.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, double& value)
		{
			if (!stream.Read(value))
				throw std::runtime_error("BitStream >> double failed");
			return stream;
		}

		// Writes a length prefixed compressed string.
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value)
		{
			if (value.size() > 200000)
				throw std::runtime_error("BitStream string write: String too long");
			stream.Write(static_cast<unsigned>(value.size()));
			stringCompressor->EncodeString(value.c_str(), static_cast<int>(value.size()) + 1, &stream);
			return stream;
		}

		// Reads a length prefixed compressed string.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value)
		{
			unsigned int strSize;
			if (!stream.Read(strSize))
				throw std::runtime_error("BitStream >> std::string: failed to read length");
			if (strSize > 200000)
				throw std::runtime_error("BitStream >> std::string: Bad string length");

			char* strBuf = (char*)_alloca(strSize + 1);
			stringCompressor->DecodeString(strBuf, strSize + 1, &stream);
			value = strBuf;
			return stream;
		}

		// Writes a position compactly if on the brick grid, else in full.
		void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value)
		{
			short x;
			unsigned short y;
			short z;

			if (isBrickLocation(value, x, y, z))
			{
				stream.Write(true);
				stream.WriteBits((unsigned char*)&x, 11);
				stream.WriteBits((unsigned char*)&y, 11);
				stream.WriteBits((unsigned char*)&z, 11);
			}
			else
			{
				stream.Write(false);
				stream.Write(value.x);
				stream.Write(value.y);
				stream.Write(value.z);
			}
		}

		// Reads a compact or full position.
		void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value)
		{
			bool compressed;
			stream >> compressed;
			if (compressed)
			{
				unsigned int x = 0, y = 0, z = 0;
				if (!stream.ReadBits((unsigned char*)&x, 11))
					throw std::runtime_error("readBrickVector x failed");
				if (!stream.ReadBits((unsigned char*)&y, 11))
					throw std::runtime_error("readBrickVector y failed");
				if (!stream.ReadBits((unsigned char*)&z, 11))
					throw std::runtime_error("readBrickVector z failed");
				if (x & 0x400)
					x |= 0xfffffc00;
				if (z & 0x400)
					z |= 0xfffffc00;
				value.x = static_cast<short>(x) * 0.5f;
				value.y = static_cast<unsigned short>(y) * 0.1f;
				value.z = static_cast<short>(z) * 0.5f;
			}
			else
			{
				stream >> value.x;
				stream >> value.y;
				stream >> value.z;
			}
		}

		// Writes a vector as three floats.
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value)
		{
			stream.Write(value.x);
			stream.Write(value.y);
			stream.Write(value.z);
			return stream;
		}

		// Writes a colour as three floats.
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value)
		{
			stream.Write(value.r);
			stream.Write(value.g);
			stream.Write(value.b);
			return stream;
		}

		// Reads a colour.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value)
		{
			stream >> value.r;
			stream >> value.g;
			stream >> value.b;
			return stream;
		}

		// Clamps a received position to finite world limits.
		void rationalize(G3D::CoordinateFrame& value)
		{
			if (!value.translation.isFinite())
			{
				value.translation = G3D::Vector3(0.0f, -1e+6f, 0.0f);
			}
			else
			{
				value.translation = G3D::clamp(
				    G3D::Vector3(-1e+6f, -1e+6f, -1e+6f), value.translation, G3D::Vector3(1e+6f, 1e+6f, 1e+6f));
			}
		}

		// Writes a CFrame, packing axis aligned rotations into a small ID.
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& cf)
		{
			G3D::CoordinateFrame value = cf;
			rationalize(value);
			writeBrickVector(stream, value.translation);
			if (Math::isAxisAligned(value.rotation))
			{
				stream.Write(true);
				int orientId = Math::getOrientId(value.rotation);
				stream.WriteBits((unsigned char*)&orientId, 6);
			}
			else
			{
				stream.Write(false);
				Quaternion q(value.rotation);
				stream.WriteNormQuat(q.w, q.x, q.y, q.z);
			}
			return stream;
		}

		// Reads a CFrame.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::CoordinateFrame& value)
		{
			readBrickVector(stream, value.translation);
			bool axisAligned;
			stream >> axisAligned;
			if (axisAligned)
			{
				int orientId = 0;
				if (!stream.ReadBits((unsigned char*)&orientId, 6))
					throw std::runtime_error("BitStream >> CoordinateFrame orientId failed");
				Math::idToMatrix3(orientId, value.rotation);
			}
			else
			{
				Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
				if (!stream.ReadNormQuat(q.w, q.x, q.y, q.z))
					throw std::runtime_error("BitStream >> CoordinateFrame ReadNormQuat failed");
				q.toRotationMatrix(value.rotation);
				Math::orthonormalizeIfNecessary(value.rotation);
			}
			return stream;
		}

		// Reads a vector.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3& value)
		{
			stream >> value.x;
			stream >> value.y;
			stream >> value.z;
			return stream;
		}

		template<>
		void serialize<std::string>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getStringValue();
		}

		// Reads a string and applies it to a property.
		template<>
		void deserialize<std::string>(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			std::string value;
			bitStream >> value;
			if (property.getInstance())
				property.getDescriptor().setStringValue(property.getInstance(), value);
		}

		// Reads a string that may be sent as a dictionary index.
		void StringReceiver::receive(RakNet::BitStream& stream, std::string& value)
		{
			unsigned char id;
			stream >> id;

			if (id == 0)
			{
				value.clear();
			}
			else if (id >> 7)
			{
				stream >> value;
				strings[id & 127] = value;
			}
			else
			{
				value = strings[id];
			}
		}

		// Reads a name using the string dictionary.
		void StringReceiver::receive(RakNet::BitStream& stream, const Name*& value)
		{
			std::string s;
			receive(stream, s);

			value = &Name::declare(s.c_str(), -1);
		}

		// Reads a brick colour from its palette index.
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, BrickColor& value)
		{
			int index = 0;
			if (!stream.ReadBits((unsigned char*)&index, 5))
				throw std::runtime_error("BitStream >> BrickColor failed");
			value = BrickColor::colorPalette()[index];
			return stream;
		}
	}

	namespace Reflection
	{
		// Reads a typed property value, throwing on a type mismatch.
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		// Writes a typed property value, throwing on a type mismatch.
		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}
	}

	namespace Network
	{
		// Writes a brick colour to the stream as a 5-bit palette index.
		// INFERRED: an inline by-value BrickColor writer.
		inline RakNet::BitStream& operator<<(RakNet::BitStream& stream, BrickColor value)
		{
			int index = value.getClosestPaletteIndex();
			stream.WriteBits((unsigned char*)&index, 5);
			return stream;
		}

		template<>
		void serialize<BrickColor>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getValue<BrickColor>();
		}

		// Reads a brick colour property.
		template<>
		void deserialize<BrickColor>(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			BrickColor value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue(value);
		}

		// Reads a dictionary string and applies it to a property.
		void StringReceiver::deserializeString(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			std::string value;
			receive(bitStream, value);

			if (property.getInstance())
			{
				Instance* instance = static_cast<Instance*>(property.getInstance());
				const Reflection::PropertyDescriptor& desc = property.getDescriptor();
				desc.setStringValue(instance, value);
			}
		}
	}

	// Removes an object's ID from the global registry.
	template<class T>
	__forceinline void GuidItem<T>::unregisterGuid()
	{
		if (registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			boost::recursive_mutex::scoped_lock lock(value->mutex);
			value->tree.erase(key);
		}
		registeredGuid = false;
	}

	template<class T>
	GuidItem<T>::~GuidItem()
	{
		unregisterGuid();
	}

	template GuidItem<Instance>::~GuidItem();

	GuidRegistry::GuidRegistry() : tree(), mutex() {}

	namespace Network
	{
		// Writes an instance ID only if its scope name is already in the dictionary.
		bool IdSerializer::trySerializeId(RakNet::BitStream& stream, const Instance* instance)
		{
			if (instance)
			{
				Guid::Data id;
				instance->getGuid().extract(id);

				if (!scopeNames.trySend(stream, id.scope->name))
					return false;

				stream.WriteBits((unsigned char*)&id.index, 24);
				return true;
			}
			else
			{
				scopeNames.send(stream, Name::getNullName().name);
				return true;
			}
		}

		void IdSerializer::setRefValue(WaitItem& wi, Instance* instance)
		{
			wi.desc->setRefValue(wi.instance.get(), instance);
		}

		// Reads an instance ID.
		void IdSerializer::deserializeId(RakNet::BitStream& stream, Guid::Data& id)
		{
			scopeNames.receive(stream, id.scope);
			if (id.scope != &Name::getNullName())
			{
				id.index = 0;
				if (!stream.ReadBits((unsigned char*)&id.index, 24))
					throw std::runtime_error("BitStream >> RBX::Guid::Data failed");
			}
			else
			{
				id.index = 0;
			}
		}

		// Writes a string only if the dictionary already allows it, returning success.
		bool StringSender::trySend(RakNet::BitStream& stream, const std::string& value)
		{
			if (value == "")
			{
				stream.Write((unsigned char)0);
				return true;
			}

			std::map<std::string, unsigned char>::const_iterator iter = dictionary.find(value);

			if (iter == dictionary.end())
			{
				return false;
			}
			else
			{
				stream.Write(iter->second);
				return true;
			}
		}

		// Writes a string, adding it to the send dictionary when new.
		void StringSender::send(RakNet::BitStream& stream, const std::string& value)
		{
			if (value == "")
			{
				stream.Write((unsigned char)0);
				return;
			}

			std::pair<std::map<std::string, unsigned char>::iterator, bool> pair = dictionary.insert(
			    std::pair<const std::string, unsigned char>(value, static_cast<unsigned char>(lastIndex)));

			if (!pair.second)
			{
				stream.Write(pair.first->second);
			}
			else
			{
				dictionary.erase(strings[lastIndex]);
				strings[lastIndex] = value;

				stream.Write(static_cast<unsigned char>(lastIndex | 0x80));
				stream << value;
				lastIndex = lastIndex % 127 + 1;
			}
		}

		// Sends a string property through the dictionary.
		void StringSender::serializeString(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			const Instance* instance = static_cast<const Instance*>(property.getInstance());
			const Reflection::PropertyDescriptor& desc = property.getDescriptor();

			std::string value = desc.getStringValue(instance);
			send(bitStream, value);
		}

		// Writes an instance ID, or a null marker.
		void IdSerializer::serializeId(RakNet::BitStream& stream, const Instance* instance)
		{
			if (instance)
			{
				Guid::Data id;
				instance->getGuid().extract(id);
				scopeNames.send(stream, id.scope->name);
				stream.WriteBits((unsigned char*)&id.index, 24);
			}
			else
			{
				scopeNames.send(stream, Name::getNullName().name);
			}
		}

		// Sends a reference property as an instance ID.
		void IdSerializer::serializeRef(
		    const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			const Reflection::RefPropertyDescriptor& prop =
			    static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
			serializeId(bitStream, (Instance*)prop.getRefValue(property.getInstance()));
		}

		bool IdSerializer::deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, Guid::Data& id)
		{
			deserializeId(stream, id);
			return GuidItem<Instance>::lookupByGuid(id, instance);
		}

		// Fills in references that were waiting for this instance to arrive.
		void IdSerializer::resolvePendingBindings(Instance* instance, Guid::Data id)
		{
			std::map<Guid::Data, std::vector<WaitItem> >::iterator iter = waitItems.find(id);
			if (iter != waitItems.end())
			{
				std::for_each(
				    iter->second.begin(), iter->second.end(), boost::bind(&IdSerializer::setRefValue, _1, instance));
				waitItems.erase(iter);
			}
		}

		// Reads a reference and sets it now or queues it until the target arrives.
		void IdSerializer::deserializeRef(Reflection::Property& property, RakNet::BitStream& stream)
		{
			Guid::Data id;
			deserializeId(stream, id);

			if (Instance* instance = static_cast<Instance*>(property.getInstance()))
			{
				const Reflection::RefPropertyDescriptor& desc =
				    static_cast<const Reflection::RefPropertyDescriptor&>(property.getDescriptor());
				Instance* target;
				if (GuidItem<Instance>::lookupByGuid(id, target))
				{
					desc.setRefValue(instance, target);
				}
				else
				{
					WaitItem item = {&desc, shared_from(instance)};
					waitItems[id].push_back(item);
				}
			}
		}
	}
}
