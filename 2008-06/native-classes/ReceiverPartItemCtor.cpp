// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::Network::InterpolatingPhysicsReceiver::PartItem::PartItem(const shared_ptr<PartInstance>&) 004c7a10 (ret 4; only
// caller receivePacket 004c9120): copies the part (add-ref), zeroes interval, head and count; the eh vector constructor 006a1598
// runs History() 004c76a0 over history[8] (dtor 004ae910).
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
