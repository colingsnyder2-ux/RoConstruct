// =============================================================================
// AutoRecover_005ff4c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ff4c0.cpp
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

// INFERRED: no Mouse header was provided, so the class layout is reconstructed here.
// The target is a compiler-generated adjustor thunk: `this -= 16`, then a jump to
// Mouse's vector deleting destructor. The compiler emits it when Mouse has a
// secondary polymorphic base at offset 16 whose virtual destructor Mouse overrides.
namespace RBX
{

// INFERRED: primary base occupying the first 16 bytes (vptr + 12 bytes of data).
struct MousePrimaryBase {
    int pad[3];
    virtual ~MousePrimaryBase() {}
};

// INFERRED: secondary polymorphic base at offset 16 (an interface-like base).
struct MouseSecondaryBase {
    virtual ~MouseSecondaryBase() {}
};

class Mouse : public MousePrimaryBase, public MouseSecondaryBase {
public:
    Mouse();
    virtual ~Mouse();
    int state;
};

Mouse::Mouse() : state(0) {}

Mouse::~Mouse() {}

} // namespace RBX
