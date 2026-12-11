// =============================================================================
// AutoRecover_00552ec0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552ec0.cpp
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

// INFERRED: this looks like std::vector<T>::pop_back with a 4-byte element;
// [this+0x10] is _Mylast and fn_00552fd0 is empty().
struct PodVec4 {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    char* last; // +0x10
};

// INFERRED: the disassembly pushes no stack args for this call, so the
// 2 stack args in the supplied declaration are dropped. Returns bool in al.
extern "C" unsigned char __fastcall fn_00552fd0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005467b0(void* self, int unusedEdx, void* first, void* last);

extern "C" void __fastcall fn_00552ec0(PodVec4* self, int unusedEdx)
{
    if (!fn_00552fd0(self, 0)) {
        fn_005467b0(self, 0, self->last - 4, self->last);
        self->last = self->last - 4;
    }
}
