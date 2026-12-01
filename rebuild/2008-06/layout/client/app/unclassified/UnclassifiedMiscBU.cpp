extern "C" char g_0059c490[];   // INFERRED: unnamed global at 0x0059c490 in the original
extern "C" char g_00832f74[];   // INFERRED: unnamed global at 0x00832f74 in the original
extern "C" char g_0097648c[];   // INFERRED: unnamed global at 0x0097648c in the original
#include <new>

typedef unsigned Word;

struct Triple
{
    Word a, b, c;
};

// boost::call_once(void(*)(), long&)
extern "C" void __cdecl fn_00557330(void*, void*);
// INFERRED: these two return descriptors (0059c430 first, 0059c7f0 second)
extern "C" Word __cdecl fn_0059c430();
extern "C" Word __cdecl fn_0059c7f0();
// operator delete
extern "C" void __cdecl fn_006a067a(void*);

struct Owner
{
    void* p;

    Owner(Owner&);
    ~Owner();
};

__forceinline Owner::Owner(Owner& other)
{
    void* value = other.p;
    other.p = 0;
    p = value;
}

__forceinline Owner::~Owner()
{
    if (p)
        fn_006a067a(p);
}

// INFERRED: struct return via hidden pointer, caller-cleaned stack args
extern "C" Owner __cdecl fn_0059a5e0(Triple, Triple);

struct Base
{
    Word table;
    Word data[5];
    Word descriptor;

    Base(Word, Word, Word);
    // INFERRED: real thiscall member (0056c650, PropertyDescriptor ctor)
    void initialize(Word, Word, Word, Word, Word);
    ~Base();
};

__forceinline Base::Base(Word name, Word attributes, Word flags)
{
    fn_00557330(reinterpret_cast<void*>(((int)&g_0059c490)),
                reinterpret_cast<void*>(((int)&g_0097648c)));
    Word classDescriptor = fn_0059c430();
    Word typeDescriptor = fn_0059c7f0();
    initialize(typeDescriptor, classDescriptor, name, attributes, flags);
    descriptor = classDescriptor;
}

struct Local_0059d130 : Base
{
    Owner binding;
    Word finalDescriptor;

    Local_0059d130(Word, Word, Triple, Triple, Word);
};

Local_0059d130::Local_0059d130(Word name, Word attributes, Triple first, Triple second, Word flags)
    : Base(name, attributes, flags),
      binding((table = ((int)&g_00832f74), fn_0059a5e0(first, second)))
{
    fn_00557330(reinterpret_cast<void*>(((int)&g_0059c490)),
                reinterpret_cast<void*>(((int)&g_0097648c)));
    finalDescriptor = fn_0059c430();
}

extern "C" Local_0059d130* __fastcall fn_0059d130(Local_0059d130* self, int unusedEdx,
                                                  Word name, Word attributes,
                                                  Word f0, Word f1, Word f2,
                                                  Word s0, Word s1, Word s2,
                                                  Word flags)
{
    Triple first = { f0, f1, f2 };
    Triple second = { s0, s1, s2 };
    return new (self) Local_0059d130(name, attributes, first, second, flags);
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
