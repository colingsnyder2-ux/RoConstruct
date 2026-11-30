// =============================================================================
// AutoRecover_0045ec80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045ec80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "stats/Stats.h"

// INFERRED: the target type of the RTDynamicCast (type descriptor 0x9320f4) is Stats::Item,
// so a Stats::Item only accepts other Stats::Items as children.
bool RBX::Stats::Item::askAddChild(const RBX::Instance* instance) const
{
    return dynamic_cast<const RBX::Stats::Item*>(instance) != 0;
}
