// =============================================================================
// AutoRecover_00541400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541400.cpp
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

// INFERRED: layout of the clipper object and the 8-byte sort pair; only the field at +0x10 is used here.
struct ClipperSelf {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    int endPtr; // +0x10: end of vertex array
};

struct SortedPair {
    int a;
    int b;
};

extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
// ConvexHull2<float>::SortedVertex::operator!=
extern "C" bool __fastcall fn_00540f20(SortedPair* self, int unusedEdx, SortedPair* other);
// stdext::unchecked_copy<Vertex*,Vertex*>
extern "C" int __cdecl fn_00545e60(int first, int last, int dest);

extern "C" SortedPair* __fastcall fn_00541400(ClipperSelf* self, int unusedEdx, SortedPair* ret,
                                              int a1, int a2, int a3, int a4)
{
    SortedPair first;
    SortedPair second;

    fn_00541360(self, 0, (int)&first, a1, a2);
    fn_00541360(self, 0, (int)&second, a3, a4);

    if (fn_00540f20(&first, 0, &second)) {
        int newEnd = fn_00545e60(second.b, self->endPtr, first.b);
        fn_005414a0(self, 0, newEnd, self->endPtr);
        self->endPtr = newEnd;
    }

    ret->a = first.a;
    ret->b = first.b;
    return ret;
}
