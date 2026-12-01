extern "C" void __fastcall fn_005446b0(void* self);
extern "C" int __fastcall fn_004023f0(void* self, int unusedEdx, int a1);
extern "C" void (__stdcall *__imp__invalid_parameter_noinfo)(void);

// INFERRED: checked-iterator ctor (_SECURE_SCL): range [begin+0xc, +0x10] validates position
struct CheckedIter {
    int field0;
    unsigned pos;
    int pad8;
    unsigned lo;
    unsigned hi;
};

struct CheckedIterOwner {
    int field0;
    unsigned pos;
};

extern "C" void* __fastcall fn_005444a0(CheckedIterOwner* self, int unusedEdx, unsigned pos, CheckedIter* cont)
{
    fn_005446b0(self);
    if (!cont || cont->lo > pos || pos > cont->hi)
        __imp__invalid_parameter_noinfo();
    while (0) {}
    fn_004023f0(self, 0, (int)cont);
    self->pos = pos;
    return self;
}

#include <stdlib.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

namespace std {
class _Iterator_base_aux { // INFERRED: exe name ?_Same_container@_Iterator_base_aux@std@@QBE_NABV12@@Z (class)
public:
    bool _Same_container(const _Iterator_base_aux&) const;
};
}

// INFERRED: callee takes no stack args (none pushed); returns bool in al (iterator has-container check)
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: checked vector iterator operator-: layout { proxy, ptr }
struct VecIter {
    int proxy;
    int* ptr;
};

extern "C" int __fastcall fn_00544500(VecIter* self, int unusedEdx, VecIter* other)
{
    if (!fn_00402410(self, 0) ||
        !reinterpret_cast<std::_Iterator_base_aux*>(self)->_Same_container(
            *reinterpret_cast<std::_Iterator_base_aux*>(other))) {
        _invalid_parameter_noinfo();
    }
    do {
    } while (0);
    return (int)(self->ptr - other->ptr);
}

// INFERRED: layout of the clipper object and the 8-byte sort pair; only the field at +0x10 is used here.
struct ClipperSelf {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    int endPtr; // +0x10: end of vertex array
};

struct SortedPair {
    int a;
    int b;
};

extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
// ConvexHull2<float>::SortedVertex::operator!=
extern "C" bool __fastcall fn_00540f20(SortedPair* self, int unusedEdx, SortedPair* other);
// stdext::unchecked_copy<Vertex*,Vertex*>
extern "C" int __cdecl fn_00545e60(int first, int last, int dest);

extern "C" SortedPair* __fastcall fn_00541400(ClipperSelf* self, int unusedEdx, SortedPair* ret,
                                              int a1, int a2, int a3, int a4)
{
    SortedPair first;
    SortedPair second;

    fn_00541360(self, 0, (int)&first, a1, a2);
    fn_00541360(self, 0, (int)&second, a3, a4);

    if (fn_00540f20(&first, 0, &second)) {
        int newEnd = fn_00545e60(second.b, self->endPtr, first.b);
        fn_005414a0(self, 0, newEnd, self->endPtr);
        self->endPtr = newEnd;
    }

    ret->a = first.a;
    ret->b = first.b;
    return ret;
}

// INFERRED: opaque storage for the SignalDesc global at 0x97abec
struct SignalDescObj {
    void ctor(const char* name, const char* part);
};
extern SignalDescObj g_0097abec;

extern "C" void fn_007ffa30(void);

extern "C" void fn_007f6e40(void)
{
    g_0097abec.ctor("AssemblyAdded", "part");
    atexit(fn_007ffa30);
}

// INFERRED: SignalDesc constructor modeled as a thiscall member on an opaque struct
struct SignalDescOpaque {
    void ctor(const char* name, const char* argName);
};
extern SignalDescOpaque g_0097ac20;

extern "C" void fn_007ff9f0(void);

extern "C" void fn_007f6e60()
{
    g_0097ac20.ctor("AssemblyRemoved", "part");
    atexit(fn_007ff9f0);
}

// INFERRED: no class header was provided, so this is a self-contained layout
// built from the offsets used in the disassembly.
struct PhysicsReceiveMethodEnumDesc;

extern "C" int fn_006a0920(int a1);
extern "C" void* g_008240c4[];  // vtable
extern "C" char g_0093a918;     // type_info for the enum type

