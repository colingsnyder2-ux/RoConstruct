// =============================================================================
// AutoRecover_00464c60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00464c60.cpp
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

// INFERRED: field layout comes from the disassembly offsets; the types are guesses.
// INFERRED: the by-value 8-byte argument has a user-defined copy constructor
// (this forces the sub esp,8 / saved-esp pattern seen in the original).
// INFERRED: the code after the virtual call is a catch(...) funclet, and the listener
// pointer at +0xc is cleared after the try/catch.

struct EightBytes {
    unsigned int a;
    unsigned int b;
    EightBytes() : a(0), b(0) {}
    EightBytes(const EightBytes& o) : a(o.a), b(o.b) {}
};

struct EventDataLike;

struct ListenerTarget {
    // INFERRED: virtual slot 2 (vtable + 8) is thiscall, takes (int, EightBytes by value).
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int arg, EightBytes pair);
};

struct EventDataLike {
    int             field0;
    int             field4;
    int             field8;
    ListenerTarget* listener;   // +0x0c
    EightBytes      pair;       // +0x10, +0x14
};

// MarshaledListener<Instance, DescendantAdded, ...>::remove(EventData*)
extern "C" void __fastcall fn_004574b0(ListenerTarget* self, int unusedEdx, EventDataLike* arg);

extern "C" void __fastcall fn_00464c60(EventDataLike* self, int unusedEdx)
{
    if (self->listener) {
        try {
            fn_004574b0(self->listener, 0, self);
            self->listener->slot2(self->field4, self->pair);
        } catch (...) {
        }
        self->listener = 0;
    }
}
