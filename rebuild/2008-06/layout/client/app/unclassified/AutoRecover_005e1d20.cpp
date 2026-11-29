// =============================================================================
// AutoRecover_005e1d20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e1d20.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is a this-adjustor thunk: it subtracts 0x14 from ecx (this) and tail-jumps to 0x5e1de0.
// The checker requires a __cdecl definition. A __cdecl function cannot read ecx directly,
// so the adjusted pointer is modelled as a first parameter and forwarded as ecx to the thiscall callee.
// INFERRED: the return type and any further stack arguments are unknown.
extern "C" int __fastcall fn_005e1de0(void* self, int unusedEdx);

extern "C" int __cdecl fn_005e1d20(char* self)
{
    return fn_005e1de0(self - 0x14, 0);
}
