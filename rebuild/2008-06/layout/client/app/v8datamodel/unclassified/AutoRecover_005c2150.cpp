// =============================================================================
// AutoRecover_005c2150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/AutoRecover_005c2150.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/Selection.h"

namespace RBX
{

// INFERRED: the vendor code is the header template Creatable<Instance>::create<T>(),
// which builds boost::shared_ptr<T>(new T(), Deleter()). The previous attempt
// failed because the explicit specialization syntax didn't match the declaration,
// so this uses an explicit instantiation instead. That emits the function from
// the header definition.
template boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>();

}
