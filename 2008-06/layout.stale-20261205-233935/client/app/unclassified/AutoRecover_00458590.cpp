// =============================================================================
// AutoRecover_00458590.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00458590.cpp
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

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats {
    void* px;
    void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter {
    int flag;
};

extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
    SharedPtrStats result;
    CreatableDeleter deleter;
    deleter.flag = 0;

    void* mem = malloc(0x130);
    void* obj = 0;
    if (mem) {
        fn_00458520(mem, 0);
        obj = mem;
    }
    fn_00456f10(&result, 0, obj, deleter);
    return result;
}
