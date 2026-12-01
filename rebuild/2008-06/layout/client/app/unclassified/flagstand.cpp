// =============================================================================
// AutoRecover_0062c160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0062c160.cpp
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

#include <new>

struct Local_0062c160Value {
    unsigned int words[6];
};

// INFERRED: callee is StringConverter<G3D::CoordinateFrame>::convertToValue, one stack arg (cdecl).
extern "C" bool __cdecl fn_0060a2f0(const Local_0062c160Value&);

struct Local_0062c160Obj {
    unsigned int tag;
    unsigned int reserved;
    Local_0062c160Value value;
};

extern "C" void __fastcall fn_0062c160(Local_0062c160Obj* self, int unusedEdx, const Local_0062c160Value& source) {
    if (!fn_0060a2f0(source)) {
        new (&self->value) Local_0062c160Value(source);
        self->tag = 0x00846160;
    } else {
        self->tag = 0;
    }
}
