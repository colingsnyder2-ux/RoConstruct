// =============================================================================
// ReplicatorReportNullBinding.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/ReplicatorReportNullBinding.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
