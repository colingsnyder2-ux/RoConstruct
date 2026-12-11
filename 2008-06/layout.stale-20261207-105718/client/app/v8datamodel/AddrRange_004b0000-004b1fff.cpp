// =============================================================================
// AutoRecover_004b19b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_004b0000-004b1fff.cpp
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

// INFERRED: fn_006a0920 is operator new (cdecl, one size argument), so it is declared
// with a single parameter. The 6-arg declaration in the prompt would not match the
// single push 0x28 in the disassembly.
extern "C" void* fn_006a0920(unsigned size);

// INFERRED: stand-in for boost::any::holder<boost::function<void(shared_ptr<Instance>)>>.
// The real constructor is fn_004b1940 (thiscall, returns this), which sets the vtable
// and copies `held` (at +8). It is bound to the real address via /alternatename.
struct HolderClone
{
    static void* operator new(size_t n) { return fn_006a0920((unsigned)n); }
    explicit HolderClone(const void* value); // out-of-line thiscall ctor = fn_004b1940
    char pad[0x28];
};

// INFERRED: map the out-of-line constructor symbol onto the extern "C" helper's symbol.
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_004b1940@8")

extern "C" void* __fastcall fn_004b19b0(void* self, int unusedEdx)
{
    // virtual placeholder* clone() const { return new holder(held); }
    return new HolderClone((char*)self + 8);
}
