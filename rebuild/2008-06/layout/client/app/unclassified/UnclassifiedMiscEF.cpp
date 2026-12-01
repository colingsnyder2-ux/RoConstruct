// =============================================================================
// AutoRecover_0054bf90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0054bf90.cpp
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

// INFERRED: object has an int field at +4; unknown class, so a plain struct stands in.
struct Obj54bf90 {
    int unk0;
    int field4;
};

extern "C" int __fastcall fn_0054d430(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0054d660(void* self, int unusedEdx);

extern "C" void __fastcall fn_0054bf90(Obj54bf90* self, int unusedEdx)
{
    fn_0054d430(self, 0, self->field4 + 1, 0);
    fn_0054d660(self, 0);
}
