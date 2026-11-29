// =============================================================================
// AutoRecover_0053f9e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f9e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "G3D/Vector3.h"

// INFERRED: cdecl helper taking Vector3*; threshold double at 0x82cef8 is unknown, 1e-5 guessed.
extern "C" bool fn_0053f9e0(const G3D::Vector3* v)
{
    if (!v->isFinite())
        return false;
    for (int i = 0; i < 3; ++i) {
        if (!(G3D::abs((double)(*v)[i]) > 1e-5))
            return false;
    }
    return true;
}
