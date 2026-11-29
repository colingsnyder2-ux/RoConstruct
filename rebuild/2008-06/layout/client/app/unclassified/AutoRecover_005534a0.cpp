// =============================================================================
// AutoRecover_005534a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005534a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: simple constructor-like function storing its argument at offset 0 and returning this
struct Fn_005534a0_Obj {
    int value;
};

extern "C" Fn_005534a0_Obj* __fastcall fn_005534a0(Fn_005534a0_Obj* self, int unusedEdx, int arg1)
{
    self->value = arg1;
    return self;
}
