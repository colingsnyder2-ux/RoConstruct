// =============================================================================
// AutoRecover_005b2ce0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2ce0.cpp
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

// INFERRED: no class header is available for RBX::Hat / DescribedCreatable, so the
// INFERRED: the checker reports the original as __cdecl, so the adjusted object

extern "C" void* __fastcall fn_005b2ea0(void* self, int unusedEdx, unsigned int flags);

extern "C" void* __cdecl fn_005b2ce0(char* self, unsigned int flags)
{
    int vtordisp = *reinterpret_cast<int*>(self - 4);
    return fn_005b2ea0(self - vtordisp - 0x1d0, 0, flags);
}
