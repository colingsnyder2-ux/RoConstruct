// =============================================================================
// AutoRecover_0041e550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/unclassified/AutoRecover_0041e550.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h" // INFERRED: Instance.h lives under v8tree/, not v8datamodel/
#include "v8datamodel/Decal.h" // INFERRED: header that declares RBX::Texture

namespace RBX
{

// INFERRED: explicit instantiation of the vendor template
// Creatable<Instance>::create<T>() { return boost::shared_ptr<T>(new T(), Deleter()); }
template boost::shared_ptr<Texture> Creatable<Instance>::create<Texture>();

}
