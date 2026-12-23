// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/PhysicsSenders2008.h"
#include "v8datamodel/PartInstance.h"

namespace
{
	float physicsResetValue = 2.0f;   // 0093cc40 (INFERRED copy; the exe shares one mutable float with resetPhysicsItem)
}

namespace RBX
{
	namespace Network
	{
		PhysicsSender::PartItem::PartItem(boost::shared_ptr<PartInstance> part)
			: part(part),
			  lastFrame(),
			  accumulated(physicsResetValue),
			  lastSendStep(-1)
		{
		}
	}
}
