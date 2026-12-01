// INFERRED: no class header was available. The target is the compiler-generated
// vector-deleting-destructor adjustor thunk: it subtracts 748 from `this`, then
// jumps to the real Workspace vector deleting destructor. A hand-written function
// cannot have that ABI. Instead, this file rebuilds a class layout that makes the
// compiler emit the thunk itself. The layout is a 748-byte primary base plus a
// second polymorphic base at offset 748. Workspace overrides the virtual destructor.
namespace RBX {

// INFERRED: primary base occupying bytes [0, 748) (vptr + 744 bytes of data)
struct WorkspacePrimaryBase {
    virtual ~WorkspacePrimaryBase() {}
    char pad[744];
};

// INFERRED: secondary polymorphic base at offset 748 (0x2ec)
struct WorkspaceSecondaryBase {
    virtual ~WorkspaceSecondaryBase() {}
    int dummy;
};

class Workspace : public WorkspacePrimaryBase, public WorkspaceSecondaryBase {
public:
    Workspace();
    virtual ~Workspace();
};

Workspace::Workspace()
{
}

Workspace::~Workspace()
{
}

} // namespace RBX

// Forces the vftable (and the adjustor{748} deleting-destructor thunk) to be emitted.
RBX::Workspace* rbx_make_workspace_for_thunk()
{
    return new RBX::Workspace();
}

// INFERRED: no native headers were shown for this function, so every type below is a
// minimal local stand-in. The layouts and vtable slots are taken from the disassembly.

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

namespace G3D {
class ReferenceCountedObject {
public:
    virtual ~ReferenceCountedObject() {}
    volatile long m_refCount;                 // +4
    void ReferenceCountedObject_zeroWeakPointers();
};
}

namespace Ogre {

class Resource;
class Texture {
public:
    // INFERRED: slot 24 (+0x60) and slot 25 (+0x64) are width/height style getters.
    virtual int slot_pad() { return 0; }
};

template <class T>
class SharedPtr {
public:
    virtual ~SharedPtr() {}
    T* pRep;                 // +4
    unsigned int* pUseCount; // +8
};

class TexturePtr : public SharedPtr<Texture> {
public:
    __declspec(dllimport) TexturePtr(const SharedPtr<Resource>& r);
    __declspec(dllimport) virtual ~TexturePtr();
};

class TextureManager {
public:
    __declspec(dllimport) static TextureManager& getSingleton();
};

}

struct SelfObj {
    int pad0;
    int field4;
};

struct RectOut {
    float x0, y0, x1, y1;
};

typedef G3D::ReferenceCountedObject RCO;

// Release a G3D-style intrusive reference (the inlined ReferenceCountedPointer dtor).
static inline void releaseRef(RCO* p)
{
    if (p) {
        if (InterlockedDecrement(&p->m_refCount) == 0) {
            p->ReferenceCountedObject_zeroWeakPointers();
            if (p) {
                delete p;
            }
        }
    }
}

typedef RCO* (__fastcall *GetRefFn)(void* self, int edx, RCO** ret, int arg);
typedef void (__fastcall *GetTexFn)(void* self, int edx, Ogre::SharedPtr<Ogre::Resource>* ret, const void* name);
typedef int  (__fastcall *GetIntFn)(void* self, int edx);

extern "C" RectOut* __fastcall fn_00670210(SelfObj* self, int unusedEdx, RectOut* out, RCO* source)
{
    RCO* tmpRef = 0;
    {
        void** vt = *(void***)source;
        ((GetRefFn)vt[6])(source, 0, &tmpRef, self->field4);
    }
    releaseRef(tmpRef);

    Ogre::TextureManager& mgr = Ogre::TextureManager::getSingleton();
    Ogre::SharedPtr<Ogre::Resource>* resTmp;
    char resBuf[12];
    resTmp = (Ogre::SharedPtr<Ogre::Resource>*)resBuf;
    {
        void** vt = *(void***)&mgr;
        ((GetTexFn)vt[0x4c / 4])(&mgr, 0, resTmp, (const char*)source + 0xc);
    }

    Ogre::TexturePtr tex(*resTmp);
    // temporary SharedPtr<Resource> released here (inlined in the original)

    void** tvt = *(void***)tex.pRep;
    int a = ((GetIntFn)tvt[0x64 / 4])(tex.pRep, 0);
    void** tvt2 = *(void***)tex.pRep;
    int b = ((GetIntFn)tvt2[0x60 / 4])(tex.pRep, 0);

    out->x0 = 0.0f;
    out->y0 = 0.0f;
    out->x1 = (float)(unsigned int)a;
    out->y1 = (float)(unsigned int)b;

    // tex destroyed here
    releaseRef(source);
    return out;
}

#include <string>

struct Fn0Vtable {
    void (__cdecl *manager)(const void* src, void* dst, int op);
};

struct Fn0 {
    Fn0Vtable* vtable;
    int pad;
    char buf[24];
    Fn0() : vtable(0) {}
    Fn0(const Fn0& o) : vtable(0) {
        if (o.vtable) {
            vtable = o.vtable;
            o.vtable->manager(o.buf, buf, 0);
        }
    }
    ~Fn0() {
        if (vtable) {
            if (vtable->manager)
                vtable->manager(buf, buf, 1);
            vtable = 0;
        }
    }
};

struct BoundTask {
    char base[0x40];
    int field40;
};

extern "C" void __fastcall fn_00596340(BoundTask* self, int unusedEdx, Fn0 f, std::string s);

