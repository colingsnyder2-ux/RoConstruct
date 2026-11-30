// =============================================================================
// AutoRecover_00682cc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00682cc0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: header path for RBX::Reflection::SignatureDescriptor; the real header name was not shown.
#include <list>
#include <stdexcept>
#include "reflection/Reflection.h"

// Explicitly instantiate the vendor std::list<Item>::_Incsize
// (max_size() - _Mysize < _Count -> throw length_error("list<T> too long"); _Mysize += _Count).
template void std::list<
    RBX::Reflection::SignatureDescriptor::Item,
    std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Incsize(unsigned int);
