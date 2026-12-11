// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 RBX::Network::Replicator base virtuals (Network/Replicator2008.h slots 16 and 19 of vtable 008254fc).
// Both slots point at ICF-folded shared bodies, so no unit owns them:
//   slot 16 replicates(const Instance*) const -> 00565ff0 `mov al, 1 / ret 4`  (returns true)
//   slot 19 onSentMarker(long)                 -> 0070bdf0 `ret 4`             (empty)
// Server::ClientProxy overrides both (ClientProxyRecovery_004a1570.cpp).
#include "Network/Replicator2008.h"

namespace RBX
{
	namespace Network
	{
		bool Replicator::replicates(const Instance*) const { return true; }
		void Replicator::onSentMarker(long) {}
	}
}
