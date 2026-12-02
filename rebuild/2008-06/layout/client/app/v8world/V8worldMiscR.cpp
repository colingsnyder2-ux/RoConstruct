// =============================================================================
// SimJobStage__SimJobStage2008Ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SimJobStage__SimJobStage2008Ctor.cpp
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

#include "v8world/SimJobStage2008.h"
#include "v8world/SimJob2008.h"
#include "v8kernel/Kernel2008.h"

namespace RBX
{
	SimJobStage::SimJobStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new Kernel(this), world)
	{
	}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::SimJob *> >;
template class std::allocator<RBX::SimJob *>;
template class std::allocator<std::_List_nod<RBX::SimJob *,std::allocator<RBX::SimJob *> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::SimJob *,std::allocator<RBX::SimJob *> >::_Node>;
