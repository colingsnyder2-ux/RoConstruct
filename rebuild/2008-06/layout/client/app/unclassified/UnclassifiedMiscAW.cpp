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

extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: minimal local boost::shared_ptr layout; real headers not shown.
struct CountBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
    void weak_release() {
        if (_InterlockedDecrement(&weak_count_) == 0)
            destroy();
    }
    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
};

struct SharedCount {
    CountBase* pi;
    SharedCount() : pi(0) {}
    ~SharedCount() {
        if (pi)
            pi->release();
    }
};

struct SharedPartPtr {
    void* px;
    SharedCount pn;
};

struct PartInstance;
struct PartHolder {
    char pad0[0x1a0];
    void* part;
    SharedCount partCount;
};
struct PartArg {
    char pad0[0x148];
    PartInstance* part;
};

// INFERRED: callees may throw, so the temp gets an EH frame (extern "C" is nothrow under /EHsc otherwise).
extern "C" SharedPartPtr* fn_00618a40(SharedPartPtr* ret, PartInstance* p) throw(...);
extern "C" SharedCount* __fastcall fn_004025b0(SharedCount* self, int unusedEdx, SharedCount* other) throw(...);

extern "C" void __fastcall fn_005fbff0(PartHolder* self, int unusedEdx, PartArg* arg)
{
    SharedPartPtr tmp;
    SharedPartPtr* r = fn_00618a40(&tmp, arg->part);
    self->part = r->px;
    fn_004025b0(&self->partCount, 0, &r->pn);
}
