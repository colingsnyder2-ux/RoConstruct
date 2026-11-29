// =============================================================================
// renderdevice__AutoRecover_006764a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/renderdevice__AutoRecover_006764a0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: thiscall thunk; loads the member at +4 into ecx and tail-calls 0x00478450.
// INFERRED: the callee takes no stack arguments and the return type is int.
extern "C" int __fastcall fn_00478450(void* self, int unusedEdx);

struct Fn006764a0Obj {
    void* unknown0;
    void* inner; // +4
};

extern "C" int __fastcall fn_006764a0(Fn006764a0Obj* self, int unusedEdx)
{
    return fn_00478450(self->inner, unusedEdx);
}
