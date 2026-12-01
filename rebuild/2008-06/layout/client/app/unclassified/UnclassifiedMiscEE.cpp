// =============================================================================
// AutoRecover_0048dca0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048dca0.cpp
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

#include <new>

extern "C" int __fastcall fn_0048dc30(void* self, int unusedEdx, int a1);

struct Local_0048dca0 {
    char pad[0x28];
    // INFERRED: holder copy-ctor, 0x28-byte object; 0x6a0920 is the global operator new
    __forceinline Local_0048dca0(const void* held) { fn_0048dc30(this, 0, (int)held); }
};

// boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone
extern "C" Local_0048dca0* __fastcall fn_0048dca0(char* self, int unusedEdx)
{
    return new Local_0048dca0(self + 8);
}
