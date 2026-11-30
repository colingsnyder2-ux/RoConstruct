// =============================================================================
// AutoRecover_005e1d10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e1d10.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original is a this-adjustor thunk: it subtracts 0x10 from ecx
// and then jumps to fn_005e1de0, which is a __thiscall member on the outer
// object. The required ABI for this target is __cdecl, and portable C++
// cannot read ecx under __cdecl. So the object pointer is modelled here as an
// explicit argument.
// INFERRED: fn_005e1de0 is __thiscall with no stack arguments. It is declared
// __fastcall (object in ecx, dummy edx), and its return type is a guess.
extern "C" int __fastcall fn_005e1de0(char* self, int unusedEdx);

extern "C" int __cdecl fn_005e1d10(char* self)
{
    return fn_005e1de0(self - 0x10, 0);
}
