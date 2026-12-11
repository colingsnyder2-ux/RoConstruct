// =============================================================================
// AutoRecover_006a2550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006a2550.cpp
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

// INFERRED: the call goes through the import slot at 0x00965cf4. Its real name and
extern "C" __declspec(dllimport) int __stdcall fn_00965cf4(unsigned int arg, int flag);

// INFERRED: the original keeps an ebp frame (push ebp / mov ebp, esp / pop ebp),
// so frame-pointer omission is turned off for this function.
// NOTE: the leading "mov edi, edi" hot-patch padding in the original cannot be
// produced from source alone under these fixed flags, so the first instruction
// may still differ.
#pragma optimize("y", off)
extern "C" int __stdcall fn_006a2550(unsigned int arg)
{
    return fn_00965cf4(arg, 0);
}
#pragma optimize("", on)
