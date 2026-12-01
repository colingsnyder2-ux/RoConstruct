// =============================================================================
// AutoRecover_0046a130.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0046a130.cpp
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

// INFERRED: args are 4 float-vector pointers (cdecl, 4 stack args); only the y/[+4] slot is used.
// INFERRED: real callee takes 6 stack dwords (a,b,c,d,6,0.0f); the 9-arg convention hint is wrong.
extern "C" void fn_0046a010(float* a, float* b, float* c, float* d, int n, float z);
// INFERRED: constants at 0x819bac and 0x81c434 are read-only floats.
extern "C" const float g_00819bac;
extern "C" const float g_0081c434;

extern "C" void fn_0046a130(float* a, float* b, float* c, float* d)
{
    float t = a[1] + c[1];
    fn_0046a010(a, b, c, d, 6, 0.0f);
    b[1] = 0.0f;
    c[1] = t;
    float v = -(d[1] * g_00819bac - g_0081c434);
    if (v > c[1])
        c[1] = v;
}
