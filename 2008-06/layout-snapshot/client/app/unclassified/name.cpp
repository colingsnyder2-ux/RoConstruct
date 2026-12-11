// =============================================================================
// AutoRecover_00401ab0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00401ab0.cpp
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

struct Local_00401ab0_Iface {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
};

struct Local_00401ab0 {
    unsigned long field00;
    unsigned long field04;
    unsigned long field08;
    unsigned long field0C;
    unsigned long field10;
    unsigned long field14;
    unsigned long field18;
    unsigned long field1C;
    unsigned long field20;
};

// Callees take only ecx (original thiscall never sets edx), so declare one-arg fastcall.
extern "C" void __fastcall fn_0046b740(Local_00401ab0* self);
extern "C" void __fastcall fn_0046a9b0(Local_00401ab0* self);
extern Local_00401ab0_Iface* g_0096c268;

extern "C" void __fastcall fn_00401ab0(Local_00401ab0* self, int unusedEdx)
{
    self->field00 = 0x0080AE6C;
    self->field04 = 0x0080AE58;
    self->field08 = 0x0080AE40;
    self->field10 = 0x0080AE24;
    self->field18 = 0x0080AE18;
    self->field1C = 0x0080AE0C;
    self->field20 = 0xC0000001;
    fn_0046b740(self);
    g_0096c268->slot2();
    fn_0046a9b0(self);
}
