// =============================================================================
// AutoRecover_005ec170.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ec170.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

namespace RBX
{
    // INFERRED: no NormalId header was shown, so the enum is declared locally. Values follow the 2007 donor usage (NORM_X_NEG, NORM_UNDEFINED).
    enum NormalId
    {
        NORM_X = 0,
        NORM_Y = 1,
        NORM_Z = 2,
        NORM_X_NEG = 3,
        NORM_Y_NEG = 4,
        NORM_Z_NEG = 5,
        NORM_UNDEFINED = 6
    };

    NormalId intToNormalId(int value)
    {
        return static_cast<NormalId>(value);
    }
}
