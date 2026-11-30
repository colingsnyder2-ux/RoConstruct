// =============================================================================
// AutoRecover_005404b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005404b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the disassembly pushes no stack arguments before the call, so the callee is declared
// here with no stack args instead of the two the header hint lists. The return value is passed
// through, since eax is untouched after the call.
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);

extern "C" int __fastcall fn_005404b0(void* self, int unusedEdx)
{
    return fn_00540780((char*)self + 0xc, 0);
}