extern "C" BoundTask* __fastcall fn_005964f0(BoundTask* self, int unusedEdx,
                                             Fn0 f, std::string s, int a16)
{
    fn_00596340(self, 0, f, s);
    // INFERRED: the store at +0x40 reads stack arg 8 (E+0x58), the first dword of the string slot, not arg 16.
    self->field40 = *(int*)&s;
    return self;
}

// INFERRED: boost::bind storage objects; layouts guessed from the disassembly offsets only.
struct FnBase { void (*manager)(void*, void*, int); };
struct BoundFn { int a; FnBase* vtable; char pad[0x38]; int tail; };
struct BindStorage { int first; char fn[0x3c]; int last; };

extern "C" int __fastcall fn_00596700(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);
extern "C" void __fastcall fn_005962d0(void* self, int unusedEdx, void* src);
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: hidden struct return in ebp; arg is a std::string by value copied for the bind.
extern "C" BindStorage* __fastcall fn_005968d0(void* self, int unusedEdx, BindStorage* out, std::string name)
{
    std::string copy(name);
    char tmp[0x20];
    int* src = reinterpret_cast<int*>(self);
    int* srcFn = src ? reinterpret_cast<int*>(*src) : 0;
    (void)srcFn; (void)tmp;
    int* r = reinterpret_cast<int*>(fn_00596700(self, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0));
    out->first = 0;
    fn_005962d0(&out->fn, 0, r);
    out->last = r[0x10];
    fn_00596470(self, 0);
    return out;
}

#include <typeinfo>
#include <new>

// INFERRED: this is a boost::function functor manager for a bind_t object
// (0x50 bytes) that holds a function0<void> at offset 8.
struct function_buffer {
    union {
        void* obj_ptr;
        const std::type_info* type;
    };
};

// INFERRED: operator new wrapper; the call site passes a single size argument.
extern "C" int fn_006a0920(int size);
// INFERRED: copy constructor of the bound functor (dest, src).
extern "C" int fn_00596a50(int dest, int src);
// INFERRED: storage2<value<function0<void>>> destructor (thiscall).
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: the original compares against the type_info object at 0x949af8;
// a local functor type stands in for it here.
struct bound_functor_t { char pad[0x50]; };

extern "C" void fn_00596cd0(const function_buffer* in_buffer, function_buffer* out_buffer, int op)
{
    if (op == 0) {
        // clone
        void* src = in_buffer->obj_ptr;
        int mem = fn_006a0920(0x50);
        fn_00596a50(mem, (int)src);
        out_buffer->obj_ptr = (void*)mem;
        return;
    }
    if (op == 1) {
        // destroy
        char* p = (char*)out_buffer->obj_ptr;
        fn_00596470(p + 8, 0);
        ::operator delete(p);
        out_buffer->obj_ptr = 0;
        return;
    }
    // check type
    if (*out_buffer->type == typeid(bound_functor_t)) {
        out_buffer->obj_ptr = in_buffer->obj_ptr;
    } else {
        out_buffer->obj_ptr = 0;
    }
}

// INFERRED: partial draft. The disassembly was truncated after 0x4dfacd, so the tail is not recovered.
// INFERRED: all callees are declared as fn_ externs, because no native headers were provided.
#include <stdlib.h>
#include <math.h>

struct V3 { float x, y, z; };
struct V2 { float x, y; };
struct UIntArray { char pad[0xc]; };
struct MeshHolder { UIntArray* arr; };

extern "C" V3* __cdecl fn_005ec1c0(V3* out, const V3* in);
extern "C" unsigned __cdecl fn_00548000(const V3* pos, const V3* normal, const V2* uv, bool flag);
extern "C" V2* __fastcall fn_005185d0(void* rect, int unusedEdx, V2* out);
extern "C" void __fastcall fn_004dc6a0(void* arr, int unusedEdx, const unsigned* a,
                                       const unsigned* b, const unsigned* c, const unsigned* d);

static float g_lastA, g_lastB, g_lastC, g_lastD;
static bool g_haveRand;

extern "C" void fn_004def80(const V3* size, float extent, unsigned flags, float offset,
                            MeshHolder** mesh, unsigned* outIndices)
{
    unsigned face = (flags >> 3) & 7;
    V3 obj;
    fn_005ec1c0(&obj, size);

    float ax = fabsf(obj.x), ay = fabsf(obj.y), az = fabsf(obj.z);
    float hx = extent - az, hy = extent - ay, hz = extent - ax;
    (void)hx; (void)hy; (void)hz; (void)face;

    float r0 = (float)rand();
    float r1 = (float)rand();
    g_lastA = r0; g_lastB = r1;
    g_lastC = r0; g_lastD = r1;

    // INFERRED: quad emit path (face 0), remaining face/ring path unrecovered.
    V3 p[4], n = { 0, 0, 1 };
    V2 uv = { 0, 0 };
    V3 t;
    unsigned idx[4];
    for (int i = 0; i < 4; ++i) {
        fn_005ec1c0(&t, &p[i]);
        idx[i] = fn_00548000(&t, &n, &uv, true);
    }
    fn_004dc6a0((char*)(*mesh) + 0xc, 0, &idx[0], &idx[1], &idx[2], &idx[3]);
    outIndices[0] = idx[0];
    outIndices[1] = idx[1];
    outIndices[2] = idx[2];
    outIndices[3] = idx[3];
}
