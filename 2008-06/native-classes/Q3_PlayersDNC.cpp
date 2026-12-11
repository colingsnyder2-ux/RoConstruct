// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native DescribedNonCreatable<Players, Instance, sPlayers>::DescribedNonCreatable() 0049af70 (explicit instantiation).
#include <PluginInterface.h>
#include "Network/Players.h"
namespace RBX
{
	template class DescribedNonCreatable<Network::Players, Instance, Network::sPlayers>;
}
