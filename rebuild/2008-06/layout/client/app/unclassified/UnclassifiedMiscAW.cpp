// INFERRED: no native headers were shown, so the types below are local stand-ins.
// INFERRED: the [vtbl+4] / [vtbl+8] calls and the +4/+8 counters match a boost 1.33 style
// sp_counted_base (vptr, use_count, weak_count). The array members are weak_ptr<PartInstance>
// (weak_count add/release on assignment from a temporary shared_ptr).
#include <intrin.h>

namespace boost {

struct sp_counted_base {
    virtual void slot0() = 0;      // dtor slot
    virtual void dispose() = 0;    // [vtbl+4]
    virtual void destroy() = 0;    // [vtbl+8]
    long use_count_;               // +4
    long weak_count_;              // +8

    void weak_add_ref() { _InterlockedExchangeAdd(&weak_count_, 1); }
    void weak_release() {
        if (_InterlockedExchangeAdd(&weak_count_, -1) == 1) destroy();
    }
    void release() {
        if (_InterlockedExchangeAdd(&use_count_, -1) == 1) {
            dispose();
            weak_release();
        }
    }
};

template<class T> class shared_ptr {
public:
    T* px;
    sp_counted_base* pi;
    ~shared_ptr() { if (pi) pi->release(); }
};

template<class T> class weak_ptr {
public:
    T* px;
    sp_counted_base* pi;
    __declspec(noinline) weak_ptr() : px(0), pi(0) {}
    __declspec(noinline) ~weak_ptr() { if (pi) pi->weak_release(); }
    weak_ptr& operator=(shared_ptr<T> const& r) {
        px = r.px;
        sp_counted_base* t = r.pi;
        if (t) t->weak_add_ref();
        if (pi) pi->weak_release();
        pi = t;
        return *this;
    }
};

} // namespace boost

namespace RBX {
    class Primitive;
    class PartInstance {
    public:
        static PartInstance* fromPrimitive(Primitive* p);
    };
    template<class T> boost::shared_ptr<T> shared_from(T* p);
}

// INFERRED: the argument holds two Primitive* at +0xc and +0x10.
struct JointArg {
    char pad[0xc];
    RBX::Primitive* prim0;
    RBX::Primitive* prim1;
};

extern "C" char g_0083e354[];
extern "C" char g_0083e344[];
extern "C" char g_0083e33c[];
extern "C" char g_0083e334[];
extern "C" char g_0083e324[];
extern "C" char g_0083e314[];
extern "C" char g_0083e304[];
extern "C" char g_0083e2f4[];
extern "C" char g_0083e2e4[];
extern "C" char g_0083e2d4[];
extern "C" char g_0083e2bc[];

extern "C" int __fastcall fn_006454a0(void* self, int unusedEdx, int a1);

// INFERRED: DescribedCreatable<Script,Instance,sScript> base (size 0x134), ctor is fn_005e37d0.
struct ScriptBase {
    char pad[0x134];
    ScriptBase();
    __declspec(noinline) ~ScriptBase() {}
};
#pragma comment(linker, "/alternatename:??0ScriptBase@@QAE@XZ=@fn_005e37d0@4")

static __forceinline void setVt(char* p, int off, const void* v)
{
    *(const void**)(p + off) = v;
}

static __forceinline int initVtables(char* p)
{
    setVt(p, 0x00, g_0083e354);
    setVt(p, 0x10, g_0083e344);
    setVt(p, 0x14, g_0083e33c);
    setVt(p, 0x20, g_0083e334);
    setVt(p, 0x24, g_0083e324);
    setVt(p, 0x44, g_0083e314);
    setVt(p, 0x64, g_0083e304);
    setVt(p, 0x84, g_0083e2f4);
    setVt(p, 0xa4, g_0083e2e4);
    setVt(p, 0xc4, g_0083e2d4);
    setVt(p, 0x130, g_0083e2bc);
    return 0;
}

struct JointInstance : ScriptBase {
    int f134;
    int f138;
    int f13c;
    boost::weak_ptr<RBX::PartInstance> parts[2]; // 0x140, 0x148
    JointArg* link;                              // 0x150

    static void* operator new(unsigned int, void* p) { return p; }

    __forceinline JointInstance(JointArg* arg)
        : f134(-1), f138(-1), f13c(initVtables((char*)this)), link(arg)
    {
        fn_006454a0((void*)arg, 0, (int)&parts[0]);

        RBX::PartInstance* p0 = RBX::PartInstance::fromPrimitive(arg->prim0);
        RBX::PartInstance* p1 = RBX::PartInstance::fromPrimitive(arg->prim1);

        parts[0] = RBX::shared_from<RBX::PartInstance>(p0);
        parts[1] = RBX::shared_from<RBX::PartInstance>(p1);
    }
};

