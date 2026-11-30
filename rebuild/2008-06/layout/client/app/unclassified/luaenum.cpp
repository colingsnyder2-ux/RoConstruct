// =============================================================================
// AutoRecover_0061f050.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0061f050.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" char g_00844590[];   // INFERRED: unnamed global at 0x00844590 in the original
extern "C" char g_0097bf5c[];   // INFERRED: unnamed global at 0x0097bf5c in the original
extern "C" int fn_00612280(int a1, int a2, int a3);
extern "C" int fn_005a9a90(int a1, int a2);
extern "C" int fn_00612680(int a1, int a2);

extern "C" void fn_0061f050(int state)
{
    // INFERRED: ((int)&g_00844590) is the 'Enum' string address, passed as a 2nd arg with state as the 1st
    fn_00612280(state, ((int)&g_00844590), 0);
    fn_005a9a90(state, ((int)&g_0097bf5c));
    fn_00612680(state, -0x2712);
}
