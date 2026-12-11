// =============================================================================
// Stopgap_0057bbe0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap_0057bbe0.cpp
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

// INFERRED: 0057bbe0 / 005aed20 / 005b2ea0 / 005e1470 are anonymous vector/scalar deleting destructors:
#include <stdlib.h>

extern "C" void __fastcall fn_0057ad70(void* self, int edx);  // RBX::ServiceProvider dtor body
extern "C" void __fastcall fn_005ae730(void* self, int edx);  // RBX::ScriptContext dtor body
extern "C" void __fastcall fn_005b1230(void* self, int edx);  // RBX::Accoutrement dtor body
extern "C" void __fastcall fn_005df560(void* self, int edx);  // RBX::Lighting dtor body

extern "C" void* __fastcall fn_0057bbe0(void* self, int edx, unsigned flags) {
    fn_0057ad70(self, 0);
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005aed20(void* self, int edx, unsigned flags) {
    fn_005ae730(self, 0);
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005b2ea0(void* self, int edx, unsigned flags) {
    fn_005b1230(self, 0);
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005e1470(void* self, int edx, unsigned flags) {
    fn_005df560(self, 0);
    if (flags & 1) free(self);
    return self;
}
#pragma comment(linker, "/alternatename:@fn_0057bbe0@4=@fn_0057bbe0@12")
#pragma comment(linker, "/alternatename:@fn_0057bbe0@8=@fn_0057bbe0@12")
#pragma comment(linker, "/alternatename:@fn_005e1470@8=@fn_005e1470@12")
#pragma comment(linker, "/alternatename:_fn_005e1470=@fn_005e1470@12")
