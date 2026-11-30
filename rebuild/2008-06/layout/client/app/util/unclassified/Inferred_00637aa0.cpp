// =============================================================================
// Inferred_00637aa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/Inferred_00637aa0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00637aa0 (placeholder name for 00637aa0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "G3D/Color3.h"
#include "reflection/signal.h"

namespace RBX
{
void sub_00637aa0(void* function_obj_ptr, G3D::Color3 a0)
{
	typedef Reflection::SignalDescImpl<1, void(G3D::Color3)>::GenericSlotAdapter FunctionObj;
	FunctionObj* f = reinterpret_cast<FunctionObj*>(function_obj_ptr);
	(*f)(a0);
}
}
