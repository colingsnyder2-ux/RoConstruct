// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Tool.h"
#include "util/Object.h"
#include <boost/bind.hpp>

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className()
	{
		return RBX::Name::declare<Name>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::find() const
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

	template<class Class>
	Class* ServiceProvider::create() const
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

	template LocalBackpack* ServiceProvider::find<LocalBackpack>() const;
	template LocalBackpack* ServiceProvider::create<LocalBackpack>() const;
}

template boost::_bi::bind_t<std::string, std::string (*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >
    boost::bind<std::string, std::string, std::string, std::string, std::string>(
        std::string (*)(std::string, std::string), std::string, std::string);

template boost::shared_ptr<RBX::LocalBackpackItem> RBX::Creatable<RBX::Instance>::create<RBX::LocalBackpackItem>();
template boost::shared_ptr<RBX::Tool> RBX::Creatable<RBX::Instance>::create<RBX::Tool>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget,
    RBX::sLocalBackpackItem>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpack, RBX::RelativePanel,
    RBX::sLocalBackpack>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Tool, RBX::BackpackItem, RBX::sTool>::Creator::create()
    const;
