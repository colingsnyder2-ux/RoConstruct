// =============================================================================
// AutoRecover_005528e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005528e0.cpp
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

// INFERRED: layout from offsets only; vector at +0xc, count at +0x24.
struct Node {
    char pad[0xc];
    char vec[0x18];
    int count;
};

extern "C" int __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" void __fastcall fn_00546210(void* self, int unusedEdx, int* v);
extern "C" int* __fastcall fn_00552e60(void* self, int unusedEdx, int a1);
extern "C" Node* __fastcall fn_005529b0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, Node* a2);

extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, Node* a2)
{
    while (1) {
        if (fn_00546320(a2->vec, 0) == a2->count) {
            fn_00546210(a2->vec, 0, &a1);
            a2->count++;
            return 1;
        }
        int v = *fn_00552e60(a2->vec, 0, a2->count);
        Node* r = fn_005529b0(self, 0, v);
        if (r == a2) {
            a2->count++;
            continue;
        }
        *fn_00552e60(a2->vec, 0, a2->count) = a1;
        return fn_005528e0(self, 0, v, r) + 1;
    }
}
