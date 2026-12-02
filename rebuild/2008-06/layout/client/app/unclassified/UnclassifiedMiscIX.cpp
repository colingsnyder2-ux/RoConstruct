// =============================================================================
// AutoRecover_00540690.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540690.cpp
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

// INFERRED: the object is a std::vector<int>-like container (size()/capacity() helpers
// are mis-named in the symbol comments); the field at +0x10 is the "last" iterator used
// by the in-place fill path.
struct IntVecLike {
    int pad0[4];
    int last;   // +0x10
};

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);   // size()
extern "C" unsigned __fastcall fn_005462e0(void* self, int unusedEdx);   // capacity()
extern "C" int __fastcall fn_00541540(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

extern "C" void __fastcall fn_00540690(IntVecLike* self, int unusedEdx, int value)
{
    if (fn_00546320(self, 0) < fn_005462e0(self, 0)) {
        self->last = fn_00541540(self, 0, self->last, 1, value);
    } else {
        int tmp[2];
        int out[2];
        int* p = (int*)fn_00540660(self, 0, (int)tmp);
        int pair[2];
        pair[0] = p[0];
        pair[1] = p[1];
        fn_00541380(self, 0, (int)out, pair[0], pair[1], value);
    }
}
