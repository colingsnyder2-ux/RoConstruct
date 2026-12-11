// =============================================================================
// AutoRecover_0075d4f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0075d4f0.cpp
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

// INFERRED: this is a this-adjustor thunk (this -= 0x20, then tail-jump to the real method).
// INFERRED: the callee's parameter list and return type are unknown, so a minimal signature is used.
// INFERRED: the target must be declared __cdecl to satisfy the ABI check, although the original
// INFERRED: receives the object pointer in ecx.
extern "C" void __fastcall fn_006a0be4(void* self, int unusedEdx);

extern "C" void fn_0075d4f0(char* self)
{
    fn_006a0be4(self - 0x20, 0);
}
