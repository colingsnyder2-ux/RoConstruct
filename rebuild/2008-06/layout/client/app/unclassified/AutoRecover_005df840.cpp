// =============================================================================
// AutoRecover_005df840.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005df840.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this is a this-adjustor thunk. It subtracts 0x24 from ecx and tail-jumps to
// 0x5e1470. The target is declared __fastcall so that ecx (this) is visible, as the rules
// prescribe for __thiscall helpers. The return type and the extra arguments are unknown,
// so they are guessed.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int __fastcall fn_005df840(void* self, int unusedEdx)
{
    return fn_005e1470(static_cast<char*>(self) - 0x24, unusedEdx);
}
