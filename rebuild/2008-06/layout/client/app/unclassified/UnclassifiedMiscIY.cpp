// =============================================================================
// AutoRecover_00540710.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540710.cpp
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

// INFERRED: vector-like container erase(); layout and arg types from disassembly only.
struct Obj40710 {
    int pad[4];
    char* last; // +0x10
};

extern "C" char* fn_00545e60(char* first, char* last, char* dest);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00540710(Obj40710* self, int unusedEdx, int a1, int a2, int a3)
{
    fn_00545e60((char*)a3 + 4, self->last, (char*)a3);
    fn_005414a0(self, 0, (int)(self->last - 4), (int)self->last);
    self->last = self->last - 4;
    fn_00541360(self, 0, a1, a2, a3);
    return a1;
}
