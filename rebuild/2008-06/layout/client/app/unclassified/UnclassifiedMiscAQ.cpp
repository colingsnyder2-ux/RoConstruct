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

// INFERRED: the disassembly's callee comment names SignalDesc<RunService, void(float)>'s
// constructor, but the target's own symbol is SignalDesc<Humanoid, void(float)>, so I declare it by hand here.
// INFERRED: the object is at 0x97a504 and the constructor and atexit helper are at the addresses shown.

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
    static Reflection::SignalDesc<Humanoid, void(float)> event_Running;
};
Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Running("Running", "speed");
}

// INFERRED: layout modeled locally; the real classes live in Reflection headers.
namespace RBX {
class TextureId {};
namespace Reflection {
struct DescriptorBase {
    int a;
    int b;
    int c;
    int d;
    int e;
    DescriptorBase() : a(0), b(0), c(0), d(0), e(0) {}
    virtual ~DescriptorBase() {}
};

template<class T, int N>
struct BoundProp : DescriptorBase {
    char* owned;
    BoundProp() : owned(0) {}
    ~BoundProp() { delete owned; }
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

extern "C" void* fn_006a0920(unsigned int size);

struct Local_005d8170_Base {};
struct Local_005d8170_Obj : virtual public Local_005d8170_Base {};

typedef int (Local_005d8170_Obj::*Local_005d8170_GetFn)() const;
typedef void (Local_005d8170_Obj::*Local_005d8170_SetFn)(int);

struct Local_005d8170_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005d8170_GetSetImpl : public Local_005d8170_GetSet {
    Local_005d8170_GetFn get;
    Local_005d8170_SetFn set;

    Local_005d8170_GetSetImpl(Local_005d8170_GetFn g, Local_005d8170_SetFn s)
        : Local_005d8170_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005d8170_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005d8170_Obj*)o)->*set)(v); }
};

struct Local_005d8170_AutoPtr {
    Local_005d8170_GetSet* _Myptr;
    Local_005d8170_AutoPtr* set(Local_005d8170_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005d8170_AutoPtr* fn_005d8170(Local_005d8170_AutoPtr* __restrict out, Local_005d8170_GetFn get, Local_005d8170_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005d8170_GetSetImpl(get, set));
}

extern "C" char g_00802890[];
extern "C" char g_00936908[];
extern "C" char g_009534e0[];
// INFERRED: target is a member of an unnamed class; layout taken from disassembly and analog.
extern "C" void* __cdecl __RTDynamicCast(
    void*, long, void*, void*, int);

struct Local_005d8690_Container {
    unsigned char padding[16];
    void** finish;
};

struct Local_005d8690_Proxy {
    Local_005d8690_Container* container;
};

struct Local_005d8690_Iterator {
    Local_005d8690_Proxy* proxy;
    void** position;
};

struct Local_005d8690_Self {
    unsigned char padding0[0x1ec];
    Local_005d8690_Proxy* proxy;
    unsigned char padding1[8];
    void** first;
    void** last;
};

extern "C" void* __fastcall fn_005d8690(Local_005d8690_Self* self, int unusedEdx)
{
    void (__cdecl *invalid)() =
        *reinterpret_cast<void (__cdecl **)()>(g_00802890);

    Local_005d8690_Iterator finish;
    finish.position = self->last;
    if (self->first > finish.position)
        invalid();

    void** current = self->first;
    finish.proxy = self->proxy;
    if (current > self->last)
        invalid();

    Local_005d8690_Proxy* currentProxy = self->proxy;
    for (;;) {
        if (!currentProxy || currentProxy != finish.proxy)
            invalid();

        if (current == finish.position)
            return 0;

        if (!currentProxy)
            invalid();

        Local_005d8690_Container* container =
            currentProxy ? currentProxy->container : 0;
        if (current >= container->finish)
            invalid();

        void* result = __RTDynamicCast(
            *current, 0,
            reinterpret_cast<void*>(g_00936908),
            reinterpret_cast<void*>(g_009534e0), 0);

        if (result)
            return result;

        if (!currentProxy)
            invalid();

        container = currentProxy ? currentProxy->container : 0;
        if (current >= container->finish)
            invalid();

        ++current;
    }
}
