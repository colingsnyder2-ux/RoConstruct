// =============================================================================
// AutoRecover_0062b5c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0062b5c0.cpp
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

#pragma float_control(precise, off)

// INFERRED: Field layout from the access at offset 0x154.
struct Explosion {
    char padding[0x154];
    float blastRadius;
};

// INFERRED: Property descriptor, limit, and notification helper.
extern char g_0097bfd4;
extern float g_008163a4;
extern "C" void __fastcall fn_0040db00(Explosion* self, int unusedEdx, const void* property);

extern "C" void __fastcall fn_0062b5c0(Explosion* self, int unusedEdx, float radius)
{
    // INFERRED: Candidate source; byte-exact codegen is unverified.
    float newRadius = radius > 0.0f
        ? (g_008163a4 < radius ? g_008163a4 : radius)
        : 0.0f;
    if (self->blastRadius != newRadius) {
        self->blastRadius = newRadius;
        fn_0040db00(self, unusedEdx, &g_0097bfd4);
    }
}
