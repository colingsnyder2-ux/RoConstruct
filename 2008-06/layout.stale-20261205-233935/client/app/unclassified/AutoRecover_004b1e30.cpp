// =============================================================================
// AutoRecover_004b1e30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004b1e30.cpp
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

#include <stddef.h>
#include <new>

// INFERRED: fn_006a0920 is the CRT allocator (operator new); the disassembly pushes one
// argument (0x28) and pops 4 bytes afterwards, so it is declared with a single parameter.
extern "C" void* fn_006a0920(size_t size);

// INFERRED: layout stand-in for any::holder<boost::function<void(shared_ptr<Instance>)>>,
struct HolderFn
{
    char data[0x28];
    static void* operator new(size_t) { return fn_006a0920(0x28); }
    // INFERRED: the unwind path of the new-expression frees through the normal operator delete.
    static void operator delete(void* p) { ::operator delete(p); }
    HolderFn(const void* value);
};

// any::holder<function<...>>::clone() const  { return new holder(held); }
extern "C" HolderFn* __fastcall fn_004b1e30(HolderFn* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}
