#include <stdlib.h>

// INFERRED: the two 12-byte by-value structs are {function ptr, this-adjust (-332), 0} member-function-pointer-like records.
struct FnPtrRec {
    int fn;
    int adj;
    int zero;
};

// Callee takes 9 stack dwords: name, category, two 12-byte records, and a trailing int.
extern "C" int __fastcall fn_005da8b0(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      FnPtrRec first, FnPtrRec second, int flags);

// INFERRED: the two function targets stored in the records (unknown functions).
extern "C" void fn_005d7530(void);
extern "C" void fn_005dc2b0(void);

extern "C" void fn_007ff320(void);

// INFERRED: global object at 0x97a3ec constructed during static initialization.
extern "C" char g_0097a3ec[];

extern "C" void fn_007f6630(void)
{
    FnPtrRec getter = { (int)&fn_005dc2b0, -332, 0 };
    FnPtrRec setter = { (int)&fn_005d7530, -332, 0 };
    // INFERRED: dummy edx value chosen to equal the value already in edx (original is __thiscall, edx untouched)
    fn_005da8b0(g_0097a3ec, -332, "Sit", "Control", setter, getter, 4);
    atexit(fn_007ff320);
}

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

#include <new>

namespace RBX {
class RunService;
namespace Reflection {
template<class C, class S>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    char pad[64]; // INFERRED: size unknown
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> StrafingDesc;

// INFERRED: global signal descriptor at 0x97a348
extern StrafingDesc g_0097a348;

// INFERRED: atexit destructor thunk for g_0097a348 at 0x7ff500
extern "C" void __cdecl fn_007ff500(void);

extern "C" void __cdecl fn_007f6910(void)
{
    new (&g_0097a348) StrafingDesc("Strafing", "active");
    atexit(fn_007ff500);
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
