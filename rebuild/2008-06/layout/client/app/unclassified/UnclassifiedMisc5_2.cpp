// =============================================================================
// AutoRecover_00568d20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568d20.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: this-adjusting thunk (sub ecx,0x10; jmp func_00568d40) to a
// __thiscall member. The required ABI is __cdecl, and C++ cannot read ecx in a
// __cdecl function, so the object pointer is taken as a stack argument instead.
// The adjusted pointer is forwarded in ecx via __fastcall with a dummy edx,
// which lets the compiler emit a tail jmp.
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" int __cdecl fn_00568d20(void* self)
{
    return fn_00568d40(reinterpret_cast<char*>(self) - 0x10, 0);
}
