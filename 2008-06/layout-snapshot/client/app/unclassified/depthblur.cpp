// =============================================================================
// AutoRecover_007efb40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007efb40.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: minimal local declaration of RBX::Name; no header path was shown.
namespace RBX
{
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: global at 0x96ee18 holds the pointer to the declared Name (LDraw2RobloxMap).
extern const RBX::Name* g_0096ee18;

extern "C" void fn_007efb40()
{
    g_0096ee18 = &RBX::Name::declare("LDraw2RobloxMap", -1);
}
