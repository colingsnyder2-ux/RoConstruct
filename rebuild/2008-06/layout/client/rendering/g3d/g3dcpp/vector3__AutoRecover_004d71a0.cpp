// =============================================================================
// vector3__AutoRecover_004d71a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/vector3__AutoRecover_004d71a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: two bool globals set from one argument; addresses fixed by link layout
extern "C" bool g_flag_0094065c;
extern "C" bool g_flag_009413c0;

extern "C" void fn_004d71a0(bool value)
{
    g_flag_0094065c = value;
    g_flag_009413c0 = value;
}
