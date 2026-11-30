// =============================================================================
// Inferred_004992e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/unclassified/Inferred_004992e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Players.h"

class XmlElement;

typedef boost::_bi::bind_t<void, void (__cdecl*)(const RBX::Network::AbuseReport::Message&, XmlElement*),
	boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > > AbuseVisitFn;

typedef std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > AbuseMsgList;

template AbuseVisitFn std::for_each<AbuseMsgList::_Iterator<1>, AbuseVisitFn>(
	AbuseMsgList::_Iterator<1> first,
	AbuseMsgList::_Iterator<1> last,
	AbuseVisitFn f);
