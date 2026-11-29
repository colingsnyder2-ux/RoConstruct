// =============================================================================
// AutoRecover_005528a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005528a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: unknown class layout; first dword zeroed, second holds arg, subobject at +8.
struct Fn005528a0Obj {
    int field0;
    int field4;
    int sub[1];
};

extern "C" int __fastcall fn_00552f10(void* self, int unusedEdx, int a1);

extern "C" Fn005528a0Obj* __fastcall fn_005528a0(Fn005528a0Obj* self, int unusedEdx, int arg1)
{
    self->field0 = 0;
    self->field4 = arg1;
    fn_00552f10(&self->sub, 0, arg1);
    return self;
}
