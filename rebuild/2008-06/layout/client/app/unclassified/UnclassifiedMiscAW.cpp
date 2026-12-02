// =============================================================================
// AutoRecover_0060cbd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0060cbd0.cpp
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

// No class header was provided, so this file uses a minimal local stand-in class.
// INFERRED: BallBlockContact is the root of its own vtable chain. The
// disassembly stores only its own vtable (0x8436e8) and calls no base
// destructor before the conditional operator delete.
// INFERRED: the original body has the scalar-deleting shape: it tests only
// bit 0 and has no vector-delete branch. The ??_E name probably comes from
// identical-COMDAT folding of ??_G and ??_E in the original link.
namespace RBX
{

class BallBlockContact {
public:
    virtual ~BallBlockContact();
};

// INFERRED: an empty out-of-line virtual destructor acts as the key function.
// It forces the vtable and its deleting destructor to be emitted in this TU,
// and /Ob2 inlines it so only the vtable-pointer reset remains.
BallBlockContact::~BallBlockContact()
{
}

} // namespace RBX
