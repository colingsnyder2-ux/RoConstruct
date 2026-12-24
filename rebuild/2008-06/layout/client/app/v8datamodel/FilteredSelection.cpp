// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8datamodel/Selection.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	template<>
	const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::className()
	{
		return Name::declare("FilteredSelection", -1);
	}

	template<>
	const Name& NonFactoryProduct<Instance, static_cast<const char*>(0)>::getClassName() const
	{
		return Name::getNullName(); // INFERRED: original 00409df0 is jmp 00554270 (Name::getNullName)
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
		if (index + 1 > serviceArray.size())
			serviceArray.resize(index + 1);
		else
		{
			Class* service = static_cast<Class*>(serviceArray[index].get());
			if (service)
				return service;
		}
		if (true)
			return NULL;
		boost::shared_ptr<Instance> item;
		if (!item)
			return NULL;
		serviceArray[index] = item;
		return static_cast<Class*>(item.get());
	}

	template<class Class>
	Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (!service)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template FilteredSelection<ModelInstance>* ServiceProvider::find<FilteredSelection<ModelInstance> >() const;
	template FilteredSelection<PVInstance>* ServiceProvider::find<FilteredSelection<PVInstance> >() const;
	template FilteredSelection<ModelInstance>* ServiceProvider::create<FilteredSelection<ModelInstance> >() const;
	template FilteredSelection<PVInstance>* ServiceProvider::create<FilteredSelection<PVInstance> >() const;
}
template class boost::shared_ptr<RBX::FilteredSelection<RBX::ModelInstance> >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ModelInstance*> >;
template class std::_Vector_const_iterator<RBX::ModelInstance*, std::allocator<RBX::ModelInstance*> >;
template class std::_Vector_iterator<RBX::ModelInstance*, std::allocator<RBX::ModelInstance*> >;
template class std::vector<RBX::ModelInstance*, std::allocator<RBX::ModelInstance*> >;

namespace RBX
{
	template<>
	FilteredSelection<PVInstance>* ServiceProvider::create<FilteredSelection<PVInstance> >(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* service = dynamic_cast<const ServiceProvider*>(context))
				return service->create<FilteredSelection<PVInstance> >();
			context = context->getParent();
		}
		return NULL;
	}
}
