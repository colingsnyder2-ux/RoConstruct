// =============================================================================
// AutoRecover_0057a840.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0057a840.cpp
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

// INFERRED: the original is a this-adjustor thunk: "sub ecx,0x150; jmp 0x568d40".
// The receiver is a secondary-base subobject, so the real object pointer is
// this - 0x150. The callee is unnamed, so it is declared __fastcall
// (ecx = this, edx dummy).
// INFERRED: the target must be defined __cdecl to match the required ABI, so
// the receiver is taken as a plain parameter. This cannot reproduce the
// register-only thunk exactly, because plain C++ cannot read ecx.
extern "C" void __fastcall fn_00568d40(void* self, int unusedEdx);

extern "C" void fn_0057a840(void* self)
{
    fn_00568d40(reinterpret_cast<char*>(self) - 0x150, 0);
}
