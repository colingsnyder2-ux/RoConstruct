// INFERRED: Src/Dst are opaque polymorphic types; real names unknown (TDs 0x92907c / 0x92e15c).
// Src has a parent pointer at +0x104 (vptr + 0x100 bytes of unknown members).
struct Dst;
struct Src {
    virtual ~Src() {}
    char pad[0x100];
    Src* parent; // +0x104
};
struct Dst : Src {
};

extern "C" void* __fastcall fn_004530f0(Dst* self, int unusedEdx);

// INFERRED: cdecl; walks the parent chain to the first Dst ancestor-or-self, then tail-calls fn_004530f0.
extern "C" void* fn_00492e00(Src* node)
{
    for (; node; node = node->parent) {
        Dst* d = dynamic_cast<Dst*>(node);
        if (d)
            return fn_004530f0(d, 0);
    }
    return 0;
}

#include <new>

extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)

struct RefCount {
    long unused;
    volatile long count;
};

struct Argument {
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;
    unsigned long unused;
};

// StringConverter<CoordinateFrame>::convertToValue (cdecl, returns bool)
extern "C" bool __cdecl fn_0060a2f0(void*);
// ContentProvider::CachedContent::~CachedContent (thiscall, ecx = &arg)
extern "C" void __fastcall fn_00422c60(Argument* self);

// INFERRED: unknown global at 0x00821ca0 (likely a vtable / type tag); only its address is stored
extern "C" void* g_00821ca0;

struct Payload {
    unsigned long first;
    unsigned long value1;
    RefCount* ref1;
    unsigned long value2;
    RefCount* ref2;

    __forceinline Payload(unsigned long, const Argument&);
};

__forceinline Payload::Payload(unsigned long value, const Argument& arg) {
    first = value;
    value1 = arg.value1;
    ref1 = arg.ref1;
    if (ref1)
        _InterlockedIncrement(&ref1->count);
    value2 = arg.value2;
    ref2 = arg.ref2;
    if (ref2)
        _InterlockedIncrement(&ref2->count);
}

// INFERRED: object layout (tag at +0, payload at +8)
struct S {
    void* tag;
    unsigned long unused;
    Payload payload;
};

// INFERRED: the five dwords after 'first' on the stack form a by-value Argument
extern "C" S* __fastcall fn_00492ea0(S* self, int unusedEdx, unsigned long first, Argument arg) {
    self->tag = 0;
    if (!fn_0060a2f0(&first)) {
        new (&self->payload) Payload(first, arg);
        self->tag = &g_00821ca0;
        fn_00422c60(&arg);
        return self;
    }
    self->tag = 0;
    fn_00422c60(&arg);
    return self;
}

#include <set>

extern "C" int fn_00492110(int a1);
extern "C" int __fastcall fn_004950a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0048d7a0(void* self, int unusedEdx);

// INFERRED: 0x24-byte scratch object handed to fn_00492110.
struct Fn4952f0Buf {
    unsigned char bytes[0x24];
};

// INFERRED: the real code reads its inputs from the caller's stack frame
// (the declared ABI has no stack arguments). That cannot be expressed in
// C++, so the inputs are modelled as members of the object passed in ecx.
struct Fn4952f0Self {
    std::set<unsigned char> keys; // INFERRED
    int a;                        // INFERRED
    int b;                        // INFERRED
};

extern "C" int __fastcall fn_004952f0(Fn4952f0Self* self, int unusedEdx)
{
    Fn4952f0Buf buf;
    int r;
    {
        // copy of the set is made (std::_Tree copy ctor) and handed on
        std::set<unsigned char> copy(self->keys);
        fn_00492110((int)&buf);
        r = fn_004950a0((void*)&buf, 0, self->a, self->b);
    }
    fn_0048d7a0((void*)&buf, 0);
    return r;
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

// INFERRED: no native headers were provided, so minimal local declarations stand in for them.
#include <vector>
#include <cstddef>
#include <boost/shared_ptr.hpp>

namespace RBX {

class ServiceProvider;

class Instance {
public:
    void setParent(Instance* parent);
};

class RunService : public Instance {
};

template<class T>
class Creatable {
public:
    template<class U>
    static boost::shared_ptr<U> create();
};

class ServiceProvider : public Instance {
public:
    // INFERRED: vector of shared_ptr<Instance> at +0x19c, filled by create<>
    mutable std::vector< boost::shared_ptr<Instance> > services;

    template<class T> static unsigned int doGetClassIndex();
    template<class T> T* create() const;
};

} // namespace RBX

// INFERRED: callee 0x452c80 is a thiscall lookup (ServiceProvider::find<RunService>) taking this in ecx
extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self, int unusedEdx);
// INFERRED: once-init routine and flag used with boost::call_once
extern "C" void fn_00450860();
extern long g_runServiceClassIndexFlag;

namespace boost {
void call_once(void (*f)(), long& flag);
}

template<>
RBX::RunService* RBX::ServiceProvider::create<RBX::RunService>() const
{
    RBX::RunService* existing = fn_00452c80(this, 0);
    if (existing)
        return existing;

    boost::shared_ptr<RBX::RunService> result = RBX::Creatable<RBX::Instance>::create<RBX::RunService>();

    boost::call_once(&fn_00450860, g_runServiceClassIndexFlag);
    unsigned int index = doGetClassIndex<RBX::RunService>();

    services[index] = result;

    result->setParent(const_cast<RBX::ServiceProvider*>(this));
    return result.get();
}
