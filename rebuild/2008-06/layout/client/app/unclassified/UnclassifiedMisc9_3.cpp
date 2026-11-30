// =============================================================================
// AutoRecover_005e1d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e1d40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is a thiscall thunk that adjusts `this` by -0x44 (a
// secondary-base-to-primary-base adjustment) and tail-jumps to func_005e1de0.
// The callee's signature and return type are unknown; assumed no stack arguments.
extern "C" void __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" void __fastcall fn_005e1d40(void* self, int unusedEdx)
{
    fn_005e1de0(static_cast<char*>(self) - 0x44, unusedEdx);
}
