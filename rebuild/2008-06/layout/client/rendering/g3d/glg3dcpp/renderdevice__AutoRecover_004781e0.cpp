// =============================================================================
// renderdevice__AutoRecover_004781e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/renderdevice__AutoRecover_004781e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: unnamed getter of the dword at offset 0x78; class unknown, use opaque struct.
struct Fn004781e0Self {
    char pad[0x78];
    int value;
};

extern "C" int __fastcall fn_004781e0(Fn004781e0Self* self, int unusedEdx)
{
    return self->value;
}
