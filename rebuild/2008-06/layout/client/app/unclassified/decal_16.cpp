// =============================================================================
// AutoRecover_007f42d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f42d0.cpp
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
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global at 0x976038 holds a pointer to a declared Name; string literal at 0x94a240
extern const char g_0094a240[];
extern const RBX::Name* g_00976038;

extern "C" void fn_007f42d0()
{
    g_00976038 = &RBX::Name::declare(g_0094a240, 1000);
}
