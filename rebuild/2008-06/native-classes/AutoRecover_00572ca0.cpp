// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: v8tree/Service.h does not declare ServiceProvider::onChildAdded, so this
// defines the body as an extern "C" fastcall thunk (fn_ convention) instead of a member.
// INFERRED: protected raise()/onChildAdded access is opened with the define below.
#define protected public
#include "v8tree/Service.h"
#undef protected

namespace RBX
{
	// INFERRED: ServiceAdded (v8tree/Service.h) has no shared_ptr ctor; its only member is const shared_ptr<Instance>.
	struct ServiceAddedPayload { boost::shared_ptr<Instance> service; };

	// 0x00572ca0 ServiceProvider::onChildAdded(Instance*), slot 7
	extern "C" void __fastcall fn_00572ca0(ServiceProvider* self, int unusedEdx, Instance* child)
	{
		if (dynamic_cast<Service*>(child) != NULL)
		{
			const Name& nullName = Name::getNullName();
			if (&child->getClassName() != &nullName)
				self->serviceMap[&child->getClassName()] = shared_from(child);

			// INFERRED: ServiceAdded carries a shared_ptr<Instance> built in place from child.
			ServiceAddedPayload payload;
			payload.service = shared_from(child);
			self->Notifier<ServiceProvider, ServiceAdded>::raise(reinterpret_cast<const ServiceAdded&>(payload));
		}
	}
}
