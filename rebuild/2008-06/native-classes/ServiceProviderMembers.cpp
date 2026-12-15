// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_service
// 2008-06 native RBX::ServiceProvider::create 005726f0, findServiceByClassNameString 005729c0, onAddListener 00572bc0, clearServices 00572db0 and createChild 00572e40. Bodies moved out of the NATIVE_APPUNIT570_PENDING block of AppUnit570_2008ServiceProvider.cpp (batch 32
// measured them IDENTICAL against a Service.h with ServiceAdded/ServiceRemoving(Instance*)); v8tree/Service.h is read-only, so
// this unit includes the copy in native-headers/_scratch_service (original + those two constructors).
#include "v8tree/Service.h"
#include <G3D/format.h>
#include <stdexcept>

namespace RBX
{
	Instance* ServiceProvider::create(Instance* context, const Name& name)
	{
		ServiceProvider* provider = NULL;
		for (Instance* item = context; item != NULL; item = item->getParent())
		{
			provider = dynamic_cast<ServiceProvider*>(item);
			if (provider)
				break;
		}
		if (!provider)
			return NULL;

		boost::shared_ptr<Instance> child = provider->createChild(name);
		if (child)
			child->setParent(provider);

		return child.get();
	}

	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassNameString(std::string className)
	{
		// Batch 32: getNullName on the left gives the target `cmp eax, esi` (the reverse order compared esi, eax).
		const Name& name = Name::lookup(className);
		if (&Name::getNullName() == &name)
			throw std::runtime_error(G3D::format("'%s' is not a valid Service name", className.c_str()));
		return shared_from(create(this, name));
	}


	void ServiceProvider::onAddListener(Listener<ServiceProvider, ServiceAdded>* listener) const
	{
		// The 2008 Instance exposes the CopyOnWrite children member (+0x108) in place of the 2007 getChildren().
		if (children) {
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
			for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = children->begin(); iter != end;
				 ++iter) {
				if (dynamic_cast<Service*>(iter->get())) {
					Notifier<ServiceProvider, ServiceAdded>::raise(iter->get(), listener);
				}
			}
		}
	}

	void ServiceProvider::clearServices()                                    // 00572db0 (129 B)
	{
		// vector<shared_ptr<Instance>>::erase(begin, end) 00412180 at +0x190, then the map _Erase(root) 004b0d80
		// and head reset at +0x1a8 (same body as openrbx-selective/v8tree/ServiceSelected.cpp).
		serviceArray.clear();
		serviceMap.clear();
	}
}
