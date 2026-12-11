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
