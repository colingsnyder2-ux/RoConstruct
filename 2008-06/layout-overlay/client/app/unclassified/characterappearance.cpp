// =============================================================================
// AutoRecover_005d5690.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005d5690.cpp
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

#include <string>

extern "C" void __fastcall fn_005d3bc0(void* self);

// INFERRED: base dtor is fn_005d3bc0 (FactoryProduct<Hole,Feature,...>), string member at +0x134
struct Local_005d5690_Base {
    char pad[0x134];
    __forceinline ~Local_005d5690_Base() { fn_005d3bc0(this); }
};

struct Local_005d5690 : Local_005d5690_Base {
    std::string s;
    __forceinline ~Local_005d5690() {}
};

extern "C" void __fastcall fn_005d5690(Local_005d5690* self, int unusedEdx)
{
    self->~Local_005d5690();
}
