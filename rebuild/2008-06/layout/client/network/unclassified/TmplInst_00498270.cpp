// =============================================================================
// TmplInst_00498270.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/TmplInst_00498270.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#ifdef NATIVE_ABUSEREPORT_MESSAGE_GUID_DECLARED
#include "Network/Players.h"

template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(); // 00496eb0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type); // 00496f50
template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		const RBX::Network::AbuseReport::Message &); // 004977c0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::clear(); // 00498270
#endif
