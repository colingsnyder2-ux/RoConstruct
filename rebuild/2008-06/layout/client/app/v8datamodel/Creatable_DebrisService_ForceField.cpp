// =============================================================================
// Creatable_DebrisService_ForceField.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Creatable_DebrisService_ForceField.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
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
