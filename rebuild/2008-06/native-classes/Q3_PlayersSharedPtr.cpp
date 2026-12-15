// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native boost::shared_ptr<Players>::shared_ptr(Players*, Creatable<Instance>::Deleter) 00411e40 (member template forced out of line by /Ob0).
#include <PluginInterface.h>
#include "Network/Players.h"
namespace RBX
{
	boost::shared_ptr<Network::Players> q3_probe(Network::Players* p)
	{
		return boost::shared_ptr<Network::Players>(p, Creatable<Instance>::Deleter());
	}
}