// EnumDescriptor::EnumDescriptor(const char*, const type_info&)
extern "C" void* __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
// std::map tree constructors
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
// EnumDesc::addPair(value, name)
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

// INFERRED: each of the five containers at 0x70..0xd0 is a 0x18-byte list/map
// whose sentinel node is allocated with a 4-byte operator new.
static inline void initContainer(int* c)
{
    int* node = (int*)fn_006a0920(4);
    if (node)
        *node = (int)c;
    else
        node = 0;
    c[0] = (int)node;
    c[3] = 0;
    c[4] = 0;
    c[5] = 0;
}

extern "C" PhysicsReceiveMethodEnumDesc* __fastcall fn_004aa2c0(PhysicsReceiveMethodEnumDesc* self, int unusedEdx)
{
    char* base = (char*)self;
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, "PhysicsReceiveMethod", &g_0093a918);
    *(void***)base = g_008240c4;

    fn_00446110(base + 0x30, 0, &tmpA, &tmpB);
    fn_00446110(base + 0x50, 0, &tmpA, &tmpB);

    initContainer((int*)(base + 0x70));
    initContainer((int*)(base + 0x88));
    initContainer((int*)(base + 0xa0));
    initContainer((int*)(base + 0xb8));
    initContainer((int*)(base + 0xd0));

    fn_0064d530(self, 0, 0, "Direct");
    fn_0064d530(self, 0, 1, "Interpolation");
    return self;
}

extern "C" char g_004aa700[];   // INFERRED: unnamed global at 0x004aa700 in the original
extern "C" char g_00971204[];   // INFERRED: unnamed global at 0x00971204 in the original

// INFERRED: callees keep the fn_<addr> convention.
extern "C" void __cdecl fn_00557330(void *, void *);   // boost::call_once
extern "C" void * __cdecl fn_004aa6a0();               // getter
extern "C" void * __cdecl fn_0049ec80();               // classDescriptor

extern void *g_0082422c[];                             // INFERRED: vtable at 0x82422c

struct Local_004aa9a0_Owner {
    int *pointer;
    Local_004aa9a0_Owner(int *p) : pointer(p) {}
    ~Local_004aa9a0_Owner() { if (pointer) delete pointer; }
    int *release() { int *p = pointer; pointer = 0; return p; }
};

// INFERRED: getset helper at 0x4a9c50
extern Local_004aa9a0_Owner __cdecl fn_004a9c50(int, int, int, int);

struct Local_004aa9a0_S {
    unsigned char data[24];
    void *descriptor;
    int *owned;
    void *secondary;
};

// INFERRED: PropertyDescriptor ctor at 0x56c650
extern "C" void __fastcall fn_0056c650(void *self, int unusedEdx, void *creator, void *d, int a, int b, int g);

extern "C" Local_004aa9a0_S * __fastcall fn_004aa9a0(Local_004aa9a0_S *self, int unusedEdx,
                                                     int a, int b, int c, int d, int e, int f, int g)
{
    fn_00557330((void *)g_004aa700, (void *)g_00971204);
    void *desc = fn_004aa6a0();
    void *creator = fn_0049ec80();
    fn_0056c650(self, 0, creator, desc, a, b, g);
    self->descriptor = desc;
    *reinterpret_cast<void ***>(self) = g_0082422c;
    self->owned = fn_004a9c50(c, d, e, f).release();
    fn_00557330((void *)g_004aa700, (void *)g_00971204);
    self->secondary = fn_004aa6a0();
    return self;
}

namespace RBX {

// INFERRED: base type owning a heap buffer at +0x18
struct PropBase {
    char pad[0x14];
    char* owned;
    virtual void f() {}
    virtual ~PropBase() {
        delete owned;
    }
};

// INFERRED: derived type; its vptr is reset to the base vtable after the base body
struct PropTest3 : public PropBase {
    virtual ~PropTest3() {}
};

static PropTest3 prop_Test3;

}

// INFERRED: unknown globals declared as externs
extern "C" void* g_00971350;
extern "C" void* g_00971338;
// INFERRED: base vtable symbol stored at 0x80b730
extern "C" char g_0080b730;

extern "C" void fn_007fbed0(void)
{
    if (g_00971350)
        operator delete(g_00971350);
    g_00971338 = &g_0080b730;
}
