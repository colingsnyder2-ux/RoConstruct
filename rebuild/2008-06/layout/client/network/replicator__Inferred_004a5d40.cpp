// =============================================================================
// replicator__Inferred_004a5d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__Inferred_004a5d40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_004a5d40 (placeholder name for 004a5d40 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "reflection/object.h"
#include "reflection/member.h"
#include "reflection/descriptor.h"
#include "util/Name.h"

namespace RBX
{

std::string __stdcall sub_004a5d40(const Reflection::MemberDescriptor* desc)
{
	return desc->owner.name.toString() + ":" + desc->name.toString();
}

}
