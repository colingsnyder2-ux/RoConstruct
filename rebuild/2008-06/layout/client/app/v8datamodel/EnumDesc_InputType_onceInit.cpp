// =============================================================================
// EnumDesc_InputType_onceInit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/EnumDesc_InputType_onceInit.cpp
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
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)

struct Fn005ef180Holder
{
    virtual void __thiscall destroy(unsigned int);
};

// INFERRED: init routine passed to boost::call_once and its once-flag global
extern "C" void fn_005ed690(void);
extern "C" long g_0097b120;
extern "C" int* __cdecl fn_005ed630();
// INFERRED: vtable at 0x83fcf4
extern int g_0083fcf4[];

struct Fn005ef180Slot
{
    int* value;
    void assign(int*& source);
};

struct Fn005ef180Obj
{
    int* field0;
    Fn005ef180Slot field4;
};

__forceinline void Fn005ef180Slot::assign(int*& source)
{
    int* mem = (int*)::operator new(8);
    if (mem)
    {
        mem[0] = (int)g_0083fcf4;
        mem[1] = *source;
    }
    else
    {
        mem = 0;
    }

    int* old = mem;
    if (&source != &value)
    {
        old = value;
        value = mem;
    }

    if (old)
        ((Fn005ef180Holder*)old)->destroy(1);
}

extern "C" Fn005ef180Obj* __fastcall fn_005ef180(Fn005ef180Obj* self, int unusedEdx, int* p)
{
    // INFERRED: constructor body
    boost::call_once(fn_005ed690, g_0097b120);
    self->field0 = fn_005ed630();
    self->field4.assign(p);
    return self;
}
