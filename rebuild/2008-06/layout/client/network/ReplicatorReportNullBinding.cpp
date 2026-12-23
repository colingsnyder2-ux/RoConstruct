// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 2008-06 native RBX::Network::reportNullBinding 004abaf0 (inactive; INFERRED name, see ReplicatorReadInstanceNew.cpp).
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
			StandardOut::singleton()->print(
			    MESSAGE_INFO, "Replicator: Last item %d, Last name %s", counter, lastName ? lastName->c_str() : "NULL");
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Replicator: Can't find object for %s:%d", id.scope->c_str(), id.index);
			// BROWSER DEVIATION (was RBXCRASH, an intentional null write): throw so the
			// replicator's OnReceive can drop this one connection instead of killing the
			// whole server process. A malformed or hostile client packet must not be a DoS.
			throw std::runtime_error(std::string("Replicator: Can't find object for ") + id.scope->c_str());
		}
	}
}
