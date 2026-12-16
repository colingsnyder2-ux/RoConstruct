// =============================================================================
// OneBuildServiceProviderOverrides.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/OneBuildServiceProviderOverrides.cpp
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

// compiled against the committed native v8tree/Service.h + Instance.h (the overrides are INFERRED-declared there).
#include <windows.h>
#include <stdexcept>
#include <stdio.h>
#include "v8tree/Service.h"

namespace RBX
{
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

	struct ServiceEventLocal { boost::shared_ptr<Instance> service; };

	void ServiceProvider::onChildAdded(Instance* child)
	{
		if (dynamic_cast<Service*>(child))
		{
			if (child->getClassName() != Name::getNullName())
				serviceMap[&child->getClassName()] = shared_from(child);
			ServiceEventLocal ev; ev.service = shared_from(child);
			Notifier<ServiceProvider, ServiceAdded>::raise(reinterpret_cast<const ServiceAdded&>(ev));
		}
	}

	void ServiceProvider::onChildRemoving(Instance* child)
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = serviceMap.find(&child->getClassName());
		if (iter != serviceMap.end())
		{
			ServiceEventLocal ev; ev.service = shared_from(child);
			Notifier<ServiceProvider, ServiceRemoving>::raise(reinterpret_cast<const ServiceRemoving&>(ev));
		}
	}

	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className)            // 00572e40
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}

	void ServiceProvider::onAddListener(Listener<ServiceProvider, ServiceAdded>* listener) const   // 00572bc0
	{
		if (children) {
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = children->begin(); iter != end; ++iter) {
				if (dynamic_cast<Service*>(iter->get())) {
					ServiceEventLocal ev; ev.service = *iter;
					Notifier<ServiceProvider, ServiceAdded>::raise(reinterpret_cast<const ServiceAdded&>(ev), listener);
				}
			}
		}
	}

	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassNameString(std::string className)   // 005729c0 (197 B identical in batch 32)
	{
		const Name& name = Name::lookup(className);
		if (&Name::getNullName() == &name) {
			char buf[512]; _snprintf(buf, sizeof(buf) - 1, "'%s' is not a valid Service name", className.c_str()); buf[sizeof(buf) - 1] = 0;
			throw std::runtime_error(std::string(buf));
		}
		return shared_from(create(this, name));
	}

	size_t ServiceProvider::newIndex()                                         // ServiceLookup.cpp
	{
		static size_t index = 0xffffffff;
		return InterlockedIncrement(reinterpret_cast<LONG*>(&index));
	}
}
