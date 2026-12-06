// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers} /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native Creatable<Instance>::create<Replicator, SystemAddress, RakPeerInterface*> 0049f500 (inactive): malloc(0x2d68)
// + Replicator 004b9bd0 + shared_ptr with the Creatable deleter (Replicator2008.h size note). Explicit instantiation of the header template.
#include "Network/Replicator2008.h"
#include "RakPeerInterface.h"

namespace RBX
{
	template boost::shared_ptr<Network::Replicator>
	Creatable<Instance>::create<Network::Replicator, SystemAddress, RakPeerInterface*>(SystemAddress, RakPeerInterface*); // 0049f500
}
