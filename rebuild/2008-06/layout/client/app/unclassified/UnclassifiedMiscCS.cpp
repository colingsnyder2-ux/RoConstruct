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

// INFERRED: no headers were provided, so the minimal Ogre-style declarations
// needed by this function are declared locally. The virtual slot order is
// taken from the vtable offsets used in the disassembly.

// INFERRED: the disassembly pushes only one argument (0x38) although the
// inferred prototype lists 8 arguments, so it is declared with one argument.
extern "C" void* fn_006a0920(int size);

namespace Ogre {

class HardwareVertexBuffer;

class __declspec(dllimport) HardwareVertexBufferSharedPtr {
public:
    HardwareVertexBufferSharedPtr& operator=(const HardwareVertexBufferSharedPtr& r);
    virtual ~HardwareVertexBufferSharedPtr();
private:
    // INFERRED: 16-byte shared pointer layout (vtable, rep, use count, mutex)
    void* pRep;
    unsigned* pUseCount;
    void* pMutex;
};

class VertexDeclaration {
public:
    virtual ~VertexDeclaration() {}
    virtual const void* addElement(unsigned short source, unsigned offset, int type, int semantic, unsigned short index);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual unsigned getVertexSize(unsigned short source);
};

class VertexBufferBinding {
public:
    virtual ~VertexBufferBinding() {}
    virtual void setBinding(unsigned short index, const HardwareVertexBufferSharedPtr& buf);
};

class __declspec(dllimport) VertexData {
public:
    VertexData();
    VertexDeclaration* vertexDeclaration;
    VertexBufferBinding* vertexBufferBinding;
    unsigned vertexStart;
    unsigned vertexCount;
    char pad[0x38 - 0x10];
};

class __declspec(dllimport) VertexElement {
public:
    static unsigned getTypeSize(int type);
};

class HardwareBufferManagerBase {
public:
    virtual ~HardwareBufferManagerBase() {}
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual HardwareVertexBufferSharedPtr createVertexBuffer(unsigned vertexSize, unsigned numVerts, int usage, bool useShadowBuffer);
};

class __declspec(dllimport) HardwareBufferManager : public HardwareBufferManagerBase {
public:
    static HardwareBufferManager& getSingleton();
};

} // namespace Ogre

struct VertexHolder {
    char pad0[0x10];
    Ogre::VertexData* vertexData;               // +0x10
    int count;                                  // +0x14
    char flag;                                  // +0x18
    char pad1[0x24 - 0x19];
    Ogre::HardwareVertexBufferSharedPtr buffer; // +0x24
};

extern "C" void __fastcall fn_006829a0(VertexHolder* self, int unusedEdx, int numVerts)
{
    void* mem = fn_006a0920(0x38);
    Ogre::VertexData* vd = 0;
    if (mem)
        vd = new (mem) Ogre::VertexData();
    self->vertexData = vd;
    vd->vertexStart = 0;

    Ogre::VertexDeclaration* decl = self->vertexData->vertexDeclaration;
    decl->addElement(0, 0, 2, 1, 0);
    unsigned offset = Ogre::VertexElement::getTypeSize(2);
    decl->addElement(0, offset, 4, 5, 0);
    offset += Ogre::VertexElement::getTypeSize(4);
    decl->addElement(0, offset, 1, 7, 0);

    Ogre::HardwareBufferManager& mgr = Ogre::HardwareBufferManager::getSingleton();
    self->buffer = mgr.createVertexBuffer(decl->getVertexSize(0), numVerts, 0xe, false);

    self->vertexData->vertexBufferBinding->setBinding(0, self->buffer);
    self->flag = 0;
    self->count = 4;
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

#include <limits>

// INFERRED: g3d's G3D::nan() returns a reference to a function-local static.
// Because every call yields the same address, the compiler can run all three
// guard checks first and then load the value once.
static inline const double& g3dNan()
{
    static double n = std::numeric_limits<double>::quiet_NaN();
    return n;
}

// INFERRED: Vector3 layout (three floats) with a float constructor.
struct NanVec3 {
    float x, y, z;
    NanVec3() {}
    NanVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

static NanVec3 g_nanVec;

// Compiler-generated dynamic initializer for the g3d static
// Vector3 nan constant: Vector3(nan(), nan(), nan()).
extern "C" void fn_007f2640()
{
    const double& a = g3dNan();
    const double& b = g3dNan();
    const double& c = g3dNan();
    g_nanVec.x = (float)a;
    g_nanVec.y = (float)b;
    g_nanVec.z = (float)c;
}

// INFERRED: returns address of an unknown global data object (type unknown)
extern "C" char g_00940d7c;

extern "C" void* fn_004d7a70(void)
{
    return &g_00940d7c;
}
