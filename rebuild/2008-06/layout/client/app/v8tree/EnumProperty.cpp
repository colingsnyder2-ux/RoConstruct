// EnumProperty.cpp
// Converts property and script values between types, and reads them from text and XML.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MeshId.h"
#include "util/TextureId.h"
#include "util/Sound.h"
#include "script/LuaEnumBridge.h"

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
#include "v8datamodel/PhysicsService.h"
#include "v8tree/ServiceFind.h"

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
}

#include "StandardVerbs.h"

namespace RBX
{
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
