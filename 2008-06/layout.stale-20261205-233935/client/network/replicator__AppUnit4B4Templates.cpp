// =============================================================================
// replicator__AppUnit4B4Templates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__AppUnit4B4Templates.cpp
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

#include "Network/IdSerializer.h"
#include "stats/Stats.h"
#include <boost/shared_ptr.hpp>

namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<bool>;                                          // vtable 00824e9c, update 004b51d0
		template Item* Item::createBoundChildItem<bool>(const char*, const bool&);    // 004b60c0
	}
	template boost::shared_ptr<Stats::TypedStatsItem<bool> >
		Creatable<Instance>::create<Stats::TypedStatsItem<bool>, const bool*>(const bool*); // 004b5ca0
}

template boost::detail::shared_count::shared_count(RBX::Network::SharedStringDictionary*); // 004b5d20

// Explicit class instantiation (an explicit member instantiation trips C2248 on the protected WaitItem, see
// AppUnit4B8IdSerializerTemplates.cpp).
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data, std::vector<RBX::Network::IdSerializer::WaitItem>,
	std::less<RBX::Guid::Data>, std::allocator<std::pair<const RBX::Guid::Data,
	std::vector<RBX::Network::IdSerializer::WaitItem> > >, false> >;                // _Erase 004b7e10
