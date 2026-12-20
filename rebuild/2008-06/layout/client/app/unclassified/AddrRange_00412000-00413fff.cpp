// =============================================================================
// AddrRange_00412000-00413fff.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_00412000-00413fff.cpp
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

extern "C" char g_0080e960[];   // INFERRED: unnamed global at 0x0080e960 in the original
#include <new>

// INFERRED: no CopyVerb / EditSelectionVerb header was available, so the
// compiler-generated vector deleting destructor is written out by hand
// with a file-local object type.
struct Local_004138f0 {
    void* vtable;
};

// RBX::EditSelectionVerb::~EditSelectionVerb (thiscall)
extern "C" void __fastcall fn_0057e050(Local_004138f0* self, int unusedEdx);

extern "C" Local_004138f0* __fastcall fn_004138f0(Local_004138f0* self, int unusedEdx, unsigned int flags)
{
    // INFERRED: ((int)&g_0080e960) is the CopyVerb vtable address
    self->vtable = (void*)((int)&g_0080e960);
    // pass the incoming edx through so the compiler emits no edx setup
    fn_0057e050(self, unusedEdx);
    if (flags & 1) {
        ::operator delete((void*)self);
    }
    return self;
}
