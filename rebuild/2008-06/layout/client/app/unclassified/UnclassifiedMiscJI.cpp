// =============================================================================
// AutoRecover_00545550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00545550.cpp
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

// INFERRED: std::set<int> _Buyheadnode-style init; only the code up to the jmp at 0x54562a is shown.
// INFERRED: allocators sit at this+0xc (node alloc) and this+0x10 (pointer alloc).
extern "C" int __fastcall fn_00550e10(void* alloc, int unusedEdx, int count);
extern "C" void __fastcall fn_00550e30(void* alloc, int unusedEdx, int* where, int* value);
// disasm shows "add esp, 4" after each call, so these are cdecl; the inferred __thiscall convention does not match.
extern "C" int fn_0054c630(int node);
extern "C" int fn_0054c640(int node);
extern "C" int fn_00541da0(int node);

struct SetImpl {
    char pad[0xc];
    char nodeAlloc;   // +0xc
    char pad2[3];
    char ptrAlloc;    // +0x10
};

extern "C" void __fastcall fn_00545550(SetImpl* self, int unusedEdx)
{
    int node = fn_00550e10(&self->nodeAlloc, 0, 1);
    int count = 0;
    int nullPtr = 0;

    int left = fn_0054c630(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)left, &nullPtr);
    ++count;

    int nullPtr2 = 0;
    int parent = fn_0054c640(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)parent, &nullPtr2);
    ++count;

    int nullPtr3 = 0;
    int right = fn_00541da0(node);
    fn_00550e30(&self->ptrAlloc, 0, (int*)right, &nullPtr3);
}
