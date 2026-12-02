// =============================================================================
// AutoRecover_005fc0a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005fc0a0.cpp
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

extern "C" int __fastcall fn_005fbff0(void* self, int unusedEdx, int a1);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout from disassembly; vector-like container of 8-byte elements (begin +0xc, end +0x10).
struct PairVec {
    char pad[0xc];
    struct Elem { int first; int second; } *begin;
    Elem* end;
};

struct Target {
    char pad[0x108];
    PairVec* vec;
};

extern "C" bool __fastcall fn_005fc0a0(Target* self, int unusedEdx, unsigned int index)
{
    PairVec* v = self->vec;
    unsigned int size = v ? (unsigned int)(v->end - v->begin) : 0;
    if (index > size)
        return false;
    unsigned int i = index - 1;
    if (i >= (unsigned int)(v->end - v->begin))
        _invalid_parameter_noinfo();
    fn_005fbff0(self, 0, v->begin[i].first);
    return true;
}
