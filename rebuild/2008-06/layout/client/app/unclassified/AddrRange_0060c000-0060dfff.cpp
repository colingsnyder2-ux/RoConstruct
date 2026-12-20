// =============================================================================
// AddrRange_0060c000-0060dfff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_0060c000-0060dfff.cpp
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

// INFERRED: no BallBallContact header excerpt was provided, so the class is not
// defined here (that would export duplicate symbols). A file-local stand-in with
// a vptr and an inline virtual destructor models the compiler-generated deleting
// destructor, which stores the vptr, calls operator delete(this) when bit 0 of
// the flag is set, and returns this.
struct Local_0060cb70 {
    virtual ~Local_0060cb70() {}
};

// INFERRED: ??_E cannot be written directly, so the body is spelled out by hand.
// The explicit destructor call inlines the vptr store.
extern "C" void* __fastcall fn_0060cb70(Local_0060cb70* self, int unusedEdx, unsigned int flags)
{
    self->Local_0060cb70::~Local_0060cb70();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}
