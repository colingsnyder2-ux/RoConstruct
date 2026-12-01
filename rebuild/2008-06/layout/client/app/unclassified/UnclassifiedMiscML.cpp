// =============================================================================
// AutoRecover_0041a890.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0041a890.cpp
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

extern "C" int __fastcall fn_0041a820(void* self, int unusedEdx, int a1);

// INFERRED: holder<boost::function<void(shared_ptr<Instance>)>> is 0x28 bytes:
// vtable at +0, 'held' (the boost::function) at +8. Its copy constructor is fn_0041a820,
// a real __thiscall constructor that returns 'this'. It is declared but not defined here,
// so the compiler emits a thiscall (no edx setup) and uses the returned this in eax.
struct HolderFn {
    char data[0x28];
    HolderFn(const void* value);
};

// Alias the member-constructor symbol to the fixed-convention fn_ name.
#pragma comment(linker, "/alternatename:??0HolderFn@@QAE@PBX@Z=@fn_0041a820@12")

// INFERRED: the allocator call at 0x6a0920 is operator new(size_t).
// virtual placeholder* clone() const { return new holder(held); }
extern "C" void* __fastcall fn_0041a890(void* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}
