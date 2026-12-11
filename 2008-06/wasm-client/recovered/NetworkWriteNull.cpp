// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 RBX::Network::Client / Server / Replicator ::write: slot 14 (Instance::write) of their primary vtables
// 00822f4c / 0082367c / 008254fc is 00416690 `xor eax, eax / ret` (ICF-folded with Visit::write and ScriptContext::write):
// network services write no XML element.
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/Replicator2008.h"

namespace RBX
{
	namespace Network
	{
		XmlElement* Client::write() { return NULL; }
		XmlElement* Server::write() { return NULL; }
		XmlElement* Replicator::write() { return NULL; }
	}
}
