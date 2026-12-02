// =============================================================================
// AutoRecover_004690c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004690c0.cpp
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

// INFERRED: this is a this-adjustor thunk. It subtracts 0x2c from ecx (a secondary
// base subobject back to the primary object) and tail-jumps to the function at 0x4690d0.
extern "C" void __fastcall fn_004690d0(void* self, int unusedEdx);

extern "C" void __fastcall fn_004690c0(void* self, int unusedEdx)
{
    fn_004690d0(reinterpret_cast<char*>(self) - 0x2c, unusedEdx);
}
