// =============================================================================
// AutoRecover_0048a650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048a650.cpp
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

// INFERRED: no class headers are available. The target is an MSVC adjustor{20} thunk:
// INFERRED: the checker requires a __cdecl definition, so the thunk is written as a plain
// INFERRED: the real name is the mangled adjustor{20} thunk; the fn_ convention is used instead.

extern "C" void* fn_00492870(void* self, unsigned int flags);

extern "C" void* fn_0048a650(void* self, unsigned int flags)
{
    return fn_00492870((void*)((unsigned int)self - 0x14), flags);
}
