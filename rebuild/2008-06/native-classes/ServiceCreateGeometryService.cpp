// 2008-06 native rows of the RBX template instances the CRobloxDoc translation unit (RobloxDoc.cpp, 0044f1a0..
// 2008-06 native ServiceProvider::create<GeometryService>() const 006448f0 (228 B; callers 0064491f ... in the HUMAN unit): the same
// template body as AppUnit448_2008Services.cpp (find<C>(), else Creatable<Instance>::create<C>() 005c1790, serviceArray store,
// setParent(this)), instantiated for GeometryService (v8datamodel/GeometryService.h: size 0x140, RTTI 00846a84).
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/GeometryService.h"
#include "util/Object.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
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

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}


	template GeometryService* ServiceProvider::create<GeometryService>() const;
}
