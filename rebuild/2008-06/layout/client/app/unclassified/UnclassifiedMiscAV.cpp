#include <stdlib.h>

// INFERRED: Script ctor (0x5c9f70) is thiscall with one stack arg; shared_ptr<Script,Deleter> ctor (0x5c92e0) is thiscall (ptr, deleter).
extern "C" void __fastcall fn_005c9f70(void* self, int unusedEdx, void* arg);
extern "C" void __fastcall fn_005c92e0(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: sret-style factory returning boost::shared_ptr<RBX::Script> via hidden first arg
extern "C" void* fn_005ca1c0(void* ret, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x160);
    if (p)
        fn_005c9f70(p, 0, arg);
    fn_005c92e0(ret, 0, p, deleter);
    return ret;
}

#include <new>

// INFERRED: the layout below is reconstructed from the disassembly only.
// The source object starts with a pointer to a manager whose first dword is a
// cdecl function pointer. The clone op is guessed to be 0.
struct FnManager {
    void (__cdecl *manage)(void* in, void* out, int op);
};

struct FnSource {
    FnManager* mgr;   // +0
    int pad;          // +4
    char buf[1];      // +8 (inline functor storage)
};

// INFERRED: a boost::function-like copy constructor with a vtable at +0.
struct FnHolder {
    virtual ~FnHolder() {}
    int unused;          // +4 (left uninitialised)
    FnManager* mgr;      // +8
    int pad;             // +0xc
    char buf[16];        // +0x10

    explicit FnHolder(FnSource* src) {
        mgr = 0;
        if (src->mgr != 0) {
            mgr = src->mgr;
            src->mgr->manage(src->buf, buf, 0);
        }
    }
};

extern "C" FnHolder* __fastcall fn_004b1940(FnHolder* self, int unusedEdx, FnSource* src)
{
    return new (self) FnHolder(src);
}

#include <vector>
#include <boost/shared_ptr.hpp>

namespace RBX {
class Instance;
class Name;
}

// INFERRED: 0x4b3380 is the cached lookup of the Decal service in ServiceProvider
// (index from doGetClassIndex, slot filled via findServiceByClassName(Name::sDecal)).
extern "C" int fn_004ab470();                      // doGetClassIndex<Decal>
extern "C" const RBX::Name& fn_004ab0f0();         // Name::doDeclare<sDecal>
extern "C" void __fastcall fn_00572a90(void* self, int unusedEdx,
                                       boost::shared_ptr<RBX::Instance>* out,
                                       const RBX::Name& className); // findServiceByClassName

struct ServiceProviderLike {
    char pad[0x190];
    std::vector<boost::shared_ptr<RBX::Instance> > services; // INFERRED: at +0x190
};

extern "C" RBX::Instance* __fastcall fn_004b3380(ServiceProviderLike* self, int unusedEdx)
{
    unsigned index = (unsigned)fn_004ab470();
    if (index + 1 > self->services.size())
        self->services.resize(index + 1);
    else if (self->services[index])
        return self->services[index].get();

    boost::shared_ptr<RBX::Instance> found;
    fn_00572a90(self, 0, &found, fn_004ab0f0());
    RBX::Instance* raw = found.get();
    if (!raw)
        return 0;
    self->services[index] = found;
    return raw;
}

extern "C" void* fn_006a0920(unsigned int size);
extern "C" int __fastcall fn_005e41d0(void* self, int unusedEdx, void* a1);
void __cdecl operator delete(void*);

// INFERRED: unknown globals are vtable addresses; declared as opaque externs
extern "C" char g_0083e13c[];
extern "C" char g_0083f4dc[];
extern "C" char g_0083f4d0[];
extern "C" char g_0083f4c8[];
extern "C" char g_0083f4c0[];
extern "C" char g_0083f4b0[];
extern "C" char g_0083f4a0[];
extern "C" char g_0083f490[];
extern "C" char g_0083f480[];
extern "C" char g_0083f470[];
extern "C" char g_0083f460[];
extern "C" char g_0083f448[];

namespace RBX {
struct RotateJoint {
    unsigned int words[49];
    RotateJoint();
};
}

struct Connector : RBX::RotateJoint {
    float value;
    // INFERRED: class-level allocation routes to the original allocator func_006a0920
    static void* operator new(unsigned int n) { return fn_006a0920(n); }
    Connector() : RBX::RotateJoint(), value(0.0f) {
        words[0] = (unsigned int)g_0083e13c;
    }
};

struct Factory {
    unsigned int words[77];
    // INFERRED: base-constructor helper func_005e41d0 called as a true __thiscall
    // (no edx setup); bound at link time to the fastcall C-linkage symbol.
    int fn_005e41d0(void* a1);
};

// INFERRED: thiscall(ecx, 1 stack arg) is ABI-compatible with fastcall(ecx, dummy edx, 1 stack arg)
#pragma comment(linker, "/alternatename:?fn_005e41d0@Factory@@QAEHPAX@Z=@fn_005e41d0@12")

