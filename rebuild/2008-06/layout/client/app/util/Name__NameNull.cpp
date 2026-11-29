// =============================================================================
// Name__NameNull.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/Name__NameNull.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Name.h"
#include <boost/thread/once.hpp>

// Extracted from accepted/App/util/Name.cpp; select only one provider.
static const RBX::Name* nullName;
static void initNullName() {
    nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
const Name& Name::getNullName() {
    static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
    boost::call_once(initNullName, nullNameFlag);
    return *nullName;
}
}
