// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8tree/Service.h"

namespace RBX
{
	// 00572b40: look up the child's class name (DescribedBase +0x10, vtable slot 1) in serviceMap
	// (+0x1a8). If found, raise the notifier at +0x170 with an in-place shared_from of the child.
	// INFERRED: the raise at +0x170 is the ServiceRemoving notifier. The disassembly names the folded
	// ServiceAdded raise because both instantiations are identical.
	// INFERRED: v8tree/Service.h gives ServiceRemoving no Instance* constructor (header gap). Unit-local mirror with the same
	// layout (one const shared_ptr) builds the event; it is passed to raise via reinterpret_cast.
	struct ServiceRemovingFromInstance { const boost::shared_ptr<Instance> service; explicit ServiceRemovingFromInstance(Instance* i) : service(i->shared_from_this()) {} };
	void ServiceProvider::onChildRemoving(Instance* instance)
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::iterator it = serviceMap.find(&instance->getClassName());
		if (it != serviceMap.end())
			Notifier<ServiceProvider, ServiceRemoving>::raise(reinterpret_cast<const ServiceRemoving&>(ServiceRemovingFromInstance(instance)));
	}
}
