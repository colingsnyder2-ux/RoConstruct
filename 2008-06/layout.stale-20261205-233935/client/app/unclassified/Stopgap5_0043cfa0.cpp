// =============================================================================
// Stopgap5_0043cfa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap5_0043cfa0.cpp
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

// INFERRED: 0043cfa0 = XTP property-grid item ctor (base ctor 0043a070 at +0x10c, vtables 008144e4/00814484/00814478, ctx at +0x12c). SEH not reproduced.
#include <string>
extern "C" {
extern char g_008144e4[], g_00814484[], g_00814478[];
void __fastcall fn_00713510(void* self, int edx, const char* s, int a, int b);
void __fastcall fn_0043a070(void* self, int edx, void* a, void* b);
void __fastcall fn_007120e0(void* self, int edx, int flag);
void* __fastcall fn_0043cfa0(char* self, int edx, char* a, void* b) {
    fn_00713510(self, 0, ((std::string*)(*(char**)(a + 4) + 4))->c_str(), 0, 0);
    char* base = self + 0x10c;
    fn_0043a070(base, 0, a, b);
    *(int*)(self + 0xfc) = 1;
    *(void**)self = g_008144e4;
    *(void**)(self + 0x20) = g_00814484;
    *(void**)base = g_00814478;
    *(void**)(self + 0x12c) = a;
    unsigned char f = ((unsigned char (__fastcall*)(void*, int))(*(void***)a)[1])(a, 0);
    fn_007120e0(self, 0, f);
    return self;
}
}
#pragma comment(linker, "/alternatename:_fn_0043cfa0=@fn_0043cfa0@8")
#pragma comment(linker, "/alternatename:_func_0043cfa0=@fn_0043cfa0@8")
#pragma comment(linker, "/alternatename:@func_0043cfa0@8=@fn_0043cfa0@8")
