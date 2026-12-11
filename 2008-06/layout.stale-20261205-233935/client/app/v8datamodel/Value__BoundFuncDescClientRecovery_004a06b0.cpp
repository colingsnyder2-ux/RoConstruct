// =============================================================================
// Value__BoundFuncDescClientRecovery_004a06b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Value__BoundFuncDescClientRecovery_004a06b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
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
