// =============================================================================
// AutoRecover_0046a100.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0046a100.cpp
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

// INFERRED: cdecl with 4 stack args; ecx at the call is leftover arg3, not a real this.
extern "C" int __fastcall fn_0046a010(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, float a6);

extern "C" int fn_0046a100(int a1, int a2, int a3, int a4)
{
    return fn_0046a010((void*)a3, 0, a1, a2, a3, a4, 6, 0.0f);
}
