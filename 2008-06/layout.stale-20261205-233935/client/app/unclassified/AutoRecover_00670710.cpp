// =============================================================================
// AutoRecover_00670710.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00670710.cpp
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

// INFERRED: object with two heap pointers at +4 and +8; +4 holds an Ogre
// object with a TexturePtr member at +0x20c. Layout from disassembly only.
struct Obj670710 {
    int pad0;
    char* owned;     // +4, object with TexturePtr at +0x20c
    void* buffer;    // +8
};

// TexturePtr destructor, imported from rgmain (thiscall, ecx = this)
extern "C" void __fastcall fn_00804c8c_TexturePtrDtor(void* self, int unusedEdx);

extern "C" void __fastcall fn_00670710(Obj670710* self, int unusedEdx)
{
    char* p = self->owned;
    if (p) {
        fn_00804c8c_TexturePtrDtor(p + 0x20c, 0);
        operator delete(p);
    }
    operator delete(self->buffer);
}
