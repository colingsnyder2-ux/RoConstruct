// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/SpawnerService.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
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

	template DebrisService* ServiceProvider::create<DebrisService>() const;                  // 005d2670
	template DebrisService* ServiceProvider::create<DebrisService>(const Instance* context); // 005d2b30
	template SpawnerService* ServiceProvider::create<SpawnerService>() const;                // 005d33a0
}
