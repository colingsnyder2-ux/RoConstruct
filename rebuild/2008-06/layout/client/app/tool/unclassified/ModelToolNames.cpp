// =============================================================================
// ModelToolNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/unclassified/ModelToolNames.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "tool/ModelTools.h"
#include "StandardVerbs.h"

namespace RBX
{
char sAnchorTool[] = "Anchor";
char sLockTool[] = "Lock";
template<> const Name& Named<ModelTool, sAnchorTool>::getName() const
{
    return NativeToolName<AnchorTool>::get();
}
template<> const Name& Named<ModelTool, sLockTool>::getName() const
{
    return NativeToolName<LockTool>::get();
}
}
