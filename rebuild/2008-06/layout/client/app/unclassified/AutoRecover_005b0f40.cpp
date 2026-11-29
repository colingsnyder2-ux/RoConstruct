// =============================================================================
// AutoRecover_005b0f40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b0f40.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no Accoutrement class header was available, so the adjustor thunk is written
// INFERRED: 0x5b15c0 is the primary vector deleting destructor of RBX::Accoutrement
extern "C" void* __fastcall fn_005b15c0(void* self, int unusedEdx, unsigned int flags);

// INFERRED: the target is reported as __cdecl, so the object pointer and flags are taken
// as ordinary stack parameters. The original code subtracts 0xa4 from this and tail-jumps
// to the primary deleting destructor.
extern "C" void* __cdecl fn_005b0f40(void* self, unsigned int flags)
{
    // this -= 164; forward to the real deleting destructor.
    return fn_005b15c0((void*)((unsigned int)self - 0xa4u), 0, flags);
}
