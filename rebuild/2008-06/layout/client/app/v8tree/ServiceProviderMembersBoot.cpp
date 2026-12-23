// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Workspace.h"
#include "util/Object.h"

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

	template<class Class>
	Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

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

	template FlagStandService* ServiceProvider::create<FlagStandService>() const;
	template Lighting* ServiceProvider::create<Lighting>() const;

	// INFERRED: Workspace has no default constructor (Workspace(IDataState*)); create<Workspace>() can only find the existing one.
	template<>
	Workspace* ServiceProvider::create<Workspace>() const
	{
		return find<Workspace>();
	}

	template GeometryService* ServiceProvider::find<GeometryService>() const;
	template Lighting* ServiceProvider::find<Lighting>() const;
}
