// =============================================================================
// AutoRecover_00476a70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00476a70.cpp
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

// INFERRED: class layout unknown; only touched fields declared via offsets.
struct GLState {
    char pad0[0x70];
    int counterA;          // 0x70
    char pad1[0x04];
    int counterB;          // 0x78
    char pad2[0x45c - 0x7c];
    float color[3];        // 0x45c..0x464
};

// INFERRED: global GL material cache (ambient-ish vec4) at 0x96f024
extern float g_materialCache[4];

extern "C" void __stdcall glMaterialfv(unsigned int face, unsigned int pname, const float* params);

extern "C" void __fastcall fn_00476a70(GLState* self, int unusedEdx, const float* v)
{
    self->counterB++;
    if (v[0] != self->color[0] || v[1] != self->color[1] || v[2] != self->color[2]) {
        self->color[0] = v[0];
        self->color[1] = v[1];
        self->color[2] = v[2];
        g_materialCache[0] = v[0];
        g_materialCache[1] = v[1];
        g_materialCache[2] = v[2];
        g_materialCache[3] = 1.0f;
        glMaterialfv(0x408, 0x1202, g_materialCache);
        self->counterA++;
    }
}
