// =============================================================================
// AutoRecover_0062d7e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0062d7e0.cpp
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

// INFERRED: no headers were provided, so the real RBX::ForceField hierarchy is unknown.

namespace RBX
{

// INFERRED: primary base, 16 bytes (vptr + 12 bytes of data)
struct ForceFieldPrimaryBase {
    ForceFieldPrimaryBase() {}
    virtual ~ForceFieldPrimaryBase() {}
    int pad[3];
};

// INFERRED: secondary base located at offset 16
struct ForceFieldSecondaryBase {
    ForceFieldSecondaryBase() {}
    virtual ~ForceFieldSecondaryBase() {}
};

class ForceField : public ForceFieldPrimaryBase, public ForceFieldSecondaryBase {
public:
    ForceField();
    virtual ~ForceField();
};

// INFERRED: out-of-line constructor so the vtable (and its adjustor thunks) is emitted here
ForceField::ForceField()
{
}

ForceField::~ForceField()
{
}

} // namespace RBX
