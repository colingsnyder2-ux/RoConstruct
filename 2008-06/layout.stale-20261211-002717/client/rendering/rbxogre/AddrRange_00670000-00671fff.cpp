#include <string>

// INFERRED: all class/layout names below are guesses from the disassembly
// (no headers were provided).

extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx); // ReferenceCountedObject::zeroWeakPointers

struct RcObj;

// INFERRED: G3D::ReferenceCountedPointer-like smart pointer
struct RcPtr {
    RcObj* p;
    RcPtr() {} // intentionally uninitialised (used as an out-parameter)
    inline ~RcPtr();
};

struct RcObj {
    virtual ~RcObj() {}
    long refCount; // +4
    int  pad8;     // +8 (weak pointer list)
    std::string name; // +0xc
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void getChild(RcPtr* out, int arg) {} // slot 6 (+0x18)
};

extern "C" long __stdcall InterlockedDecrement(volatile long*);

inline RcPtr::~RcPtr()
{
    RcObj* o = p;
    if (o) {
        if (InterlockedDecrement(&o->refCount) == 0) {
            fn_0045ad90(p, 0);
            if (p) delete p;
        }
        p = 0;
    }
}

// INFERRED: owner object: +4 an int id, +8 a std::string
struct Owner {
    int         unk0;
    int         id;
    std::string name;
};

extern "C" void __fastcall fn_006700e0(Owner* self, int unusedEdx, int arg1, RcPtr arg2)
{
    if (arg2.p == 0) {
        self->name = "";  // INFERRED: literal at 0x80b716
        return;
    }
    self->name = arg2.p->name;
    RcPtr child;
    arg2.p->getChild(&child, self->id);
}

// INFERRED: this is an MSVC 2008 checked std::vector<8-byte element>::insert(iterator where, const T& val).
// Iterators are {container proxy, pointer} pairs, and the result is returned through a hidden out pointer.
struct Vec8 {
    void* proxy;        // +0x00 checked-iterator container pointer
    int   pad[2];       // +0x04, +0x08
    char* first;        // +0x0c
    char* last;         // +0x10
};

struct Iter8 {
    void* cont;
    char* ptr;
};

extern "C" int __fastcall fn_0065af80(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

extern "C" Iter8* __fastcall fn_00671c90(Vec8* self, int unusedEdx, Iter8* out, void* whereCont, char* wherePtr, const void* val)
{
    int off;
    if (((unsigned)(self->last - self->first) & 0xfffffff8u) == 0)
        off = 0;
    else
        off = (int)(wherePtr - self->first) >> 3;

    fn_0065af80(self, 0, (int)whereCont, (int)wherePtr, 1, (int)val);

    char* first = self->first;
    void* cont = self->proxy;
    out->cont = cont;
    out->ptr = first + off * 8;
    return out;
}

// INFERRED: object with two heap pointers at +4 and +8; +4 holds an Ogre
// object with a TexturePtr member at +0x20c. Layout from disassembly only.
struct Obj670710 {
    int pad0;
    char* owned;     // +4, object with TexturePtr at +0x20c
    void* buffer;    // +8
};

// TexturePtr destructor, imported from rgmain (thiscall, ecx = this)
extern "C" void __fastcall fn_00804c8c_TexturePtrDtor(void* self, int unusedEdx);

extern "C" void __fastcall fn_00670710(Obj670710* self, int unusedEdx)
{
    char* p = self->owned;
    if (p) {
        fn_00804c8c_TexturePtrDtor(p + 0x20c, 0);
        operator delete(p);
    }
    operator delete(self->buffer);
}
