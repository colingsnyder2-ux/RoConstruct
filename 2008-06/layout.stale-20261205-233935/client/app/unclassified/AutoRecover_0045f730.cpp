// =============================================================================
// AutoRecover_0045f730.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045f730.cpp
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

// INFERRED: this is boost::shared_ptr<Script>::create-style code (Creatable<Instance>::create<Script>(arg)).
// It returns its hidden result pointer in eax.
extern "C" int __fastcall fn_0045f340(void* self, int unusedEdx, int a1);
// INFERRED: shared_ptr<Script>(Script*, Creatable<Instance>::Deleter) ctor; the Deleter is passed as one dword.
extern "C" void* __fastcall fn_0045c0f0(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f730(void* result, int arg)
{
    // INFERRED: Deleter holds a bool flag, initially false
    int deleter = 0;
    void* mem = malloc(0x178);
    void* obj = 0;
    if (mem)
    {
        fn_0045f340(mem, 0, arg);
        obj = mem;
    }
    fn_0045c0f0(result, 0, obj, deleter);
    return result;
}
