// =============================================================================
// BrowserView__AutoRecover_00408870.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/BrowserView__AutoRecover_00408870.cpp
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

// INFERRED: the disassembly pushes four stack arguments (0, value, 0x6e, [0x96c268])
// and ecx is only used as a scratch register to hold the global before pushing it.
// So fn_004057f0 is declared as a plain __stdcall with 4 args, matching the
// byte-exact analog, rather than as the __fastcall thiscall form the brief suggested.
extern "C" int __stdcall fn_004057f0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global dword at 0x96c268 (type guessed as int).
extern "C" int g_0096c268;

// INFERRED: return type is int, since eax from the callee is returned unchanged.
extern "C" int __stdcall fn_00408870(int value)
{
    return fn_004057f0(g_0096c268, 0x6E, value, 0);
}
