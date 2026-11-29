// =============================================================================
// AutoRecover_00498e80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00498e80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "G3D/Array.h"
#include "G3D/Vector4.h"

extern "C" void __fastcall fn_00498610(void* self, int unusedEdx, int a, int b);

// INFERRED: __thiscall(a, b, Array<Vector4> by value) returning this; ret 0x18.
// The temp copy mirrors the asm (_copy, then flags at +0xc/+0xd, then free).
extern "C" void* __fastcall fn_00498e80(void* self, int unusedEdx, int a, int b, G3D::Array<G3D::Vector4> v)
{
    G3D::Array<G3D::Vector4> tmp(v);
    fn_00498610(self, 0, a, b);
    return self;
}
