// =============================================================================
// NetworkMiscQ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscQ.cpp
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

// 00496f50: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "Network/Players.h"

template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type);

#include <new>

extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)

struct RefCount {
    long unused;
    volatile long count;
};

struct Argument {
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;
    unsigned long unused;
};

// StringConverter<CoordinateFrame>::convertToValue (cdecl, returns bool)
extern "C" bool __cdecl fn_0060a2f0(void*);
// ContentProvider::CachedContent::~CachedContent (thiscall, ecx = &arg)
extern "C" void __fastcall fn_00422c60(Argument* self);

// INFERRED: unknown global at 0x00821ca0 (likely a vtable / type tag); only its address is stored
extern "C" void* g_00821ca0;

struct Payload {
    unsigned long first;
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;

    __forceinline Payload(unsigned long, const Argument&);
};

__forceinline Payload::Payload(unsigned long value, const Argument& arg) {
    first = value;
    value1 = arg.value1;
    ref1 = arg.ref1;
    if (ref1)
        _InterlockedIncrement(&ref1->count);
    value2 = arg.value2;
    ref2 = arg.ref2;
    if (ref2)
        _InterlockedIncrement(&ref2->count);
}

// INFERRED: object layout (tag at +0, payload at +8)
struct S {
    void* tag;
    unsigned long unused;
    Payload payload;
};

// INFERRED: the five dwords after 'first' on the stack form a by-value Argument
extern "C" S* __fastcall fn_00492ea0(S* self, int unusedEdx, unsigned long first, Argument arg) {
    self->tag = 0;
    if (!fn_0060a2f0(&first)) {
        new (&self->payload) Payload(first, arg);
        self->tag = &g_00821ca0;
        fn_00422c60(&arg);
        return self;
    }
    self->tag = 0;
    fn_00422c60(&arg);
    return self;
}
