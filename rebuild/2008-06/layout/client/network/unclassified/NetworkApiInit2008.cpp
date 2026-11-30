// =============================================================================
// NetworkApiInit2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/NetworkApiInit2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: call order and the duplicated Instance descriptor calls follow the disassembly; no original source.
#include "Network/API.h"
#include "Network/NetworkSettings.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8tree/Instance.h"

namespace RBX
{
	namespace Network
	{
		void API::init(const char* v)
		{
			version = v;
			Instance::classDescriptor();
			Instance::classDescriptor();
			Player::classDescriptor();
			Players::classDescriptor();
			Instance::classDescriptor();
			NetworkSettings::classDescriptor();
			NetworkSettings::singleton();
		}
	}
}
