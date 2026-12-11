// =============================================================================
// AutoRecover_00598710.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00598710.cpp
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

extern "C" char g_00975f68[];
// INFERRED: class layout unknown; value at +0x16c, tail-calls fn_0040db00 with property ptr 0x975f68.
struct Local_00598710 {
    char padding[0x16c];
    float value;
};

extern "C" void __fastcall fn_0040db00(Local_00598710* self, int unusedEdx, const void* property);

extern "C" void __fastcall fn_00598710(Local_00598710* self, int unusedEdx, float v)
{
    if (v != self->value && v > 0.0f) {
        self->value = v;
        fn_0040db00(self, unusedEdx, (const void*)(unsigned)g_00975f68);
    }
}
