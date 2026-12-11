// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_service
// 2008-06 native RBX::ServiceProvider::onChildAdded 00572ca0 and onChildRemoving 00572b40 (slots 7 / 8 of the ServiceProvider
// vtable 0082f1bc). Bodies moved out of the NATIVE_APPUNIT570_PENDING block of AppUnit570_2008ServiceProvider.cpp (batch 32
// measured them IDENTICAL against a Service.h with ServiceAdded/ServiceRemoving(Instance*)); v8tree/Service.h is read-only, so
// this unit includes the copy in native-headers/_scratch_service (original + those two constructors).
#include "v8tree/Service.h"

namespace RBX
{
	void ServiceProvider::onChildAdded(Instance* child)                      // 00572ca0 (272 B)
	{
		// __RTDynamicCast(child, 0, Instance 0092907c, Service 00929844); getNullName 00554270 compared with the
		// DescribedBase (+0x10) getClassName slot 1; serviceMap operator[] (folded 00592610) + shared_ptr assign
		// 004025b0; raise of the ServiceAdded notifier at +0x150 (folded 0048ba70). No Instance::onChildAdded call.
		if (dynamic_cast<Service*>(child))
		{
			// Trial 3: Name::operator!=(const Name&): the argument (getNullName) is evaluated before the object, as in
			// the binary. Rejected: trial 1 (&child->getClassName() != &Name::getNullName()) and trial 2 (operands
			// swapped) both called getClassName first (273 B).
			if (child->getClassName() != Name::getNullName())
				serviceMap[&child->getClassName()] = shared_from(child);
			Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded(child));
		}
	}

	void ServiceProvider::onChildRemoving(Instance* child)                   // 00572b40 (120 B)
	{
		// serviceMap.find (folded 00591bd0) against end(); raise of the ServiceRemoving notifier at +0x170 (folded
		// 005728f0). The binary neither erases the map entry nor calls Instance::onChildRemoving.
		// Trial 2: named iterator, end() read after find (trial 1 compared find() with end() directly: end() was
		// loaded before the find call and the returned iterator was used through its address, 129 B).
		std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = serviceMap.find(&child->getClassName());
		if (iter != serviceMap.end())
			Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving(child));
	}

	// dedup: RBX::ServiceProvider::onDescendentAdded defined in OneBuildServiceProviderOverrides.obj





	// dedup: RBX::ServiceProvider::onDescendentRemoving defined in OneBuildServiceProviderOverrides.obj




}
