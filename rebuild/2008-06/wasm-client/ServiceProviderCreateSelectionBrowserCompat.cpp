// Browser-only faithful RBX::ServiceProvider::create<RBX::Selection>.
//
// v8tree/Service.h declares member create<Class>() const and static
// create<Class>(const Instance* context); recovered AppUnit48C_2008Services.cpp
// carries the generic bodies (create<C>() : find<C>() + Creatable::create<C>()
// + serviceArray[getClassIndex<C>()] + setParent; create<C>(context) : parent
// chain + tail-call) but cannot link in browser. Only Selection specializations
// currently missing are provided; bodies match recovered verbatim. Nothing is
// redefined. `Creatable<Instance>::create<Selection>` is recovered.
#include "v8tree/Service.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Selection.h"

namespace RBX
{
	template<>
	Selection* ServiceProvider::create<Selection>() const
	{
		Selection* service = find<Selection>();
		if (service == NULL)
		{
			boost::shared_ptr<Selection> value = Creatable<Instance>::create<Selection>();
			service = value.get();
			size_t index = getClassIndex<Selection>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template<>
	Selection* ServiceProvider::create<Selection>(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (ServiceProvider* provider = dynamic_cast<ServiceProvider*>(const_cast<Instance*>(instance)))
				return provider->create<Selection>();
		}
		return NULL;
	}
}