extern "C" Factory* __fastcall fn_005e4c60(Factory* self, int unusedEdx)
{
    Connector* c = new Connector;
    self->fn_005e41d0(c);
    self->words[0]  = (unsigned int)g_0083f4dc;
    self->words[4]  = (unsigned int)g_0083f4d0;
    self->words[5]  = (unsigned int)g_0083f4c8;
    self->words[8]  = (unsigned int)g_0083f4c0;
    self->words[9]  = (unsigned int)g_0083f4b0;
    self->words[17] = (unsigned int)g_0083f4a0;
    self->words[25] = (unsigned int)g_0083f490;
    self->words[33] = (unsigned int)g_0083f480;
    self->words[41] = (unsigned int)g_0083f470;
    self->words[49] = (unsigned int)g_0083f460;
    self->words[76] = (unsigned int)g_0083f448;
    return self;
}

extern "C" char g_0083e17c[];   // INFERRED: unnamed global at 0x0083e17c in the original
extern "C" char g_0083f520[];   // INFERRED: unnamed global at 0x0083f520 in the original
extern "C" char g_0083f538[];   // INFERRED: unnamed global at 0x0083f538 in the original
extern "C" char g_0083f548[];   // INFERRED: unnamed global at 0x0083f548 in the original
extern "C" char g_0083f558[];   // INFERRED: unnamed global at 0x0083f558 in the original
extern "C" char g_0083f568[];   // INFERRED: unnamed global at 0x0083f568 in the original
extern "C" char g_0083f578[];   // INFERRED: unnamed global at 0x0083f578 in the original
extern "C" char g_0083f588[];   // INFERRED: unnamed global at 0x0083f588 in the original
extern "C" char g_0083f598[];   // INFERRED: unnamed global at 0x0083f598 in the original
extern "C" char g_0083f5a0[];   // INFERRED: unnamed global at 0x0083f5a0 in the original
extern "C" char g_0083f5a8[];   // INFERRED: unnamed global at 0x0083f5a8 in the original
extern "C" char g_0083f5b4[];   // INFERRED: unnamed global at 0x0083f5b4 in the original

extern "C" void* fn_006a0920(unsigned int size);   // INFERRED: allocator (operator new analog)
extern "C" void fn_006a0900(void* p);              // INFERRED: matching delete (unwind path)

// INFERRED: file-local layout for the allocated joint (RotateJoint base + float at 0xc4)
struct Local_005e4dd0JointBase {
    unsigned int words[49];
    Local_005e4dd0JointBase();   // stands for RBX::RotateJoint::RotateJoint (0x645a70)
};

struct Local_005e4dd0Joint : Local_005e4dd0JointBase {
    float value;
    Local_005e4dd0Joint() : Local_005e4dd0JointBase(), value(0.0f)
    {
        words[0] = (unsigned int)&g_0083e17c;
    }
    static void* operator new(unsigned int n) { return fn_006a0920(n); }
    static void operator delete(void* p) { fn_006a0900(p); }
};

struct Local_005e4dd0Obj {
    unsigned int words[77];
    void Base(Local_005e4dd0JointBase* j);   // stands for fn_005e42b0 (thiscall, 1 arg)
};

extern "C" Local_005e4dd0Obj* __fastcall fn_005e4dd0(Local_005e4dd0Obj* self, int unusedEdx)
{
    self->Base(new Local_005e4dd0Joint);
    self->words[0]  = (unsigned int)&g_0083f5b4;
    self->words[4]  = (unsigned int)&g_0083f5a8;
    self->words[5]  = (unsigned int)&g_0083f5a0;
    self->words[8]  = (unsigned int)&g_0083f598;
    self->words[9]  = (unsigned int)&g_0083f588;
    self->words[17] = (unsigned int)&g_0083f578;
    self->words[25] = (unsigned int)&g_0083f568;
    self->words[33] = (unsigned int)&g_0083f558;
    self->words[41] = (unsigned int)&g_0083f548;
    self->words[49] = (unsigned int)&g_0083f538;
    self->words[76] = (unsigned int)&g_0083f520;
    return self;
}

// INFERRED: no headers available, so the types are minimal local stand-ins.
// INFERRED: vptr at +0, a member with a destructor at +0x1c that frees a heap pointer.
// INFERRED: nothrow destructor chain, since the original has no EH frame.
namespace RBX {
class TextureId {};
namespace Reflection {
class PropDescriptor {
public:
    int pad[6];
    PropDescriptor() { pad[0] = 0; }
    virtual ~PropDescriptor() throw() {}
    virtual void f() {}
};
struct Holder {
    char* p;
    Holder() : p(0) {}
    ~Holder() throw() { if (p) delete p; }
};
template<class T, int N>
class BoundProp : public PropDescriptor {
public:
    Holder storage; // INFERRED: member at +0x1c, destroyed before the base vptr reset
    virtual ~BoundProp() throw() {}
    virtual void f() {}
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
