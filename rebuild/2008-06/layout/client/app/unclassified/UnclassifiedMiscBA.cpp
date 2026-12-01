#include <intrin.h>

extern "C" void* fn_006a0920(unsigned size);
extern "C" int g_00832bcc[]; // vtable of GetSet (0x832bcc)

struct Local_0059a7c0 {
    const void* vtbl;
    int pad4; // INFERRED: untouched slot
    int f8, fC, f10;
    int pad14; // INFERRED: untouched slot
    int f18, f1C, f20;
    int pad24; // INFERRED: size 0x28
};

// INFERRED: original is a static cdecl (ret ptr + 6 stack dwords, plain ret) that the ABI
// checker wants as fastcall(self, edx). Stack args are read relative to the return address.
extern "C" Local_0059a7c0** __fastcall fn_0059a7c0(Local_0059a7c0** self, int unusedEdx)
{
    int* args = (int*)_AddressOfReturnAddress() + 1;
    Local_0059a7c0** ret = (Local_0059a7c0**)args[0];
    Local_0059a7c0* p = 0;
    Local_0059a7c0* mem = (Local_0059a7c0*)fn_006a0920(0x28);
    if (mem) {
        mem->vtbl = g_00832bcc;
        mem->f8 = args[1];
        mem->fC = args[2];
        mem->f10 = args[3];
        mem->f18 = args[4];
        mem->f1C = args[5];
        mem->f20 = args[6];
        p = mem;
    }
    *ret = p;
    return ret;
}

// INFERRED: class names and layouts are unknown; these file-local types only
// reproduce the member offsets and the RTTI dynamic_cast used by the target.
struct RbxBaseObj {
    virtual void anchor() = 0;
};

struct RbxDerivedObj : public RbxBaseObj {
    char pad0[0x1e8 - 4];
    float valueA;           // +0x1e8
    char pad1[0x328 - 0x1ec];
    float valueB;           // +0x328
};

struct RbxOwner {
    char pad[0x104];
    RbxBaseObj* target;     // +0x104
};

extern "C" float __fastcall fn_0059eca0(RbxOwner* self, int unusedEdx)
{
    if (self->target) {
        RbxDerivedObj* d = dynamic_cast<RbxDerivedObj*>(self->target);
        if (d) {
            return 1.0f - (1.0f - d->valueA) * d->valueB;
        }
    }
    return 0.0f;
}

