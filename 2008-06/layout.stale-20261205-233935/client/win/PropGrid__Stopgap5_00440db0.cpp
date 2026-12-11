// =============================================================================
// PropGrid__Stopgap5_00440db0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid__Stopgap5_00440db0.cpp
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

// INFERRED: 00440db0 = XTP property-grid item ctor (base 0043ea20, vtables 00815524/008154c4/008154bc, then fn_007119f0 with a CString literal at 00815620). SEH not reproduced.
#include <afx.h>
extern "C" {
extern char g_00815524[], g_008154c4[], g_008154bc[], g_00815620[];
void __fastcall fn_0043ea20(void* self, int edx, void* a, void* b);
void __fastcall fn_007119f0(void* self, int edx, CString s);
void* __fastcall fn_00440db0(char* self, int edx, void* a, void* b) {
    fn_0043ea20(self, 0, a, b);
    *(void**)self = g_00815524;
    *(void**)(self + 0x20) = g_008154c4;
    *(void**)(self + 0x10c) = g_008154bc;
    fn_007119f0(self, 0, CString(g_00815620));
    return self;
}
}
#pragma comment(linker, "/alternatename:_fn_00440db0=@fn_00440db0@8")
#pragma comment(linker, "/alternatename:_func_00440db0=@fn_00440db0@8")
#pragma comment(linker, "/alternatename:@func_00440db0@8=@fn_00440db0@8")
