// =============================================================================
// AutoRecover_004a9d00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004a9d00.cpp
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

// INFERRED: object layout unknown; only vtable slots at the offsets the code writes are modeled.
// INFERRED: original is a __thiscall member (ecx = this, plain ret), so it is modeled as a member function, not a free __fastcall.
struct Local_004a9d00
{
    unsigned long data[50];
    void fn_004a9d00();
    void fn_004a9b70();
};

void Local_004a9d00::fn_004a9d00()
{
    data[0] = 0x824074;
    data[4] = 0x824068;
    data[5] = 0x824060;
    data[8] = 0x824058;
    data[9] = 0x824048;
    data[17] = 0x824038;
    data[25] = 0x824028;
    data[33] = 0x824018;
    data[41] = 0x824008;
    data[49] = 0x823ff8;
    *(unsigned long*)0x9706d0 = 0;
    fn_004a9b70();
}
