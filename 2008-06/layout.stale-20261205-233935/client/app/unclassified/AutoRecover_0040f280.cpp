// =============================================================================
// AutoRecover_0040f280.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0040f280.cpp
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

// INFERRED: layout and vtable constants taken from the server-verified analog; real class unknown.
struct Local_0040f280_Iface
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
};

struct Local_0040f280
{
    unsigned int table0;
    unsigned int table4;
    volatile unsigned int table8;
    unsigned int valueC;
    unsigned int value10;
    unsigned int table14;
    unsigned int value18;
    volatile unsigned short value1C;
};

extern "C" Local_0040f280_Iface* g_0096c268;

extern "C" Local_0040f280* __fastcall fn_0040f280(Local_0040f280* self, int unusedEdx, int arg)
{
    self->value18 = 0;
    self->value10 = 0;
    self->valueC = 0;
    self->table8 = 0x80D388;
    self->value1C = 0;
    self->table0 = 0x80D638;
    self->table4 = 0x80D620;
    self->table8 = 0x80D5FC;
    self->table14 = 0x80D5D4;
    g_0096c268->slot1();
    return self;
}
