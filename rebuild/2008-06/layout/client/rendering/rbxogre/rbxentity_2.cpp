// =============================================================================
// RbxEntity__AutoRecover_0067c510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxEntity__AutoRecover_0067c510.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: owner class unknown (no header excerpt); file-local layout places the stored field at +0x274.
struct Func0067c510Self {
    char pad[0x274];
    int value;
};

extern "C" void __fastcall fn_0067c510(Func0067c510Self* self, int unusedEdx, int arg)
{
    self->value = arg;
}
