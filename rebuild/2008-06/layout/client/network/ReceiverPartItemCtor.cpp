// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	namespace Network
	{
		InterpolatingPhysicsReceiver::PartItem::PartItem(const boost::shared_ptr<PartInstance>& part)
			: part(part),
			interval(0.0),
			head(0),
			count(0)
		{
		}
	}
}
