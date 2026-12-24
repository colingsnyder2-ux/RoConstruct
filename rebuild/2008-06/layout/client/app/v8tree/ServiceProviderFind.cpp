// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/TimerService.h"
#include "Network/Players.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template<class Class>
	Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->find<Class>();
		}
		return NULL;
	}

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->create<Class>();
		}
		return NULL;
	}

	template TimerService* ServiceProvider::find<TimerService>() const;
}
