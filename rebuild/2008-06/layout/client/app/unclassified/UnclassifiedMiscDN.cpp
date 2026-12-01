// INFERRED: the two 12-byte by-value arguments are member-function-pointer-like
// descriptors (code pointer, adjustor, 0). Their real types are unknown.
struct FnDesc {
    void* fn;
    int   adj;
    int   zero;
};

extern "C" int __fastcall fn_005da980(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      FnDesc a, FnDesc b, int flags);

// INFERRED: the code addresses stored in the descriptors (unknown accessor thunks)
extern "C" void fn_005dbf10(void);
extern "C" void fn_005d74c0(void);

namespace RBX {

// INFERRED: property descriptor type; its constructor is the callee fn_005da980.
// The compiler-generated `dynamic initializer for 'propMaxHealth'' is the target.
struct PropMaxHealthT {
    char storage[64];
    PropMaxHealthT()
    {
        FnDesc getter = { (void*)&fn_005dbf10, (int)0xfffffeb4, 0 };
        FnDesc setter = { (void*)&fn_005d74c0, (int)0xfffffeb4, 0 };
        fn_005da980(this, 0, "MaxHealth", "Game", setter, getter, 5);
    }
    // INFERRED: non-trivial destructor defined elsewhere; the compiler-generated
    // atexit stub (0x7ff360) calls it.
    ~PropMaxHealthT();
};

PropMaxHealthT propMaxHealth;

}

// INFERRED: minimal local declarations; the real headers are not shown, so the types are reproduced here.
#include <stdlib.h>

namespace RBX {
class Humanoid;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}
class Humanoid {
public:
    static Reflection::SignalDesc<Humanoid, void(float)> event_Climbing;
};
}

// INFERRED: the original constructor is SignalDesc<RunService,...>; the matching address 0x5dac60 is shared.
// The definition below constructs the static with the two string arguments.
RBX::Reflection::SignalDesc<RBX::Humanoid, void(float)> RBX::Humanoid::event_Climbing("Climbing", "speed");

#include <new>

// INFERRED: minimal stand-ins for the RBX types so the real mangled symbol is produced.
namespace RBX {
    class TextureId {};
    namespace Reflection {
        struct PropBase {
            virtual ~PropBase() {}
        };
        // INFERRED: owning member destroyed after the BoundProp body, before the base vptr reset
        struct Owned {
            void* p;
            ~Owned() {
                if (p)
                    ::operator delete(p);
            }
        };
        template<class T, int N>
        class BoundProp : public PropBase {
        public:
            int pad[5];
            Owned owned;
        };
    }
    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };
    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_005d81d0_Base {};
struct Local_005d81d0_Obj : virtual public Local_005d81d0_Base {};

typedef int (Local_005d81d0_Obj::*Local_005d81d0_GetFn)() const;
typedef void (Local_005d81d0_Obj::*Local_005d81d0_SetFn)(int);

struct Local_005d81d0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005d81d0_GetSetImpl : public Local_005d81d0_GetSet {
    Local_005d81d0_GetFn get;
    Local_005d81d0_SetFn set;

    Local_005d81d0_GetSetImpl(Local_005d81d0_GetFn g, Local_005d81d0_SetFn s)
        : Local_005d81d0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005d81d0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005d81d0_Obj*)o)->*set)(v); }
};

struct Local_005d81d0_AutoPtr {
    Local_005d81d0_GetSet* _Myptr;
    Local_005d81d0_AutoPtr* set(Local_005d81d0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005d81d0_AutoPtr* fn_005d81d0(Local_005d81d0_AutoPtr* __restrict out, Local_005d81d0_GetFn get, Local_005d81d0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005d81d0_GetSetImpl(get, set));
}

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083d654[];
extern "C" void* __cdecl fn_005c0860(void);

struct Local_005da7e0_Mfp {
    int a, b, c;
};

struct Local_005da7e0_Ref {
    int* _Ref;
    explicit Local_005da7e0_Ref(int* p) : _Ref(p) {}
};

struct Local_005da7e0_AutoPtr {
    int* _Myptr;
    explicit Local_005da7e0_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005da7e0_AutoPtr(Local_005da7e0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005da7e0_AutoPtr(Local_005da7e0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005da7e0_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005da7e0_Ref(p);
    }
    ~Local_005da7e0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005da7e0_AutoPtr __cdecl fn_005d8230(Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter);

struct Local_005da7e0_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005da7e0_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005da7e0(
    Local_005da7e0_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter,
    int flags)
{
    self->init(fn_005c0860(), name, category, fn_005d8230(getter, setter), flags);
    *(void**)self = g_0083d654;
    return self;
}
