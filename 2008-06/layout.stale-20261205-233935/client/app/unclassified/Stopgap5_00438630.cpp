// =============================================================================
// Stopgap5_00438630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap5_00438630.cpp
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

// INFERRED: 00438630 = XTP property-grid lookup-or-create by name (std::string at arg+4). Callee fn_006fa3b0 is
#include <string>
extern "C" {
void* __fastcall fn_006fa3b0(void* self, int edx, const char* name, int flag);
int   __fastcall fn_00712460(void* self, int edx);
void* __fastcall fn_00716f60(void* self, int edx);
void  __fastcall fn_007117e0(void* self, int edx);
void* __fastcall fn_00438630(void* self, int edx, char* arg) {
    const char* s = ((std::string*)(arg + 4))->c_str();
    void* r = fn_006fa3b0(self, 0, s, 0);
    int found = fn_00712460(*(void**)((char*)r + 0xe4), 0);
    if (found) return (void*)found;
    void* it = fn_00716f60(fn_006fa3b0(self, 0, s, 0), 0);
    fn_007117e0(it, 0);
    return it;
}
}
#pragma comment(linker, "/alternatename:_fn_00438630=@fn_00438630@4")
#pragma comment(linker, "/alternatename:_func_00438630=@fn_00438630@4")
#pragma comment(linker, "/alternatename:@func_00438630@4=@fn_00438630@4")
