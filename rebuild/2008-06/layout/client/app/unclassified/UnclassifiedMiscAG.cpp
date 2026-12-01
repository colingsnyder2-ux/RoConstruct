#include "CRobloxView.h"

extern "C" void __fastcall fn_006a107c(CRobloxWnd* self, int unusedEdx);

// INFERRED: protected members exposed through a derived accessor so the free function can call them
struct CRobloxWndAccess : CRobloxWnd {
    using CRobloxWnd::sub_0045beb0;
    using CRobloxWnd::shutdownGraphics;
};

// INFERRED: objects at +0xb4/+0xb8 have a virtual deleting destructor (vtable slot 0, push 1)
struct Fn45fd80Owned {
    virtual ~Fn45fd80Owned() {}
};

extern "C" void __fastcall fn_0045fd80(CRobloxWnd* self, int unusedEdx)
{
    char* p = (char*)self;
    CRobloxWndAccess* acc = static_cast<CRobloxWndAccess*>(self);
    acc->sub_0045beb0();
    self->setDataModel(0);
    if (*(int*)(p + 0x5c) == 2) {
        acc->shutdownGraphics();
        fn_006a107c(self, 0);
        return;
    }
    if (*(int*)(p + 0xb8) != 0) {
        Fn45fd80Owned* a = *(Fn45fd80Owned**)(p + 0xb4);
        if (a)
            delete a;
        *(int*)(p + 0xb4) = 0;
        Fn45fd80Owned* b = *(Fn45fd80Owned**)(p + 0xb8);
        if (b)
            delete b;
    }
    fn_006a107c(self, 0);
}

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