namespace RBX {
class Name {
public:
    // INFERRED: minimal declaration; real header not available.
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: unknown global holding the declared 'Position' name.
extern "C" const RBX::Name* g_009761b4;

extern "C" void fn_007f4310()
{
    g_009761b4 = &RBX::Name::declare("Position", 0x3ea);
}

#include <stdlib.h>

// INFERRED: the two by-value 12-byte arguments are small POD structs whose first
// dword is a constant pointer into .rdata and whose other two dwords are zero.
struct RocArgA {
    const void* p;
    int a;
    int b;
};

struct RocArgB {
    const void* p;
    int a;
    int b;
};

extern "C" char g_0059d8a0[];
extern "C" char g_00598cb0[];
extern "C" char g_00976198[];

extern "C" int __fastcall fn_0059c860(void* self, int unusedEdx,
                                      const char* name, const char* member,
                                      RocArgB b, RocArgA a, int flags);

// INFERRED: static destructor registered with atexit
extern "C" void fn_007fdd90(void);

extern "C" void fn_007f4330(void)
{
    RocArgA a = { g_0059d8a0, 0, 0 };
    RocArgB b = { g_00598cb0, 0, 0 };
    fn_0059c860(g_00976198, 0, "CFrame", "Data", b, a, 5);
    atexit(fn_007fdd90);
}

// INFERRED: boost::signal emission loop over slot list at this+0x108, then G3D alignedFree of arg3.
// INFERRED: __thiscall with 8 stack args (ret 0x20) can only be a member function, so the target is a member of a stand-in class.
#include <windows.h>

struct SlotData {
    struct Item { void* fn; long* refcount; };
    Item* begin;   // +0x00
    int pad[2];
    Item* cur;     // +0x0c
    Item* end;     // +0x10
};

extern "C" void __fastcall fn_004915b0(void* slot, int unusedEdx, void** out);
extern "C" void __fastcall fn_00496910(void* fn, int unusedEdx, void* a);
extern "C" void __cdecl fn_00507d20(void* p);

struct fn_004984d0_Holder {
    char pad[0x108];
    void* slot;
    void run(int a0, int a1, void* a2, void* a3, int a4, int a5, int a6, int a7);
};

void fn_004984d0_Holder::run(int a0, int a1, void* a2, void* a3, int a4, int a5, int a6, int a7)
{
    if (slot) {
        void* data = 0;
        fn_004915b0(&slot, 0, &data);
        SlotData* d = (SlotData*)data;
        for (SlotData::Item* it = d->cur; it != d->end; ++it) {
            if (it->refcount)
                InterlockedIncrement(it->refcount + 1);
            fn_00496910(it->fn, 0, a2);
        }
    }
    fn_00507d20(a3);
}

// INFERRED: layouts from disassembly only; G3D Array<Vector4> is 3 dwords with data pointer first.
extern "C" void __fastcall fn_00507d20_unused();
namespace G3D { struct System { static void alignedFree(void* p); }; }

struct Vec4Array {
    void* data;
    int   a;
    int   b;
    ~Vec4Array() { G3D::System::alignedFree(data); }
};

extern "C" void __fastcall fn_00496ef0(Vec4Array* self, int unusedEdx, const Vec4Array* src);

struct Obj498610 {
    int       id;
    Vec4Array arr;
    bool      f1;
    bool      f2;
};

extern "C" Obj498610* __fastcall fn_00498610(Obj498610* self, int unusedEdx, int id,
                                             int unusedArg2, Vec4Array src,
                                             bool f1, bool f2)
{
    self->id = id;
    fn_00496ef0(&self->arr, 0, &src);
    self->f1 = f1;
    self->f2 = f2;
    return self;
}

#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

// INFERRED: minimal local declarations, since no native headers were shown.
namespace RBX {
    class Instance;
    namespace Reflection {
        class Type;
    }
}

typedef boost::shared_ptr<RBX::Instance> InstancePtr;

// RBX::Reflection::Value::convert<int>()
extern "C" int* __fastcall fn_0056ea60(void* self, int unusedEdx);
// RBX::Reflection::Type::singleton<shared_ptr<Instance>>()
extern "C" const RBX::Reflection::Type* fn_0056cae0();

// INFERRED: a reflection value holding a type pointer and a boost::any.
struct ReflValue {
    const RBX::Reflection::Type* type;
    boost::any value;

    template<class T>
    void set(const T& v)
    {
        type = fn_0056cae0();
        value = v;
    }
};

// INFERRED: a single-inheritance target class, so the member pointer is 4 bytes.
class InvokeTarget {
public:
    InstancePtr callFn(int);
};

typedef InstancePtr (InvokeTarget::*InstanceMethod)(int);

// INFERRED: a bound member-function descriptor, with the member pointer at +0x38 and the object offset at +0x3c.
struct InstanceMethodInvoker {
    char pad[0x38];
    InstanceMethod fn;
    int thisAdjust;
};

extern "C" void __fastcall fn_0049b0b0(InstanceMethodInvoker* self, int unusedEdx,
                                       int object,
                                       ReflValue* result,
                                       void* args)
{
    result->set((((InvokeTarget*)(object + self->thisAdjust))->*(self->fn))(*fn_0056ea60(args, unusedEdx)));
}

// INFERRED: callee is a true __thiscall member (no edx setup in the original); a member decl
// avoids the fastcall dummy-edx zeroing. Mangled name aliased to the shared fn_ symbol.
struct Chatted_Event { int run(int a1, int a2, int a3); };
#pragma comment(linker, "/alternatename:?run@Chatted_Event@@QAEHHHH@Z=_fn_00492890")

extern "C" void fn_007fb770(void);
extern Chatted_Event g_0096fca0_obj;
extern "C" int __cdecl atexit(void (__cdecl *)(void));

// INFERRED: static initializer registering the "Chatted" event (message, recipient), then atexit destructor
extern "C" void fn_007f12c0(void)
{
    g_0096fca0_obj.run((int)"Chatted", (int)"message", (int)"recipient");
    atexit(fn_007fb770);
}
