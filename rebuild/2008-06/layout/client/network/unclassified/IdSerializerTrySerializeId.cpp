// =============================================================================
// IdSerializerTrySerializeId.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/IdSerializerTrySerializeId.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/IdSerializer.h"
#include "util/Name.h"
#include <BitStream.h>

namespace RBX
{
	namespace Network
	{
		bool IdSerializer::trySerializeId(RakNet::BitStream& stream, const Instance* instance)
		{
			if (instance)
			{
				// INFERRED: the 2008 getGuid() registers first (util/GuidItem.h proposal); registerGuid is non-const.
				const_cast<Instance*>(instance)->registerGuid();
				Guid::Data id;
				instance->getGuid().extract(id);

				if (!scopeNames.trySend(stream, id.scope->name))
					return false;

				stream.WriteBits((unsigned char*)&id.index, 24);
				return true;
			}
			else
			{
				scopeNames.send(stream, Name::getNullName().name);
				return true;
			}
		}
	}
}
