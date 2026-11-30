// =============================================================================
// AutoRecover_007efc60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007efc60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no native header for RBX::Name was shown, so a minimal local declaration is used.
namespace RBX
{
    class Name {
    public:
        static const Name& declare(const char* name, int index);
    };
}

// INFERRED: a file-static reference, which is what produces a plain dynamic initializer
// that stores the returned address into a global (0x96ee3c).
static const RBX::Name& tag_description = RBX::Name::declare("description", -1);
