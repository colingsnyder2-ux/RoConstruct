// =============================================================================
// AutoRecover_007f63f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f63f0.cpp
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

#include <stdlib.h>

// INFERRED: the two 12-byte by-value stack arguments look like member-function-pointer-style
// descriptors (code address, adjustor, 0), so they are modelled as a plain 3-dword struct.
struct Desc12 {
    int a;
    int b;
    int c;
};

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      Desc12 d1, Desc12 d2, int flags);

// INFERRED: the two descriptor code addresses are unknown functions in the original exe.
extern "C" void fn_005d7980(void);
extern "C" void fn_005dc150(void);

// INFERRED: the object at 0x97a328 is a global whose destructor is 0x7ff2c0 (registered via atexit).
extern "C" char g_0097a328[];
extern "C" void fn_007ff2c0(void);

extern "C" void fn_007f63f0(void)
{
    Desc12 d1 = { (int)&fn_005dc150, (int)0xfffffeb4, 0 };
    Desc12 d2 = { (int)&fn_005d7980, (int)0xfffffeb4, 0 };
    // INFERRED: the original was a __thiscall call, so edx is left holding whatever the
    // compiler had in it (the adjustor constant); pass that value as the dummy edx.
    fn_005da4e0(g_0097a328, (int)0xfffffeb4, "WalkToPart", "Control", d2, d1, 4);
    atexit(fn_007ff2c0);
}
