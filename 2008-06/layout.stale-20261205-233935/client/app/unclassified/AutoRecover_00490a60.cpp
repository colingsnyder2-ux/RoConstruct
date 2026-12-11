// =============================================================================
// AutoRecover_00490a60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00490a60.cpp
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

extern "C" char g_0082175c[];
#include <new>

extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)

struct Local_00490a60_RefCount {
    long unused;
    volatile long count;
};

// ContentProvider::CachedContent::~CachedContent (thiscall)
extern "C" void __fastcall fn_00422c60(void* self, int unusedEdx);
// StringConverter<CoordinateFrame>::convertToValue (cdecl)
extern "C" bool __cdecl fn_0060a2f0(void*);

struct Local_00490a60_Payload {
    unsigned long first;
    unsigned long value1;
    Local_00490a60_RefCount* ref1;
    unsigned long value2;
    Local_00490a60_RefCount* ref2;

    __forceinline Local_00490a60_Payload(unsigned long f, unsigned long v1, Local_00490a60_RefCount* r1, unsigned long v2, Local_00490a60_RefCount* r2) {
        first = f;
        value1 = v1;
        ref1 = r1;
        if (ref1)
            _InterlockedIncrement(&ref1->count);
        value2 = v2;
        ref2 = r2;
        if (ref2)
            _InterlockedIncrement(&ref2->count);
    }
};

// INFERRED: object layout from analog (tag, unused, payload)
struct Local_00490a60_Self {
    unsigned long tag;
    unsigned long unused;
    Local_00490a60_Payload payload;
};

// INFERRED: six stack dwords: first, then a 5-dword argument whose tail is destroyed in place
extern "C" Local_00490a60_Self* __fastcall fn_00490a60(Local_00490a60_Self* self, int unusedEdx,
    unsigned long a0, unsigned long a1, Local_00490a60_RefCount* a2,
    unsigned long a3, Local_00490a60_RefCount* a4, unsigned long a5) {
    self->tag = 0;
    if (!fn_0060a2f0(&a0)) {
        new (&self->payload) Local_00490a60_Payload(a0, a1, a2, a3, a4);
        self->tag = (unsigned)g_0082175c;
        fn_00422c60(&a1, 0);
        return self;
    }
    self->tag = 0;
    fn_00422c60(&a1, 0);
    return self;
}
