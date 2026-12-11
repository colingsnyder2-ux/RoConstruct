// =============================================================================
// AutoRecover_0053f470.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f470.cpp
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

extern "C" int __fastcall fn_0053f4e0(void* self, int unusedEdx, int a1);

// INFERRED: object owns a std::set<int> at offset 8; element values are used as object pointers.
struct fn_0053f470_Owner {
    char pad[8];
    std::set<int> items;
};

// INFERRED: the stack argument is passed through unchanged to fn_0053f4e0; the return value is unused.
extern "C" void __fastcall fn_0053f470(fn_0053f470_Owner* self, int unusedEdx, int arg)
{
    std::set<int>::iterator it = self->items.begin();
    std::set<int>::iterator last = self->items.end();
    for (; it != last; ++it) {
        if (fn_0053f4e0((void*)(*it), 0, arg))
            break;
    }
}
