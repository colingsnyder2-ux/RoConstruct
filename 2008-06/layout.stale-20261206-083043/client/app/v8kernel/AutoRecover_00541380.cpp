// =============================================================================
// AutoRecover_00541380.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541380.cpp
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

// INFERRED: this looks like std::vector<T>::insert(iterator where, const T& val), returning
// the new iterator through a hidden sret pointer (a1). The checked iterator is 8 bytes
// (a2/a3). It calls _Insert_n(where, 1, val) and returns begin() + offset.

extern "C" int __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540630(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00544500(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00542a50(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+ with hidden return pointer, three stack args
extern "C" int __fastcall fn_00546770(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00541380(void* self, int unusedEdx, int a1, int a2, int a3, int a4)
{
    int tmp1[2];
    int tmp2[2];
    int offset;

    if (fn_00546320(self, 0) == 0)
        offset = 0;
    else
        offset = fn_00544500(&a2, 0, fn_00540630(self, 0, (int)tmp1));

    fn_00542a50(self, 0, a2, a3, 1, a4);
    fn_00546770((void*)fn_00540630(self, 0, (int)tmp2), 0, (int)tmp2, a1, offset);
    return a1;
}
