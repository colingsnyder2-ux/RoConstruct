// =============================================================================
// AutoRecover_00637470.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00637470.cpp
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

// INFERRED: all types are guesses, since no class headers were available. This does not model the

#include <new>

extern "C" int fn_006a0920(int a1);                // operator new
// INFERRED: callee pops its two args (no add esp after the call), so stdcall.
extern "C" void* __stdcall fn_00636b50(const char* a, const char* b);
extern "C" void __fastcall fn_00563c60(void* self, int unusedEdx, void* classDesc,
                                       int autoPtrNull, int arg6); // TypedPropertyDescriptor<int> ctor

// INFERRED: vtable symbols, addresses unknown in the relinked exe.
extern "C" char g_00848bb4[];   // property descriptor vtable
extern "C" char g_0084830c[];   // accessor vtable

struct AccessorObj {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by this function)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct PropDesc {
    void*        vtbl;      // +0x00
    char         base[0x14];
    AccessorObj* accessor;  // +0x18
};

extern "C" PropDesc* __fastcall fn_00637470(PropDesc* self, int unusedEdx,
                                            const char* name, const char* category,
                                            int arg3, int arg4, int arg5, int arg6)
{
    fn_00563c60(self, 0, fn_00636b50(name, category), 0, arg6);
    self->vtbl = (void*)g_00848bb4;

    AccessorObj* p = (AccessorObj*)fn_006a0920(0x18);
    AccessorObj* n;
    if (p) {
        p->vtbl = (void*)g_0084830c;
        p->owner = self;
        p->a = arg3;
        p->b = arg4;
        p->c = arg5;
        n = p;
    } else {
        n = 0;
    }

    AccessorObj* old = self->accessor;
    if (n != old) {
        if (old)
            ::operator delete(old);
    }
    self->accessor = n;
    return self;
}
