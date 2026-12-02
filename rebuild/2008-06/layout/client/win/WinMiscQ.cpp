// =============================================================================
// WinMiscQ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WinMiscQ.cpp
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

// INFERRED: sub_00449d20 (placeholder name for 00449d20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "CAboutRobloxDialog.h"

void sub_00449d20()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}

// INFERRED: the callee at 0x5875e0 takes one stack argument (the instance) and
// returns the signal object. The other four pushed dwords are consumed by
// fn_0042b400, which has ret 0x10.
extern "C" char* __stdcall fn_005875e0(int instance);
extern "C" int __fastcall fn_0042b400(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: ecx is unused by the target; arg1 is an output/result block that is also returned.
extern "C" int* __fastcall fn_0042b680(void* self, int unusedEdx, int* out, int instance, int a3, int a4)
{
    if (instance != 0)
    {
        char* sig = fn_005875e0(instance);
        fn_0042b400(sig + 0x10, 0, (int)out, (int)&a4, a3, 0);
        return out;
    }
    out[1] = 0;
    out[2] = 0;
    *((char*)out + 0xc) = 0;
    return out;
}
