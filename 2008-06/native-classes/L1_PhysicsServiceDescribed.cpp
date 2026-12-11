// L1 queue batch (inactive): 004cd510 DescribedNonCreatable<PhysicsService, Instance, sPhysicsService>::ctor and
// 004cd300 Described<PhysicsService, sPhysicsService, NonFactoryProduct<Instance, sPhysicsService>>::classDescriptor().
#include "v8datamodel/PhysicsService.h"
namespace RBX
{
	namespace Reflection
	{
		template class Described<PhysicsService, sPhysicsService, NonFactoryProduct<Instance, sPhysicsService> >;
	}
	template class DescribedNonCreatable<PhysicsService, Instance, sPhysicsService>;
}
