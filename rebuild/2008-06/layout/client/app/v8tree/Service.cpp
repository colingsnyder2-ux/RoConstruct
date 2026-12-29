// Service.cpp
// Service provider: finds, creates and tracks singleton services under the game root.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
