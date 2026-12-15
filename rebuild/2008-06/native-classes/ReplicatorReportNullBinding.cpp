// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::reportNullBinding 004abaf0 (inactive; INFERRED name, see ReplicatorReadInstanceNew.cpp).
// cdecl (Guid::Data = scope, index; counter; last name). Original: two log lines through the StandardOut singleton
// (level 1 "Last item %d, Last name %s" with "NULL" for a null name; level 3 "Can't find object for %s:%d"), then an
// intentional null-pointer fault (RBXCRASH shape: *(int*)0 = *(int*)4). The unused local-scope compare in the original is dropped.
#include "util/Guid.h"
#include "util/Name.h"
#include "util/standardout.h"
#include "util/Debug.h"
#include <stdexcept>
#include <string>

namespace RBX
{
	namespace Network
	{
		void reportNullBinding(Guid::Data id, int counter, const Name* lastName)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "Replicator: Last item %d, Last name %s",
				counter, lastName ? lastName->c_str() : "NULL");
			StandardOut::singleton()->print(MESSAGE_ERROR, "Replicator: Can't find object for %s:%d",
				id.scope->c_str(), id.index);
			// BROWSER DEVIATION (was RBXCRASH, an intentional null write): throw so the
			// replicator's OnReceive can drop this one connection instead of killing the
			// whole server process. A malformed or hostile client packet must not be a DoS.
			throw std::runtime_error(std::string("Replicator: Can't find object for ") + id.scope->c_str());
		}
	}
}
