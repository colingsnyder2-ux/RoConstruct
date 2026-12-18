// =============================================================================
// AutoRecover_0076d120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AddrRange_0076c000-0076dfff.cpp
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

// INFERRED: The jump target receives its object pointer in ECX.
extern "C" void __fastcall fn_0076d0e0(void* self);

// INFERRED: A cdecl parameter is stack-passed, so this cannot reproduce the
// original ECX adjustment exactly without a different ABI or inline assembly.
extern "C" void __fastcall fn_0076d120(void* self)
{
    fn_0076d0e0(static_cast<char*>(self) + 4);
}
