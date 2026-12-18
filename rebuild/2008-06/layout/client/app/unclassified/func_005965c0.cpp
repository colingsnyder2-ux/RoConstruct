// =============================================================================
// AutoRecover_005965c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_00596000-00597fff.cpp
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

// INFERRED: the original is a thiscall thunk (ecx = this) that adds 8 to `this`
// and tail-calls fn_0049f710. The harness requires a __cdecl definition, so `self`
// is passed as an ordinary stack argument. The callee's return type and any stack
// arguments are unknown.
extern "C" int __fastcall fn_0049f710(void* self);

extern "C" int __fastcall fn_005965c0(void* self)
{
    return fn_0049f710(static_cast<char*>(self) + 8);
}
