// =============================================================================
// Exact_NativeDebrisForceFieldLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/Exact_NativeDebrisForceFieldLayout.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stddef.h>
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/ForceField.h"

struct NativeDebrisForceFieldLayout
{
	typedef char DebrisQueue[offsetof(RBX::DebrisService, queue) == 0x130 ? 1 : -1];
	typedef char DebrisMaxItems[offsetof(RBX::DebrisService, maxItems) == 0x150 ? 1 : -1];
	typedef char DebrisTimer[offsetof(RBX::DebrisService, timer) == 0x154 ? 1 : -1];
	typedef char ForceFieldRendered[offsetof(RBX::ForceField, rendered) == 0x140 ? 1 : -1];
	typedef char ForceFieldCycle[offsetof(RBX::ForceField, sparkleCycle) == 0x144 ? 1 : -1];
};

size_t nativeDebrisServiceSize() { return sizeof(RBX::DebrisService); }
size_t nativeForceFieldSize() { return sizeof(RBX::ForceField); }

// The original emits these creators in the units that first create each class.
template boost::shared_ptr<RBX::DebrisService> RBX::Creatable<RBX::Instance>::create<RBX::DebrisService>();
template boost::shared_ptr<RBX::ForceField> RBX::Creatable<RBX::Instance>::create<RBX::ForceField>();
