// =============================================================================
// AutoRecover_00545e30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00545e30.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: callee names are mislabeled analogs; real types unknown. Treat as
struct Obj545e30 {
    int field0;
};

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00598fa0(Obj545e30* self, int unusedEdx, int value);

extern "C" Obj545e30* __fastcall fn_00545e30(Obj545e30* self, int unusedEdx, void* arg1)
{
    self->field0 = 0;
    fn_00598fa0(self, 0, fn_00540e80(arg1, 0));
    return self;
}
