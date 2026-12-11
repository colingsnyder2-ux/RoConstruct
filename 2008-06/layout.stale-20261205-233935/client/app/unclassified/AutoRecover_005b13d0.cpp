// =============================================================================
// AutoRecover_005b13d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b13d0.cpp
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

// INFERRED: actual ABI is cdecl, out-pointer first plus 6 value args (ret 0), not thiscall.
// INFERRED: layout of the 0x28-byte product; vtable at 0x834b20 comes from the disassembly.
struct Local_005b13d0 {
    virtual void f0();
    int pad4;
    int a8, aC, a10;
    int pad14;
    int a18, a1C, a20;
    int pad24;
};

extern "C" void* fn_006a0920(unsigned size);

extern "C" Local_005b13d0** fn_005b13d0(Local_005b13d0** out, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Local_005b13d0* p = 0;
    void* mem = fn_006a0920(0x28);
    if (mem) {
        p = (Local_005b13d0*)mem;
        // vtable store 0x834b20 implied by virtual class; INFERRED
        p->a8 = a2;
        p->aC = a3;
        p->a10 = a4;
        p->a18 = a5;
        p->a1C = a6;
        p->a20 = a7;
        *out = p;
        return out;
    }
    *out = 0;
    return out;
}
