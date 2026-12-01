// =============================================================================
// AutoRecover_005543b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005543b0.cpp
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

// INFERRED: no class header was provided. Vtable slots are written through

extern "C" void __fastcall fn_0055b7e0(void* self, int unusedEdx); // RBX::Instance::Instance()

extern "C" char g_0082d3b4[];
extern "C" char g_0082d3a8[];
extern "C" char g_0082d3a0[];
extern "C" char g_0082d398[];
extern "C" char g_0082d388[];
extern "C" char g_0082d378[];
extern "C" char g_0082d368[];
extern "C" char g_0082d358[];
extern "C" char g_0082d348[];
extern "C" char g_0082d338[];

extern "C" void* __fastcall fn_005543b0(void* self, int unusedEdx)
{
    fn_0055b7e0(self, 0);
    void** p = (void**)self;
    p[0x00 / 4] = g_0082d3b4;
    p[0x10 / 4] = g_0082d3a8;
    p[0x14 / 4] = g_0082d3a0;
    p[0x20 / 4] = g_0082d398;
    p[0x24 / 4] = g_0082d388;
    p[0x44 / 4] = g_0082d378;
    p[0x64 / 4] = g_0082d368;
    p[0x84 / 4] = g_0082d358;
    p[0xa4 / 4] = g_0082d348;
    p[0xc4 / 4] = g_0082d338;
    return self;
}
