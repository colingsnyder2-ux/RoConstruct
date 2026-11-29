// =============================================================================
// AutoRecover_00473790.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00473790.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

// INFERRED: the listed convention (cdecl, 1 arg) does not match the disassembly.
// There is no push before the call and ecx still holds `this`, so this is a
// __thiscall member, declared here as __fastcall with the object pointer only.
extern "C" void __fastcall fn_00472920(void* self);

// INFERRED: this is a scalar deleting destructor. It runs the destructor body
// (fn_00472920), frees the object if bit 0 of the flags argument is set, and
// returns `this`.
extern "C" void* __fastcall fn_00473790(void* self, int unusedEdx, unsigned int flags)
{
    fn_00472920(self);
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
