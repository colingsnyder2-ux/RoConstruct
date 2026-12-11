// =============================================================================
// AutoRecover_00568d10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00568d10.cpp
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

// INFERRED: this-pointer adjustor thunk. The original moves the object pointer
// back by 0x64 bytes and tail-jumps to the real implementation at 0x568d40.
// The target is declared __cdecl to match the required ABI (plain ret, caller pops).
// The callee receives the adjusted pointer in ecx, so it is declared __fastcall.
extern "C" int __fastcall fn_00568d40(char* self);

extern "C" int __cdecl fn_00568d10(char* self)
{
    return fn_00568d40(self - 0x64);
}
