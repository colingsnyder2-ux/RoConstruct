// =============================================================================
// AutoRecover_005897d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005897d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original is an adjustor thunk (add ecx,4; jmp fn_00589720), so `this` arrives in ecx.
// The harness requires a __cdecl definition, and plain C++ cannot read ecx from a cdecl function
// without inline asm. So `self` is declared as an ordinary cdecl parameter. This is an approximation.
// INFERRED: the callee's return type and arguments are unknown, so it is declared void.
extern "C" void __fastcall fn_00589720(void* self);

extern "C" void __fastcall fn_005897d0(char* self)
{
    fn_00589720(self + 4);
}
