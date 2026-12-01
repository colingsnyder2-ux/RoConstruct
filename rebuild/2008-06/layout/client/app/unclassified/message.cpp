// =============================================================================
// AutoRecover_007ff6a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ff6a0.cpp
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

// INFERRED: the destructor of the static BoundProp<TextureId,1> prop_SkyRt frees a
extern "C" void* g_0097a680;
extern "C" void* g_0097a668;
extern "C" char g_0080b730[];

void __cdecl operator_delete_stub(void* p);

extern "C" void __cdecl fn_007ff6a0(void)
{
    // body reproduces the disassembly
    void*& member = *reinterpret_cast<void**>(&g_0097a680);
    if (member) {
        ::operator delete(member);
    }
    *reinterpret_cast<void**>(&g_0097a668) = g_0080b730;
}
