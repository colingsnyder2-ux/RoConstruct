// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Selection.h"
#include "v8datamodel/GeometryService.h"

namespace RBX
{
	template<>
	FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<FilteredSelection<Instance> >();
			context = context->getParent();
		}
		return NULL;
	}

	template<>
	GeometryService* ServiceProvider::create<GeometryService>(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<GeometryService>();
			context = context->getParent();
		}
		return NULL;
	}
}
