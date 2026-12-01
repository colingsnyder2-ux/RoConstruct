// =============================================================================
// AutoRecover_00568d30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568d30.cpp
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

// INFERRED: the original is a this-adjusting thunk ("sub ecx,0x14; jmp 0x568d40").
// The target ABI is required to be __cdecl, and ecx cannot be read from C++
// without inline asm, so the object pointer is taken as the (only) stack
// argument and forwarded, adjusted by -0x14, in ecx to the real implementation.
// INFERRED: callee is a __thiscall-style member (modelled as __fastcall with dummy edx);
// its return type and any further stack arguments are unknown, so int/none is used.
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" int __cdecl fn_00568d30(void* self)
{
    return fn_00568d40((void*)((char*)self - 0x14), 0);
}
