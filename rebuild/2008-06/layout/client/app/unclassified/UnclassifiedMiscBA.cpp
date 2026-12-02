// =============================================================================
// AutoRecover_0069fbd6.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fbd6.cpp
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

// INFERRED: this address is an import thunk (jmp through the IAT slot at 0x802f70)
// for fmodex!FMOD_System_Create. The target ABI is cdecl, so the import is declared
// cdecl too, with one pointer argument. The wrapper's tail call then compiles to a
// single jmp through the import slot.

struct FMOD_SYSTEM;

extern "C" __declspec(dllimport) int __cdecl FMOD_System_Create(FMOD_SYSTEM** system);

extern "C" int __cdecl fn_0069fbd6(FMOD_SYSTEM** system)
{
    return FMOD_System_Create(system);
}
