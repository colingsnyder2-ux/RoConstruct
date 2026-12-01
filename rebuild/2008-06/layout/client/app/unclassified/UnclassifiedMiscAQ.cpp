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

extern "C" char g_0080ad94[];   // INFERRED: unnamed global at 0x0080ad94 in the original
extern "C" char g_0080f0d0[];   // INFERRED: unnamed global at 0x0080f0d0 in the original
extern "C" char g_008135d0[];   // INFERRED: unnamed global at 0x008135d0 in the original
extern "C" char g_0081cbd8[];   // INFERRED: unnamed global at 0x0081cbd8 in the original
extern "C" char g_00844994[];   // INFERRED: unnamed global at 0x00844994 in the original
extern "C" char g_00853cc0[];   // INFERRED: unnamed global at 0x00853cc0 in the original
extern "C" char g_00853cc4[];   // INFERRED: unnamed global at 0x00853cc4 in the original
extern "C" char g_00853cc8[];   // INFERRED: unnamed global at 0x00853cc8 in the original
extern "C" char g_00853ccc[];   // INFERRED: unnamed global at 0x00853ccc in the original
extern "C" char g_00853cd0[];   // INFERRED: unnamed global at 0x00853cd0 in the original
extern "C" char g_00853cd4[];   // INFERRED: unnamed global at 0x00853cd4 in the original
extern "C" char g_00853cd8[];   // INFERRED: unnamed global at 0x00853cd8 in the original
extern "C" char g_00853cdc[];   // INFERRED: unnamed global at 0x00853cdc in the original
extern "C" char g_00853ce0[];   // INFERRED: unnamed global at 0x00853ce0 in the original
extern "C" char g_00853ce4[];   // INFERRED: unnamed global at 0x00853ce4 in the original
extern "C" char g_00853ce8[];   // INFERRED: unnamed global at 0x00853ce8 in the original
extern "C" char g_00853cec[];   // INFERRED: unnamed global at 0x00853cec in the original
extern "C" char g_00853cf0[];   // INFERRED: unnamed global at 0x00853cf0 in the original
extern "C" char g_00853cf4[];   // INFERRED: unnamed global at 0x00853cf4 in the original
extern "C" char g_00853cf8[];   // INFERRED: unnamed global at 0x00853cf8 in the original
extern "C" char g_00853cfc[];   // INFERRED: unnamed global at 0x00853cfc in the original
extern "C" char g_00853d00[];   // INFERRED: unnamed global at 0x00853d00 in the original
extern "C" char g_00853d04[];   // INFERRED: unnamed global at 0x00853d04 in the original
extern "C" char g_00853d0c[];   // INFERRED: unnamed global at 0x00853d0c in the original
extern "C" char g_00853d10[];   // INFERRED: unnamed global at 0x00853d10 in the original
extern "C" char g_00853d14[];   // INFERRED: unnamed global at 0x00853d14 in the original
extern "C" char g_00853d18[];   // INFERRED: unnamed global at 0x00853d18 in the original
extern "C" char g_00853d1c[];   // INFERRED: unnamed global at 0x00853d1c in the original
extern "C" char g_00853d20[];   // INFERRED: unnamed global at 0x00853d20 in the original
extern "C" char g_00853d24[];   // INFERRED: unnamed global at 0x00853d24 in the original
extern "C" char g_00853d28[];   // INFERRED: unnamed global at 0x00853d28 in the original
extern "C" char g_00853d2c[];   // INFERRED: unnamed global at 0x00853d2c in the original
extern "C" char g_00853d30[];   // INFERRED: unnamed global at 0x00853d30 in the original
extern "C" char g_00853d34[];   // INFERRED: unnamed global at 0x00853d34 in the original
extern "C" char g_00853d3c[];   // INFERRED: unnamed global at 0x00853d3c in the original
extern "C" char g_00853d40[];   // INFERRED: unnamed global at 0x00853d40 in the original
extern "C" char g_00853d44[];   // INFERRED: unnamed global at 0x00853d44 in the original
extern "C" char g_00853d48[];   // INFERRED: unnamed global at 0x00853d48 in the original
extern "C" char g_00853d50[];   // INFERRED: unnamed global at 0x00853d50 in the original
extern "C" char g_00853d54[];   // INFERRED: unnamed global at 0x00853d54 in the original

extern "C" int fn_006cf860(int a1, int a2, int a3);

// INFERRED: global flag at ((int)&g_0097e174) guards one-time initialization
extern "C" int g_0097e174;

extern "C" void fn_006d0740(void)
{
    if (*(int*)((int)&g_0097e174) != 0)
        return;

    fn_006cf860(((int)&g_00853d50), ((int)&g_00853d54), 0);
    fn_006cf860(((int)&g_00853d44), ((int)&g_00853d48), 0);
    fn_006cf860(((int)&g_00853d3c), ((int)&g_00853d40), 0);
    fn_006cf860(((int)&g_00853d30), ((int)&g_00853d34), 0);
    fn_006cf860(((int)&g_008135d0), ((int)&g_00853d2c), 0);
    fn_006cf860(((int)&g_00853d24), ((int)&g_00853d28), 0);
    fn_006cf860(((int)&g_00853d1c), ((int)&g_00853d20), 0);
    fn_006cf860(((int)&g_00853d18), ((int)&g_0080ad94), 0);
    fn_006cf860(((int)&g_00853d10), ((int)&g_00853d14), 0);
    fn_006cf860(((int)&g_00853d0c), ((int)&g_0080f0d0), 0);
    fn_006cf860(((int)&g_00853d00), ((int)&g_00853d04), 0);
    fn_006cf860(((int)&g_00853cf8), ((int)&g_00853cfc), 1);
    fn_006cf860(((int)&g_00853cf0), ((int)&g_00853cf4), 1);
    fn_006cf860(((int)&g_00853ce8), ((int)&g_00853cec), 1);
    fn_006cf860(((int)&g_00853ce0), ((int)&g_00853ce4), 1);
    fn_006cf860(((int)&g_00853cd8), ((int)&g_00853cdc), 1);
    fn_006cf860(((int)&g_00853cd4), ((int)&g_0081cbd8), 1);
    fn_006cf860(((int)&g_00853ccc), ((int)&g_00853cd0), 1);
    fn_006cf860(((int)&g_00853cc4), ((int)&g_00853cc8), 1);
    fn_006cf860(((int)&g_00844994), ((int)&g_00853cc0), 1);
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
