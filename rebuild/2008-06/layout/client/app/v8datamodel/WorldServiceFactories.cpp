// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/Service.inl"

namespace RBX
{
	extern template boost::shared_ptr<JointsService> Creatable<Instance>::create<JointsService>();
	extern template boost::shared_ptr<PhysicsService> Creatable<Instance>::create<PhysicsService>();

	template JointsService* ServiceProvider::create<JointsService>() const;
	template PhysicsService* ServiceProvider::create<PhysicsService>() const;
}
template class boost::shared_ptr<RBX::JointsService>;
