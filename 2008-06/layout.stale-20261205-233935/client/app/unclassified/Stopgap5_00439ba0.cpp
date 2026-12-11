// =============================================================================
// Stopgap5_00439ba0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap5_00439ba0.cpp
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

// INFERRED: 00439ba0 = XTP property-grid: find insertion index of arg's name in the sorted child list (CString compare), insert, register slots.
#include <afx.h>
extern "C" {
void* __fastcall fn_00438630(void* self, int edx, void* name);
void* __fastcall fn_00712420(void* self, int edx, int idx);
CString* __fastcall fn_00437ea0(void* self, int edx, CString* out);
void* __fastcall fn_00712790(void* self, int edx, int idx, void* item);
void** __fastcall fn_005644a0(void* self, int edx, void** key);
void* __fastcall fn_004213a0(void* self, int edx, void** key);
void* __fastcall fn_00439ba0(char* self, int edx, char* a) {
    void* list0 = *(void**)(a + 0x12c);
    char* r = (char*)fn_00438630(self, 0, *(void**)((char*)list0 + 8));
    void* lst = *(void**)(r + 0xc0);
    int i = 0;
    while (i < *(int*)((char*)lst + 0x28)) {
        CString s1, s2;
        CString* p1 = fn_00437ea0(fn_00712420(lst, 0, i), 0, &s1);
        CString* p2 = fn_00437ea0(a, 0, &s2);
        bool lt = p2->Compare(p1->GetString()) < 0;
        if (!lt) break;
        lst = *(void**)(r + 0xc0);
        ++i;
    }
    fn_00712790(r, 0, i, a);
    void* tmp = *(void**)(a + 0x12c);
    void** slot = fn_005644a0(self + 0x1b4, 0, &tmp);
    *slot = a + 0x10c;
    tmp = a + 0x10c;
    return fn_004213a0(self + 0x19c, 0, &tmp);
}
}
#pragma comment(linker, "/alternatename:_fn_00439ba0=@fn_00439ba0@4")
#pragma comment(linker, "/alternatename:_func_00439ba0=@fn_00439ba0@4")
#pragma comment(linker, "/alternatename:@func_00439ba0@4=@fn_00439ba0@4")
