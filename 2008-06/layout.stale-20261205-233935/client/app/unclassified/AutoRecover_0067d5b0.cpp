// =============================================================================
// AutoRecover_0067d5b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067d5b0.cpp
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

// INFERRED: the callee is cdecl with six pushed arguments (the caller's
// `add esp, 0x1c` covers the six pushes plus the 4-byte local slot), so it is
// declared as plain cdecl. Its real signature is unknown.
extern "C" int fn_00659f60(int a1, int a2, int a3, void* p, int a5, int a6);

// INFERRED: the object type is unknown; the code only uses (this + 8).
extern "C" int __fastcall fn_0067d5b0(void* self, int unusedEdx, int arg1, int arg2, int arg3)
{
    // INFERRED: a byte is zeroed and then passed as a whole dword (upper bytes
    // uninitialised), matching `mov byte [esp],0` / `mov eax,[esp]`.
    int flag;
    *(char*)&flag = 0;
    // INFERRED: volatile forces arg3 to be loaded twice, as the original does.
    // This is a guess and has not been checked against the original bytes.
    volatile int& v = arg3;
    return fn_00659f60(arg1, arg2, v, (char*)self + 8, v, flag);
}
