// =============================================================================
// AutoRecover_005b2e80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2e80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
