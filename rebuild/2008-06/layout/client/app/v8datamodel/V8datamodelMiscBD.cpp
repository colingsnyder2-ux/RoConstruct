// =============================================================================
// V8datamodelMiscBD.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscBD.cpp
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

// INFERRED: RBX::Workspace::sub_005a0e30 (placeholder name for 005a0e30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"

void RBX::Workspace::sub_005a0e30()
{
    world->update();
}

// INFERRED: tail-call thunk; loads member at this+0x2e4 into ecx and jumps to 0x5e9520 (thiscall on that member).
extern "C" void __fastcall fn_005e9520(void* member, int unusedEdx);

struct Fn005a0e30Self {
    char pad[0x2e4];
    void* member;
};

extern "C" void __fastcall fn_005a0e30(Fn005a0e30Self* self, int unusedEdx)
{
    fn_005e9520(self->member, 0);
}
