// =============================================================================
// AutoRecover_00618a40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/AutoRecover_00618a40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <boost/shared_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>
// INFERRED: header path for PartInstance (and through it Instance) is a guess
#include "v8datamodel/PartInstance.h"

namespace RBX
{

// The generic template RBX::shared_from<Class>(Class*) is already defined by the
// native headers (the previous attempt's redefinition caused C2995).
// INFERRED: explicit instantiation emits the target symbol from the header's template.
template boost::shared_ptr<PartInstance> shared_from<PartInstance>(PartInstance*);

}
