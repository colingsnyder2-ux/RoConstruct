// =============================================================================
// V8datamodelMiscFU.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscFU.cpp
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

// INFERRED: RBX::Stats::Item::sub_005ca3e0 (placeholder name for 005ca3e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "Replicator.h"

namespace RBX {

float __fastcall sub_005ca3e0(const void* self)
{
    const unsigned char* p = (const unsigned char*)self;
    if (p[2] != 0)
        return 1.0f;
    if (p[3] != 0)
        return -1.0f;
    return 0.0f;
}

}

// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self {
    char pad[0xa8];
    unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
    if (self->flag != 0) {
        return fn_006a0c68(self);
    }
    return 1;
}
