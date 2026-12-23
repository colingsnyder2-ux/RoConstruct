// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "util/Object.h"
#include "Network/Server2008.h"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className()
	{
		return RBX::Name::declare<Name>();
	}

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

	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;

	template Network::Server* ServiceProvider::find<Network::Server>() const;
}
