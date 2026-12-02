// =============================================================================
// V8datamodelMiscCG.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscCG.cpp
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

#include "v8datamodel/Sky.h"

// INFERRED: the function is the compiler-generated atexit destructor for this
// static, so I define the static. The destructor body deletes a heap pointer
// at offset 0x18 and resets the vtable to the base descriptor's. I did not
// compile this or check the header names.
namespace RBX {
const char* const sSkyRt = "SkyboxRt";
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt("SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_006188e0_Base {};
struct Local_006188e0_Obj : virtual public Local_006188e0_Base {};

typedef int (Local_006188e0_Obj::*Local_006188e0_GetFn)() const;
typedef void (Local_006188e0_Obj::*Local_006188e0_SetFn)(int);

struct Local_006188e0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_006188e0_GetSetImpl : public Local_006188e0_GetSet {
    Local_006188e0_GetFn get;
    Local_006188e0_SetFn set;

    Local_006188e0_GetSetImpl(Local_006188e0_GetFn g, Local_006188e0_SetFn s)
        : Local_006188e0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_006188e0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_006188e0_Obj*)o)->*set)(v); }
};

struct Local_006188e0_AutoPtr {
    Local_006188e0_GetSet* _Myptr;
    Local_006188e0_AutoPtr* set(Local_006188e0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_006188e0_AutoPtr* fn_006188e0(Local_006188e0_AutoPtr* __restrict out, Local_006188e0_GetFn get, Local_006188e0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_006188e0_GetSetImpl(get, set));
}
