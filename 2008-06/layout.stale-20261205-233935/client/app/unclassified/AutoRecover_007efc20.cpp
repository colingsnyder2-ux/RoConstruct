// =============================================================================
// AutoRecover_007efc20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007efc20.cpp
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

// INFERRED: Name is declared locally because no header was shown; the real one is in the RBX headers.
namespace RBX
{
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: tag_part is a global reference to the interned Name "part" (stored as a pointer at 0x96ee34).
extern const RBX::Name& tag_part;
const RBX::Name& tag_part = RBX::Name::declare("part", -1);
