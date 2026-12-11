// =============================================================================
// AutoRecover_0053f920.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f920.cpp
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

// INFERRED: the disassembly reads its argument from [ebp+8] and returns with a plain
// `ret`, so the target is a cdecl function taking one pointer. This contradicts the
// "__thiscall, 0 stack args" hint in the task header, and I followed the code.
// INFERRED: the callee at 0x53f9e0 is called with a single pushed argument (self + 0x24),
// so I declare it with one argument instead of the three in the inferred declaration.
extern "C" unsigned char fn_0053f9e0(void* a1);
extern "C" unsigned char fn_0053f970(void* a1);

extern "C" bool fn_0053f920(char* self)
{
    if (fn_0053f9e0(self + 0x24) && fn_0053f970(self))
        return true;
    return false;
}
