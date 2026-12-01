// =============================================================================
// AutoRecover_00577690.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00577690.cpp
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

// INFERRED: function-local static with a non-trivial dtor (atexit thunk at 0x7fd3c0).
// Layout from the stores: 3 dwords, then two bools (0, 1). Returns the object's address.
struct Fn00577690Static {
    int a;
    int b;
    int c;
    bool d;
    bool e;
    Fn00577690Static() : b(0), c(0), a(0), d(false), e(true) {}
    ~Fn00577690Static();
};

Fn00577690Static::~Fn00577690Static() {
    // INFERRED: real dtor body lives at the 0x7fd3c0 thunk; not recovered here.
}

extern "C" Fn00577690Static* fn_00577690()
{
    static Fn00577690Static instance;
    return &instance;
}
