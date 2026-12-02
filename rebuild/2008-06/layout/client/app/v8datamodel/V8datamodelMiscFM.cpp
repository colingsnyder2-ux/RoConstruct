// =============================================================================
// V8datamodelMiscFM.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscFM.cpp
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

struct Fn005ef180Holder
{
    virtual void __thiscall destroy(unsigned int);
};

// INFERRED: init routine passed to boost::call_once and its once-flag global
extern "C" void fn_005ed690(void);
extern "C" long g_0097b120;
extern "C" void __cdecl fn_00557330(void (*)(void), long&);
extern "C" int* __cdecl fn_005ed630();
extern "C" int fn_006a0920(int a1);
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
    int* mem = (int*)fn_006a0920(8);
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
    fn_00557330(fn_005ed690, g_0097b120);
    self->field0 = fn_005ed630();
    self->field4.assign(p);
    return self;
}

// INFERRED: minimal local layout; real headers not available. Member at +0x18 is
// a heap pointer freed in ~BoundProp (typed delete => null check), then the base
// dtor resets the vptr (0x80b730).
// INFERRED: dtors are throw() so no EH unwind frame is emitted (target has none).
namespace RBX {
class TextureId {};
class Sky;
namespace Reflection {
class PropDescriptor {
public:
    int pad[5];
    PropDescriptor() {}
    virtual ~PropDescriptor() throw() {}
};
template <class T, int N>
class BoundProp : public PropDescriptor {
public:
    char* storage;
    BoundProp() : storage(0) {}
    virtual ~BoundProp() throw() { delete storage; }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
