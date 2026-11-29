// =============================================================================
// commands__BoundFuncDescClientRecovery_004a06b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/commands__BoundFuncDescClientRecovery_004a06b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// different class/reloc targets. Ctor body is the // INFERRED: definition in reflection/BoundFuncDesc.h.
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "util/RunStateOwner.h"
#include "Network/Client2008.h"
#include "reflection/reflection.h"
#include "reflection/BoundFuncDesc.h"

namespace RBX
{
	namespace Reflection
	{

template class BoundFuncDesc<RBX::Network::Client, void(int), 1>;
template class BoundFuncDesc<::DHTMLWindow, void(int), 1>;

	}
}
