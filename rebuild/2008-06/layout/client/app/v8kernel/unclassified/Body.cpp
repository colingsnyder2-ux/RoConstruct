// =============================================================================
// Body.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/unclassified/Body.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: RBX::Body::sub_005e7370 (placeholder name for 005e7370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8kernel/Body2008.h"

int RBX::Body::sub_005e7370() const
{
    if (const Body* p = getParent())
        return p->sub_005e7370() + 1;
    return 1;
}
