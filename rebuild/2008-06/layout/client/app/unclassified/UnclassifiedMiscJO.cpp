// =============================================================================
// AutoRecover_005534e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005534e0.cpp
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

#include <set>

extern "C" int __fastcall fn_00553620(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: class unknown; member at +4 is a container, helper takes (bool, this, set copy, 0)
struct Fn005534e0Obj {
    int pad0;
    int member4;
};

extern "C" void __fastcall fn_005534e0(Fn005534e0Obj* self, int unusedEdx, const std::set<int>& arg1)
{
    std::set<int> copy(arg1);
    bool flag = false;
    fn_00553620(&self->member4, 0, (int)flag, (int)self, (int)&copy, 0);
}
