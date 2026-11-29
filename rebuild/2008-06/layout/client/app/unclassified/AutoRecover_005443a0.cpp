// =============================================================================
// AutoRecover_005443a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005443a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: constructor-like wrapper; ecx passed through to fn_00545770, which takes 2 stack args per inferred convention but the disassembly pushes none, so declared with no extra args here.
extern "C" int __fastcall fn_00545770(void* self, int unusedEdx);

extern "C" void* __fastcall fn_005443a0(void* self, int unusedEdx)
{
    fn_00545770(self, 0);
    return self;
}
