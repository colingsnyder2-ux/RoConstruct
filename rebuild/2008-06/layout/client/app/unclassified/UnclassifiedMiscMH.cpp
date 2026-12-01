// =============================================================================
// AutoRecover_0049f620.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0049f620.cpp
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
#include <cstddef>

// INFERRED: the callee at 0x6a0920 is the CRT operator new, called with a single size argument.
extern "C" void* fn_006a0920(unsigned size);

// INFERRED: holder<boost::function<...>> is a 0x28-byte object. Its out-of-line copy
// constructor lives at 0x49f5b0 and is called thiscall (ecx only, no edx) and returns this.
// It is declared as a real constructor and left undefined here, so the call site compiles to
// a plain thiscall that returns this. The linker alias below binds it to fn_0049f5b0.
struct FuncHolder
{
    char data[0x28];

    FuncHolder(const void* srcHeld);

    static void* operator new(size_t n)
    {
        return fn_006a0920((unsigned)n);
    }
    static void operator delete(void* p)
    {
        ::operator delete(p);
    }
};

// INFERRED: alias the undefined constructor symbol to the shared fn_0049f5b0 symbol (fastcall decoration).
#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0049f5b0@12")

extern "C" FuncHolder* __fastcall fn_0049f620(FuncHolder* self, int unusedEdx)
{
    // clone(): return new holder(held);  held lives at this+8
    return new FuncHolder((const char*)self + 8);
}
