// =============================================================================
// AutoRecover_00795760.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00795760.cpp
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

// INFERRED: base ctor is CCmdTarget::CCmdTarget (0x7bbfaa); declared as fn_ extern to avoid MFC header dependency.
extern "C" int __fastcall fn_007bbfaa(void* self);
extern "C" int __fastcall fn_00795700(void* self);

struct Fn00795760Obj {
    void* vtable;                 // 0x00
    char pad0[0x1C];              // 0x04..0x1F (CCmdTarget base)
    char sub[0x14];               // 0x20..0x33 (constructed by fn_00795700)
    int field34;                  // 0x34
    int field38;                  // 0x38
};

extern "C" Fn00795760Obj* __fastcall fn_00795760(Fn00795760Obj* self, int unusedEdx)
{
    fn_007bbfaa(self);
    self->vtable = (void*)0x86b7fc;
    fn_00795700(self->sub);
    self->field34 = 0;
    self->field38 = 0;
    return self;
}
