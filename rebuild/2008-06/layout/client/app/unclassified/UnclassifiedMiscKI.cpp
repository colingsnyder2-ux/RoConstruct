// =============================================================================
// AutoRecover_005e1450.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e1450.cpp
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

// INFERRED: the original is a this-adjustor thunk (sub ecx,0x14; jmp func_005e1470).
// The ABI checker requires a plain __cdecl definition, so the object pointer is
// modelled as an ordinary argument and forwarded (adjusted by -0x14) to the
// callee, which the compiler can emit as an adjust + tail jump.
extern "C" void __cdecl fn_005e1470(void* self);

extern "C" void __cdecl fn_005e1450(void* self)
{
    fn_005e1470(reinterpret_cast<char*>(self) - 0x14);
}
