// =============================================================================
// ModelInstance__Inferred_005a52c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ModelInstance__Inferred_005a52c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/Stats.h"
#include "util/Name.h"

namespace RBX
{
namespace Stats
{

template<>
Item* Item::createChildItem<int>(const char* name, boost::function0<int> f)
{
	boost::shared_ptr<Instance> item = Creatable<Instance>::create<TypedStatsItem<int>, boost::function0<int> >(f);
	Instance* p = item.get();
	{
		std::string s(name);
		p->setName(s);
	}
	p->setParent(this);
	return static_cast<Item*>(p);
}

}
}
