// =============================================================================
// AutoRecover_005b2e80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2e80.cpp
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

// INFERRED: no Hat header is available. The target is the compiler-generated

namespace RBX
{

// INFERRED: primary polymorphic base, 16 bytes (vptr + 12 bytes of data)
class HatPrimaryBase {
public:
    HatPrimaryBase();
    virtual ~HatPrimaryBase();
    int pad[3];
};

// INFERRED: secondary polymorphic base placed at offset 16 inside Hat
class HatSecondaryBase {
public:
    HatSecondaryBase();
    virtual ~HatSecondaryBase();
};

class Hat : public HatPrimaryBase, public HatSecondaryBase {
public:
    Hat();
    virtual ~Hat();   // INFERRED: defined elsewhere (real Hat destructor)
};

// Out-of-line constructor makes the compiler emit the vtable, which in turn
// emits the destructor adjustor thunk for the secondary base.
Hat::Hat()
{
}

} // namespace RBX
