// =============================================================================
// AutoRecover_0062f780.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_0062e000-0062ffff.cpp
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

extern "C" char g_00846ff4[];
extern "C" char g_00847000[];
extern "C" char g_0084701c[];
extern "C" char g_0084702c[];
extern "C" char g_0084703c[];
extern "C" char g_0084704c[];
extern "C" char g_0084705c[];
extern "C" char g_0084706c[];
extern "C" char g_0084707c[];
extern "C" char g_00847084[];
extern "C" char g_0084708c[];
extern "C" char g_0084709c[];

// INFERRED: the real class is a BodyMover subclass that isn't in the headers, so a unique file-local type with the same vtable-slot offsets stands in for it.
struct Local_0062f780 {
    unsigned int words[79];
};

// BodyMover::BodyMover(const char*), the protected base constructor (thiscall).
extern "C" void __fastcall fn_0062e320(Local_0062f780* self, int unusedEdx, const char* name);

extern "C" Local_0062f780* __fastcall fn_0062f780(Local_0062f780* self, int unusedEdx, const char* name)
{
    // Pass edx through unchanged so the compiler doesn't emit an extra xor edx,edx.
    fn_0062e320(self, unusedEdx, name);
    self->words[0] = (unsigned)g_0084709c;
    self->words[4] = (unsigned)g_0084708c;
    self->words[5] = (unsigned)g_00847084;
    self->words[8] = (unsigned)g_0084707c;
    self->words[9] = (unsigned)g_0084706c;
    self->words[17] = (unsigned)g_0084705c;
    self->words[25] = (unsigned)g_0084704c;
    self->words[33] = (unsigned)g_0084703c;
    self->words[41] = (unsigned)g_0084702c;
    self->words[49] = (unsigned)g_0084701c;
    self->words[76] = (unsigned)g_00847000;
    self->words[78] = (unsigned)g_00846ff4;
    return self;
}
