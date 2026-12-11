// Browser-only RBX::ServiceProvider::find<RBX::Workspace>(const RBX::Instance*).
//
// Recovered AppUnit48C_2008Services.cpp has the generic
//   template<class Class> Class* ServiceProvider::find(const Instance* context)
//   { for (...) if (const ServiceProvider* p = dynamic_cast<...>) return p->find<Class>(); return NULL; }
// and explicitly instantiates find<Workspace>(const Instance*), but that unit
// cannot link in browser. The member find<Workspace>() const is provided by
// recovered WorkspaceServiceFind.cpp. Only this static specialization is added.
#include "v8tree/Service.h"
#include "v8tree/Instance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/GeometryService.h"

namespace RBX
{
	template<>
	Workspace* ServiceProvider::find<Workspace>(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->find<Workspace>();
		}
		return NULL;
	}

	template<>
	GeometryService* ServiceProvider::create<GeometryService>(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return const_cast<ServiceProvider*>(provider)->create<GeometryService>();
		}
		return NULL;
	}
}
