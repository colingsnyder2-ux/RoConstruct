// =============================================================================
// AutoRecover_005b2e60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2e60.cpp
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

// INFERRED: No Hat header was provided, so this is a minimal local reconstruction.

namespace RBX
{

// INFERRED: primary base occupying 0x24 bytes (vptr + 32 bytes of data)
struct HatPrimaryBase {
    int data[8];
    HatPrimaryBase();
    virtual ~HatPrimaryBase();
};

// INFERRED: secondary polymorphic base placed at offset 0x24
struct HatSecondaryBase {
    int extra;
    HatSecondaryBase();
    virtual ~HatSecondaryBase();
};

class Hat : public HatPrimaryBase, public HatSecondaryBase {
public:
    Hat();
    virtual ~Hat();
};

// INFERRED: defining the constructor and destructor here makes the compiler
// emit Hat's vftables, the vector deleting destructor and its adjustor{36} thunk.
Hat::Hat() {}
Hat::~Hat() {}

} // namespace RBX
