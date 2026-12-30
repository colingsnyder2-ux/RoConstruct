// Service.inl
// Inline ServiceProvider::create<T> and service-lookup templates.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Service.h"
#include "util/Object.h"
#include <boost/thread/once.hpp>

// INFERRED: service lookup templates that v8tree/Service.h declares; the binary holds one copy per instantiation. The file name is inferred.
namespace RBX
{
	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	class Workspace;
	template<>
	Workspace* ServiceProvider::create<Workspace>() const; // Service.cpp

	template<class Class>
	Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template<class Class>
	Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->find<Class>();
		}
		return NULL;
	}

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->create<Class>();
		}
		return NULL;
	}
}
