// =============================================================================
// AutoRecover_005964f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005964f0.cpp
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

#include <string>

struct Fn0Vtable {
    void (__cdecl *manager)(const void* src, void* dst, int op);
};

struct Fn0 {
    Fn0Vtable* vtable;
    int pad;
    char buf[24];
    Fn0() : vtable(0) {}
    Fn0(const Fn0& o) : vtable(0) {
        if (o.vtable) {
            vtable = o.vtable;
            o.vtable->manager(o.buf, buf, 0);
        }
    }
    ~Fn0() {
        if (vtable) {
            if (vtable->manager)
                vtable->manager(buf, buf, 1);
            vtable = 0;
        }
    }
};

struct BoundTask {
    char base[0x40];
    int field40;
};

extern "C" void __fastcall fn_00596340(BoundTask* self, int unusedEdx, Fn0 f, std::string s);

extern "C" BoundTask* __fastcall fn_005964f0(BoundTask* self, int unusedEdx,
                                             Fn0 f, std::string s, int a16)
{
    fn_00596340(self, 0, f, s);
    // INFERRED: the store at +0x40 reads stack arg 8 (E+0x58), the first dword of the string slot, not arg 16.
    self->field40 = *(int*)&s;
    return self;
}
