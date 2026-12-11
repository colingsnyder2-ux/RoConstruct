// =============================================================================
// partinstance__AppUnit4CCPhysicsSenderIndex.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/partinstance__AppUnit4CCPhysicsSenderIndex.cpp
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

#include "Network/PhysicsSenders2008.h"
#include <boost/bind.hpp>

namespace
{
	typedef RBX::Network::PhysicsSender::PartItem SenderItem;
	typedef RBX::Network::PhysicsSender::PartItems SenderItems;
	typedef SenderItems::nth_index<1>::type SenderPriorityIndex;
	typedef boost::_bi::bind_t<void, void (*)(SenderItem&), boost::_bi::list1<boost::arg<1> > > SenderItemModifier;
}

template std::pair<SenderItems::final_node_type*, bool> SenderItems::insert_(const SenderItem& v);
template bool SenderItems::modify_<SenderItemModifier>(SenderItemModifier mod, SenderItems::final_node_type* x);
template SenderPriorityIndex::iterator SenderPriorityIndex::erase(SenderPriorityIndex::iterator position);
