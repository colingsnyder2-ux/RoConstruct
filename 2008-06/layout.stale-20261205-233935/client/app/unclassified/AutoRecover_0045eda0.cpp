// =============================================================================
// AutoRecover_0045eda0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045eda0.cpp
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

// INFERRED: no class headers were available, and the target is a compiler-generated
// adjustor thunk (this -= 16, then jump to the vector deleting destructor).
// It cannot be written by hand, so this models the layout that makes MSVC emit it:
// TypedMemItem has a primary base and a secondary polymorphic base at offset 16,
// and overrides the secondary base's virtual destructor.
// The class and base names are guesses.

namespace RBX
{
namespace Stats
{

struct ItemBase {            // INFERRED: primary base, 16 bytes (vptr + 12 bytes)
    virtual ~ItemBase() {}
    int pad[3];
};

struct SecondaryBase {       // INFERRED: secondary polymorphic base at offset 16
    virtual ~SecondaryBase() {}
};

class TypedMemItem : public ItemBase, public SecondaryBase {
public:
    TypedMemItem();
    virtual ~TypedMemItem();
    int value;
};

// The constructor forces emission of the vftable, which in turn emits the
// destructor thunks for the secondary base.
TypedMemItem::TypedMemItem() : value(0) {}

TypedMemItem::~TypedMemItem() {}

} // namespace Stats
} // namespace RBX
