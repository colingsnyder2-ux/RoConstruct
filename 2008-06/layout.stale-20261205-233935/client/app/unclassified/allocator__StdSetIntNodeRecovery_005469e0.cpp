// =============================================================================
// allocator__StdSetIntNodeRecovery_005469e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/allocator__StdSetIntNodeRecovery_005469e0.cpp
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

#include <memory>
#include <set>
#include <xmemory>

namespace {
struct SetIntNodeAccess : std::_Tree_nod<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >
{
	typedef _Node* NodePtr;
};
typedef SetIntNodeAccess::NodePtr NodePtr;
}

template void std::_Uninit_fill_n<NodePtr*, unsigned int, NodePtr, std::allocator<NodePtr> >(NodePtr*, unsigned int,
	const NodePtr&, std::allocator<NodePtr>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
