// =============================================================================
// AutoRecover_005b1300.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b1300.cpp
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

// INFERRED: no class header was available. The real body at 0x005b2ea0 is the primary
extern "C" void* __fastcall fn_005b2ea0(void* self, int unusedEdx, unsigned int flags);

// INFERRED: the compiler-generated adjustor{164} thunk (sub ecx,0xa4 ; jmp 0x5b2ea0) cannot be
// spelled in plain C++ with its mangled name. The ABI checker classifies the target as __cdecl
// (no ret N), so it is modelled as a cdecl forwarder that subtracts the 0xa4 (164) byte
// adjustor offset from the subobject pointer and forwards to the primary destructor.
// INFERRED: named fn_005b1300 after its address per the fixed naming convention.
extern "C" void* __cdecl fn_005b1300(char* self, unsigned int flags)
{
    return fn_005b2ea0(self - 0xa4, 0, flags);
}
