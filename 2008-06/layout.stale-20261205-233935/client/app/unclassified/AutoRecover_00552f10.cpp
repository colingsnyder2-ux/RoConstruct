// =============================================================================
// AutoRecover_00552f10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552f10.cpp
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

struct Obj552f10 { int pad; };
// INFERRED: local temp is ~0x28 bytes (ebp-0x38 .. ebp-0x10); layout unknown
struct Tmp552f10 { int v[10]; };

extern "C" int __fastcall fn_0054e310(void* self, int unusedEdx);
extern "C" int __fastcall fn_0054da40(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552fa0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00552ff0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00547020(void* self, int unusedEdx);

extern "C" Obj552f10* __fastcall fn_00552f10(Obj552f10* self, int unusedEdx, int arg1)
{
    // INFERRED: by-value temp passed via stack slot, built by XMin call
    Tmp552f10 tmp;
    fn_0054e310(self, 0);
    fn_0054da40(self, 0);
    int r = fn_00552fa0(&tmp, 0);
    fn_00552ff0(self, 0, arg1, r);
    fn_00547020(&tmp, 0);
    return self;
}
