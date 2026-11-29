// =============================================================================
// AutoRecover_00598750.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00598750.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" char g_0040db00[];
extern "C" char g_00975f4c[];

struct Local_00598750 {
    char padding[0x170]; // INFERRED: class header not available, only the 0x170 offset is known
    float value;
    void changed(const void*); // INFERRED: (unsigned)g_0040db00 is a __thiscall member (tail call, no edx setup)
};

extern "C" void __fastcall fn_00598750(Local_00598750* self, int unusedEdx, float v)
{
    if (v != self->value && v > 0.0f) {
        self->value = v;
        self->changed(reinterpret_cast<const void*>(g_00975f4c));
    }
}
