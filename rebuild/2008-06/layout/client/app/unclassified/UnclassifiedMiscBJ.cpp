#include <stdlib.h>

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

#include <typeinfo>

// INFERRED: no native headers were provided, so every type here is a local
// stand-in that follows the disassembly offsets. The members have non-trivial
// destructors so that the compiler emits the same EH state numbers
// (0, 1, 2, 4, 6, 8, 0xa, 0xc) as the original constructor.

namespace RBX {
namespace Reflection {
class EnumDescriptor {
protected:
    EnumDescriptor(const char* name, const type_info& ti);   // 0x56c590
    virtual ~EnumDescriptor();
    char base[0x2c];
};
}
}

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" const type_info g_0093a8e0;   // INFERRED: type_info of the enum type

struct MapMember {                       // 0x20 bytes
    char data[0x20];
    __forceinline MapMember()
    {
        char a, b;
        fn_00446110(this, 0, &a, &b);
    }
    ~MapMember() { *(volatile int*)this = 0; }
};

struct ListBase {
    ~ListBase() { *(volatile int*)this = 0; }
};

struct ListMember : ListBase {           // 0x18 bytes
    ListMember** node;                   // +0x00
    int pad[2];
    int a;                               // +0x0c
    int b;                               // +0x10
    int c;                               // +0x14
    __forceinline ListMember()
    {
        ListMember** p = (ListMember**)fn_006a0920(4);
        if (p) {
            *p = this;
        } else {
            p = 0;
        }
        node = p;
        a = 0;
        b = 0;
        c = 0;
    }
    ~ListMember() { *(volatile int*)this = 0; }
};

#pragma warning(disable: 4291)
struct PhysicsSendMethodDesc : RBX::Reflection::EnumDescriptor {
    MapMember map1;     // +0x30
    MapMember map2;     // +0x50
    ListMember l0;      // +0x70
    ListMember l1;      // +0x88
    ListMember l2;      // +0xa0
    ListMember l3;      // +0xb8
    ListMember l4;      // +0xd0

    // INFERRED: non-throw placement new so no null check is emitted
    static __forceinline void* operator new(unsigned int, void* p) { return p; }

    __forceinline PhysicsSendMethodDesc()
        : EnumDescriptor("PhysicsSendMethod", g_0093a8e0)
    {
        fn_0064d530(this, 0, 0, "ErrorComputation");
        fn_0064d530(this, 0, 1, "RoundRobin");
    }
    ~PhysicsSendMethodDesc() {}
};

extern "C" PhysicsSendMethodDesc* __fastcall fn_004aa150(PhysicsSendMethodDesc* self, int unusedEdx)
{
    return new (self) PhysicsSendMethodDesc();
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
