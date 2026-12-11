// =============================================================================
// AutoRecover_005441a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005441a0.cpp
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

#include <new>

// INFERRED: object layout unknown; allocator lives at self+0xc (ecx+0xc passed to allocate).
extern "C" int __fastcall fn_00550e10(void* alloc, int unusedEdx, int count);
extern "C" int __fastcall fn_00545a10(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

// INFERRED: target is unnamed; the disassembly shows 5 stack args read from [ebp+8..0x18] (last one a byte).
extern "C" void* __fastcall fn_005441a0(char* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    void* where = (void*)fn_00550e10(self + 0xc, 0, 1);
    void* mem = ::operator new(0x18, where);
    void* node = 0;
    if (mem)
        node = (void*)fn_00545a10(mem, 0, a1, a2, a3, a4, a5);
    return node;
}
