// =============================================================================
// Stopgap5_0042edd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap5_0042edd0.cpp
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

// INFERRED: 0042edd0 = stdcall(obj): format a name string via CString::Format(fmt@00810c38, std::string from fn_005a6bc0) and call obj->vtbl[3](text). SEH not reproduced.
#include <afx.h>
#include <string>
extern "C" {
extern void* g_0096ef44;
extern char g_00810c38[];
void __cdecl fn_005a6bc0(std::string* out, void* v);
void __stdcall fn_0042edd0(void* obj) {
    __declspec(align(4)) char buf[sizeof(std::string)];
    std::string* S = (std::string*)buf;
    fn_005a6bc0(S, g_0096ef44);
    CString C;
    C.Format(g_00810c38, S->c_str());
    ((void (__fastcall*)(void*, int, const char*))(*(void***)obj)[3])(obj, 0, C.GetString());
    S->~basic_string();
}
}
#pragma comment(linker, "/alternatename:_fn_0042edd0=_fn_0042edd0@4")
#pragma comment(linker, "/alternatename:_func_0042edd0=_fn_0042edd0@4")
