// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/World.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/Workspace.h"
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "util/Object.h"

namespace RBX
{
void PhysicsService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
    if (Workspace* workspace = ServiceProvider::find<Workspace>(oldProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::disconnect(world, this);
        Notifier<World, AssemblyPhysicsOff>::disconnect(world, this);
    }
    if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider)) {
        World* world = workspace->getWorld();
        Notifier<World, AssemblyPhysicsOn>::connect(world, this);
        Notifier<World, AssemblyPhysicsOff>::connect(world, this);
    }
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Notifier<RBX::World,RBX::AssemblyPhysicsOff>;
template class RBX::Notifier<RBX::World,RBX::AssemblyPhysicsOn>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;
template class std::vector<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOff> *> >;
template class std::vector<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *,std::allocator<RBX::Listener<RBX::World,RBX::AssemblyPhysicsOn> *> >;

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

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

	template PhysicsService* ServiceProvider::find<PhysicsService>() const; // 004ccca0
}
