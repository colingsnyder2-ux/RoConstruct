// =============================================================================
// AutoRecover_007efbc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007efbc0.cpp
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

// INFERRED: no Name header was shown, so RBX::Name is declared locally with only the static declare() the initializer calls.
namespace RBX
{
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: tag_ldraw_code is a global const RBX::Name& (the mangled name has no namespace).
// The compiler generates its dynamic initializer, which calls declare("ldraw_code", -1)
// and stores the returned reference.
const RBX::Name& tag_ldraw_code = RBX::Name::declare("ldraw_code", -1);
