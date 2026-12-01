// =============================================================================
// AutoRecover_00547f60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00547f60.cpp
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

extern "C" int __fastcall fn_00503100(void* self, int unusedEdx, int a1); // INFERRED: G3D Array<const void*>::resize
extern "C" int __fastcall fn_004806b0(void* self, int unusedEdx, int a1); // INFERRED: G3D Array resize
extern "C" int __fastcall fn_0054bda0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0054ad30(void* self, int unusedEdx);

// INFERRED: unknown globals (static objects) in the original image
extern "C" char g_009738ac[];
extern "C" char g_009738c4[];
extern "C" char g_009738f0[];
extern "C" char g_009738fc[];
extern "C" char g_00973928[];
extern "C" char g_00973934[];

extern "C" void fn_00547f60()
{
    fn_00503100(g_009738f0, 0, 1);
    fn_00503100(g_009738fc, 0, 1);
    fn_0054bda0(g_00973934, 0, 1);
    fn_00503100(g_00973928, 0, 1);
    fn_004806b0(g_009738c4, 0, 1);
    *(int*)fn_0054ae90(g_009738c4, 0, 0) = 1;
    fn_0054ad30(g_009738ac, 0);
}
