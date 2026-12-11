// =============================================================================
// AutoRecover_005a4150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a4150.cpp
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

// INFERRED: the target is a compiler-generated adjustor thunk (sub ecx,0x14 / jmp to the
// primary vector deleting destructor). It cannot be written by hand without inline asm,
// so I model the class layout that makes MSVC emit it: a 0x14-byte polymorphic primary
// base plus a second polymorphic base at +0x14 with a virtual destructor.
// A constructor is defined out of line so that the vftables, and with them the
// destructor thunk, are emitted. All base names, members and bodies are guesses.

namespace RBX
{
namespace Stats
{

class ItemBase {
public:
    ItemBase() {}
    virtual ~ItemBase() {}
    char data[16];   // INFERRED: padding so the secondary base lands at +0x14
};

class ItemInterface {
public:
    ItemInterface() {}
    virtual ~ItemInterface() {}
};

class TypedMemItem : public ItemBase, public ItemInterface {
public:
    TypedMemItem();
    virtual ~TypedMemItem();
};

TypedMemItem::TypedMemItem() {}
TypedMemItem::~TypedMemItem() {}

} // namespace Stats
} // namespace RBX
