// =============================================================================
// AutoRecover_0068b5c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068b5c0.cpp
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

// INFERRED: the disassembly pushes 9 dwords (a1,a2,a3,a4f,a5f,a6,a7,0.0f,G),
// so the callee is declared with 9 parameters rather than the 5 in the hint.
extern "C" int fn_00687860(int a1, int a2, int a3, float a4, float a5,
                           int a6, int a7, float a8, float a9);

// INFERRED: global float read from 0x84e97c
extern float g_float_0084e97c;

extern "C" int __stdcall fn_0068b5c0(int a1, int a2, int a3, float a4, float a5, int a6, int a7)
{
    return fn_00687860(a1, a2, a3, a4, a5, a6, a7, 0.0f, g_float_0084e97c);
}
