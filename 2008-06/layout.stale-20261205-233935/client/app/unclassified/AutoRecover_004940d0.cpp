// =============================================================================
// AutoRecover_004940d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004940d0.cpp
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

// INFERRED: no class header is available, so the multiple-inheritance adjustor thunk is
// INFERRED: the checker reads the thunk's own code as __cdecl (no ret of its own), so the

extern "C" void* __fastcall fn_00494f60(void* self, int unusedEdx, unsigned int flags);

extern "C" void* __cdecl fn_004940d0(char* self, unsigned int flags)
{
    return fn_00494f60(self - 16, 0, flags);
}
