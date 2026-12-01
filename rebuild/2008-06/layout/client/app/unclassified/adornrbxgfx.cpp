// =============================================================================
// AutoRecover_0066fe30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0066fe30.cpp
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

// INFERRED: callee returns a 2-float vector through a local buffer (first arg); args are (out, int, double, int).
extern "C" void* g_00962dac;
extern "C" int __fastcall fn_00684640(void* self, int unusedEdx, float* out, int a2, double a3, int a5);

extern "C" void __stdcall fn_0066fe30(float* result, int a2, double a3, int a5)
{
    float v[2];
    fn_00684640(g_00962dac, 0, v, a2, a3, a5);
    result[0] = v[0];
    result[1] = v[1];
}
