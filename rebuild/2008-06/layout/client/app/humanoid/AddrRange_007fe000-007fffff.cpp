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

// INFERRED: 12-byte pointer-to-member representation (fn, this-adjust, vbtable index)
// passed by value for the getter and the setter.
struct MemFnRep {
    void* fn;
    int adj;
    int vbIndex;
};

// INFERRED: accessor code addresses in the original exe (never called here, only referenced).
extern "C" void fn_005d8b10(void);
extern "C" void fn_005dc600(void);

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      MemFnRep getter, MemFnRep setter, int flag);

namespace RBX {

// INFERRED: property descriptor object constructed in place; layout unknown.
struct PropTorsoDesc {
    char storage[64];
    __forceinline PropTorsoDesc() {
        MemFnRep getter = { (void*)&fn_005d8b10, (int)0xfffffeb4, 0 };
        MemFnRep setter = { (void*)&fn_005dc600, (int)0xfffffeb4, 0 };
        fn_005da4e0(this, (int)0xfffffeb4, "Torso", "Data", getter, setter, 1);
    }
    ~PropTorsoDesc() {}
};

PropTorsoDesc propTorso;

} // namespace RBX
