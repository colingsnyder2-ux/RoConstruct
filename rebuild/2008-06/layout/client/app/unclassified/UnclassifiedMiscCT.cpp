extern "C" void* fn_006a0920(unsigned int size);

struct Local_005fdcf0_Base {};
struct Local_005fdcf0_Obj : virtual public Local_005fdcf0_Base {};

typedef int (Local_005fdcf0_Obj::*Local_005fdcf0_GetFn)() const;
typedef void (Local_005fdcf0_Obj::*Local_005fdcf0_SetFn)(int);

struct Local_005fdcf0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005fdcf0_GetSetImpl : public Local_005fdcf0_GetSet {
    Local_005fdcf0_GetFn get;
    Local_005fdcf0_SetFn set;

    Local_005fdcf0_GetSetImpl(Local_005fdcf0_GetFn g, Local_005fdcf0_SetFn s)
        : Local_005fdcf0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005fdcf0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005fdcf0_Obj*)o)->*set)(v); }
};

struct Local_005fdcf0_AutoPtr {
    Local_005fdcf0_GetSet* _Myptr;
    Local_005fdcf0_AutoPtr* set(Local_005fdcf0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005fdcf0_AutoPtr* fn_005fdcf0(Local_005fdcf0_AutoPtr* __restrict out, Local_005fdcf0_GetFn get, Local_005fdcf0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005fdcf0_GetSetImpl(get, set));
}

// INFERRED: layout and class names guessed from the disassembly.
// The object at +0x108 is a container: +0 iterator-proxy pointer, +0xc first, +0x10 last.
// Elements are 8 bytes (pointer + refcount, shared_ptr style).
// The _invalid_parameter_noinfo calls come from checked-iterator checks (_SECURE_SCL).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct SrcBase { virtual ~SrcBase() {} };
struct DstType : SrcBase {};

struct Elem8 {
    SrcBase* ptr;
    int      rc;
};

struct Range8 {
    Range8* cont;       // +0: iterator-base container pointer
    int     pad[2];
    Elem8*  first;      // +0xc
    Elem8*  last;       // +0x10
};

struct Owner {
    char    pad[0x108];
    Range8* range;
};

extern "C" DstType* __fastcall fn_005fdf00(Owner* self, int unusedEdx)
{
    if (!self->range)
        return 0;

    Range8* r = self->range;
    Elem8*  endPtr = r->last;
    if (r->first > endPtr)
        _invalid_parameter_noinfo();
    Range8* endCont = r->cont;

    r = self->range;
    Elem8* cur = r->first;
    if (cur > r->last)
        _invalid_parameter_noinfo();
    Range8* curCont = r->cont;

    for (;;) {
        if (!curCont || curCont != endCont)
            _invalid_parameter_noinfo();
        if (cur == endPtr)
            return 0;
        if (!curCont)
            _invalid_parameter_noinfo();
        if (!(cur < curCont->last))
            _invalid_parameter_noinfo();
        DstType* d = dynamic_cast<DstType*>(cur->ptr);
        if (d)
            return d;
        if (!curCont)
            _invalid_parameter_noinfo();
        if (!(cur < curCont->last))
            _invalid_parameter_noinfo();
        ++cur;
    }
}

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_00841b18[];
extern "C" void* __cdecl fn_005c3810(void);

struct Local_005fe930_Mfp {
    int a, b, c;
};

struct Local_005fe930_Ref {
    int* _Ref;
    explicit Local_005fe930_Ref(int* p) : _Ref(p) {}
};

struct Local_005fe930_AutoPtr {
    int* _Myptr;
    explicit Local_005fe930_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005fe930_AutoPtr(Local_005fe930_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005fe930_AutoPtr(Local_005fe930_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005fe930_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005fe930_Ref(p);
    }
    ~Local_005fe930_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005fe930_AutoPtr __cdecl fn_005fdd50(Local_005fe930_Mfp getter, Local_005fe930_Mfp setter);

struct Local_005fe930_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005fe930_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005fe930(
    Local_005fe930_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005fe930_Mfp getter, Local_005fe930_Mfp setter,
    int flags)
{
    self->init(fn_005c3810(), name, category, fn_005fdd50(getter, setter), flags);
    *(void**)self = g_00841b18;
    return self;
}

#include <intrin.h>

// INFERRED: minimal local stand-in for boost::shared_ptr<RBX::Instance>
// (px at +0, pn at +4), with inlined atomic refcounting as in the disassembly
// (use count at +4, weak count at +8, vtable slots 1 (dispose) and 2 (destroy)).
struct sp_counted_base_local {
    virtual void dummy0() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
};

struct InstanceSP {
    void* px;
    sp_counted_base_local* pn;

    InstanceSP(const InstanceSP& o) : px(o.px), pn(o.pn) {
        if (pn)
            _InterlockedIncrement(&pn->use_count_);
    }
    ~InstanceSP() {
        if (pn) {
            if (_InterlockedDecrement(&pn->use_count_) == 0) {
                pn->dispose();
                if (_InterlockedDecrement(&pn->weak_count_) == 0)
                    pn->destroy();
            }
        }
    }
};

// INFERRED: guard that releases the by-value shared_ptr parameter (callee-destroyed)
struct InstanceSPParamGuard {
    InstanceSP* p;
    ~InstanceSPParamGuard() { p->~InstanceSP(); }
};

extern "C" int __fastcall fn_005fda30(void* self, int unusedEdx, int a1, InstanceSP a2);

// boost::function void_function_obj_invoker1<bind_t<mf1<void,FlagStand,shared_ptr<Instance>>,...>>::invoke
// INFERRED: the real routine is static invoke(function_buffer&, shared_ptr<Instance>) with
// stack args; the required ABI here exposes no stack params, so the arguments are read
// relative to the return address (buf at +4, shared_ptr at +8).
extern "C" void __fastcall fn_00618cd0(void* self, int unusedEdx)
{
    char* ra = (char*)_AddressOfReturnAddress();
    char* buf = *(char**)(ra + 4);
    InstanceSPParamGuard g;
    g.p = (InstanceSP*)(ra + 8);
    fn_005fda30(buf, 0, *(int*)(buf + 0x10), *g.p);
}

// INFERRED: the layout is guessed. The object at 0x97b7fc has a vtable at +0, and a heap pointer at +0x18 (0x97b814) that the base destructor frees. 0x80b730 is the base-class vtable that the derived destructor stores during teardown.
#include <new>

namespace RBX {
class TextureId {};

namespace Reflection {
class PropDescriptorBase {
public:
    PropDescriptorBase() : owned(0) {}
    virtual ~PropDescriptorBase() { if (owned) operator delete(owned); }
    int pad[5]; // INFERRED: fills the gap between the vtable and the pointer at +0x18
    void* owned;
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    BoundProp() {}
    virtual ~BoundProp() {}
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self {
    char pad[0xa8];
    unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
    if (self->flag != 0) {
        return fn_006a0c68(self);
    }
    return 1;
}