extern "C" JointInstance* __fastcall fn_005e3870(JointInstance* self, int unusedEdx, JointArg* arg)
{
    return new (self) JointInstance(arg);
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

#include <new>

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

#include <stdlib.h>

// INFERRED: Creatable<Instance>::create-style helper returning a shared_ptr by hidden pointer (cdecl).
// 0x5e1a40: RBX::Lighting::Lighting()
extern "C" void* __fastcall fn_005e1a40(void* self, int unusedEdx);
// 0x4ad470: boost::shared_ptr<...>::shared_ptr(p, Creatable<Instance>::Deleter)
extern "C" void* __fastcall fn_004ad470(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_004adb60(void* ret)
{
    int deleter = 0; // INFERRED: one-byte Deleter flag, zero-initialised
    void* mem = malloc(0x2e0);
    void* obj = 0;
    if (mem)
        obj = fn_005e1a40(mem, 0);
    fn_004ad470(ret, 0, obj, deleter);
    return ret;
}

// INFERRED: no headers were shown, so the types below are minimal local stand-ins.
// The vtable stores in the disassembly (0x83dbe4 and the rest) are compiler-generated
// from the real Instance layout. A single call to Instance::Instance() plus those stores
// is what this constructor body reproduces.

namespace RBX {

class Script;
extern char* sScript;

// INFERRED: stand-in for the real RBX::Instance; the real one has several vtable subobjects.
class Instance {
public:
    Instance();
    virtual ~Instance() {}
};

template<class T, class Base, char** Name>
class FactoryProduct : public Base {
protected:
    FactoryProduct() : Base() {}
};

} // namespace RBX

// Force emission of the constructor for this instantiation.
template RBX::FactoryProduct<RBX::Script, RBX::Instance, &RBX::sScript>::FactoryProduct();

#include <string>
#include <sstream>
#include <typeinfo>

// INFERRED: boost::lexical_cast<__int64>(const std::string&) instance, written without boost headers.
struct bad_lexical_cast_local : std::bad_cast {
    bad_lexical_cast_local() : std::bad_cast("bad cast") {}
};

extern "C" void fn_00501890(const bad_lexical_cast_local& e);

extern "C" __int64 fn_005e0020(const std::string& s)
{
    std::stringstream ss;
    ss.unsetf(std::ios_base::skipws);
    ss.precision(19);

    __int64 value;
    if (!(ss << s).fail() && !(ss >> value).fail() && ss.get() == EOF)
        return value;

    fn_00501890(bad_lexical_cast_local());
    return 0;
}

// INFERRED: no class header is available, so the object is modelled as a
// struct with a first base of 0x14 bytes, a SignalSource sub-object at 0x14,
// and four floats at 0x254..0x260.
struct BaseA {
    int pad[5];
};
struct SignalSource {
    int x;
};
struct Self : BaseA, SignalSource {
    char pad1[0x254 - 0x18];
    float v0;
    float v1;
    float v2;
    float v3;
};

// INFERRED: unknown globals (a PropertyDescriptor and a SignalDescriptor), declared by address.
extern "C" char g_0097aa58[];
extern "C" char g_0097a88c[];

// INFERRED: callees are __thiscall in the original code; modelled as __fastcall with dummy edx.
extern "C" void __fastcall fn_0040db00(Self* self, int unusedEdx, void* propertyDescriptor);       // Instance::raisePropertyChanged
extern "C" void* __fastcall fn_0056b620(void* sigDesc, int unusedEdx, SignalSource* signalSource); // SignalDescriptor::findSignalInstance
extern "C" void __fastcall fn_005e1f00(void* sig, int unusedEdx, bool* arg, int extra);            // signal1<void,bool>::operator()
extern "C" int fn_004651c0(int a1);
extern "C" void __fastcall fn_00555350(int runService, int unusedEdx);                             // RunService::invalidateRunViews

extern "C" void __fastcall fn_005e2030(Self* self, int unusedEdx, float a, float b, float c, float d)
{
    if (self->v0 != a || self->v1 != b || self->v2 != c || self->v3 != d) {
        self->v0 = a;
        self->v1 = b;
        self->v2 = c;
        self->v3 = d;

        fn_0040db00(self, 0, g_0097aa58);

        SignalSource* src = self;
        void* sig = fn_0056b620(g_0097a88c, 0, src);
        if (sig) {
            // INFERRED: the disassembly passes the address of an uninitialised bool local.
            bool flag;
            fn_005e1f00((char*)sig + 0x10, 0, &flag, 0);
        }

        int rs = fn_004651c0((int)self);
        if (rs)
            fn_00555350(rs, 0);
    }
}
