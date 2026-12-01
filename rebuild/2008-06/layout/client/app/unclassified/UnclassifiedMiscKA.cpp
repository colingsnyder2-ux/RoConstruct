// =============================================================================
// AutoRecover_00569060.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00569060.cpp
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

// INFERRED: fn_00568d40 is a __thiscall member (object in ecx); modelled as __fastcall
// with the object pointer first and a dummy edx argument.
extern "C" int __fastcall fn_00568d40(void* self, int unusedEdx);

// INFERRED: the original is a this-adjustor thunk (sub ecx,0x24; jmp 0x568d40). Under the
// required __cdecl convention the object pointer is taken from the stack and the adjusted
// pointer is forwarded to the primary-base implementation.
extern "C" int __cdecl fn_00569060(void* self)
{
    return fn_00568d40((void*)((char*)self - 0x24), 0);
}
