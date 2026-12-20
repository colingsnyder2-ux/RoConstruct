// =============================================================================
// AutoRecover_0048e5d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048e5d0.cpp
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

extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

struct Control {
    virtual void unused();
    virtual void dispose();
    virtual void destroy();
    volatile long strong;
    volatile long weak;
    void release();
};

__forceinline void Control::release()
{
    if (_InterlockedDecrement(&strong) == 0) {
        dispose();
        if (_InterlockedDecrement(&weak) == 0)
            destroy();
    }
}

struct S {
    void* pointer;
};

// INFERRED: callee takes a pointer to the first of the 5 stack dwords (a by-value record)
extern "C" int __stdcall fn_0048e3b0(unsigned long* a1);

// INFERRED: the 5 stack dwords form a record: 3 words, a ref-count control block pointer, and a trailing dword
extern "C" S* __fastcall fn_0048e5d0(S* self, int unusedEdx,
                                     unsigned long a1, unsigned long a2, unsigned long a3,
                                     Control* control, unsigned long last)
{
    self->pointer = 0;
    fn_0048e3b0(&a1);

    if (control)
        control->release();

    return self;
}
