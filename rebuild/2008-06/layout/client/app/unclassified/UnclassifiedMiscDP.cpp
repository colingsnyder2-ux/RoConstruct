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

// INFERRED: no native headers available; local stand-ins reproduce the layout.
// INFERRED: the heap pointer at +0x18 is a member object whose dtor frees it with a null check,
// so the base (Descriptor) vtable store comes after the delete.
#include <new>

namespace RBX {
class TextureId;
namespace Reflection {
class Descriptor {
public:
    virtual ~Descriptor() {}
    int pad[5];
};
struct Owned {
    char* p;
    Owned() : p(0) {}
    ~Owned() { if (p) operator delete(p); }
};
template <class T, bool B>
class BoundProp : public Descriptor {
public:
    BoundProp() {}
    ~BoundProp() {}
    Owned owned; // INFERRED: member at +0x18
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, true> prop_SkyRt;
};
Reflection::BoundProp<TextureId, true> Sky::prop_SkyRt;
}

extern "C" char g_0097a88c[];
extern "C" char g_0097a980[];
// INFERRED: no native class header available; file-local layout mirrors the verified analog.
struct Local_005e2420_Instance {
    char padding[0x288];
    float value;
};

extern "C" int fn_004651c0(int a1);
extern "C" void __fastcall fn_0040db00(Local_005e2420_Instance* self, int unusedEdx, void* descriptor);
extern "C" void* __fastcall fn_0056b620(void* self, int unusedEdx, void* source);
extern "C" void __fastcall fn_005e1f00(void* self, int unusedEdx, const float* value, int flags);
extern "C" void __fastcall fn_00555350(int self);

extern "C" void __fastcall fn_005e2420(Local_005e2420_Instance* self, int unusedEdx, float v)
{
    if (v != self->value) {
        self->value = v;
        fn_0040db00(self, 0, (void*)(unsigned)g_0097a980);
        void* entry = fn_0056b620((void*)(unsigned)g_0097a88c, 0, self->padding + 0x14);
        if (entry)
            fn_005e1f00((char*)entry + 0x10, 0, &v, 0);
        int provider = fn_004651c0((int)self);
        if (provider)
            fn_00555350(provider);
    }
}

extern "C" int __fastcall fn_005fbff0(void* self, int unusedEdx, int a1);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout from disassembly; vector-like container of 8-byte elements (begin +0xc, end +0x10).
struct PairVec {
    char pad[0xc];
    struct Elem { int first; int second; } *begin;
    Elem* end;
};

struct Target {
    char pad[0x108];
    PairVec* vec;
};

extern "C" bool __fastcall fn_005fc0a0(Target* self, int unusedEdx, unsigned int index)
{
    PairVec* v = self->vec;
    unsigned int size = v ? (unsigned int)(v->end - v->begin) : 0;
    if (index > size)
        return false;
    unsigned int i = index - 1;
    if (i >= (unsigned int)(v->end - v->begin))
        _invalid_parameter_noinfo();
    fn_005fbff0(self, 0, v->begin[i].first);
    return true;
}
