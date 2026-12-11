// =============================================================================
// AutoRecover_0069fc5a.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fc5a.cpp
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

// The target is a bare import thunk: jmp dword ptr [IAT] -> fmodex!FMOD_Memory_GetStats.
// INFERRED: The import is declared with no parameters so that /O2 turns the forwarding
// call into a tail-call jmp through the IAT slot. Any real arguments are already on the
// stack when the thunk is entered, so they pass through untouched.
// INFERRED: The import is declared __cdecl, so the decorated name here is not the real
// stdcall "@8" form. Only the emitted bytes are matched.
extern "C" __declspec(dllimport) int FMOD_Memory_GetStats(void);

extern "C" int fn_0069fc5a(void)
{
    return FMOD_Memory_GetStats();
}
