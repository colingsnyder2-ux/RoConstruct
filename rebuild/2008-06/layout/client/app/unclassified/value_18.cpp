// =============================================================================
// AutoRecover_00634410.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00634410.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>
// INFERRED: boost::any::holder<function<void(shared_ptr<Instance>)>>::clone() is `new holder(held)`.
// fn_006a0920 is operator new(size); fn_006343a0 is the holder copy constructor (held = this+8).
extern "C" void* __cdecl fn_006a0920(unsigned int size);
extern "C" void* __fastcall fn_006343a0(void* self, int unusedEdx, void* heldSrc);

extern "C" void* __fastcall fn_00634410(char* self, int unusedEdx)
{
    void* mem = fn_006a0920(0x28);
    if (!mem)
        return 0;
    return fn_006343a0(mem, 0, self + 8);
}
