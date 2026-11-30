// =============================================================================
// AutoRecover_007efca0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007efca0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the real Name header path is unknown, so RBX::Name is declared minimally here to avoid guessing an include.
namespace RBX
{
    class Name {
    public:
        static const Name& declare(const char* name, int index);
    };
}

// INFERRED: global is a reference to the interned Name (stores the returned pointer at 0x96ee44).
const RBX::Name& tag_mapping_fidelity = RBX::Name::declare("mapping_fidelity", -1);
