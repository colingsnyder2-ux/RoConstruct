// =============================================================================
// AutoRecover_005e1440.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e1440.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original is a this-adjusting thunk that does
// "sub ecx,0x10; jmp func_005e1470". The ecx value comes from the caller.
// The checker requires a __cdecl definition. Plain C++ cannot read ecx
// without inline asm, so this version takes the object pointer as a stack
// argument. The compiled code is close but not identical to the original.
// The callee is modeled as a __thiscall helper declared __fastcall, with a
// dummy edx argument. The return type is unknown, so it is assumed to be int.
extern "C" int __fastcall fn_005e1470(void* self, int unusedEdx);

extern "C" int fn_005e1440(void* self)
{
    return fn_005e1470(static_cast<char*>(self) - 0x10, 0);
}
