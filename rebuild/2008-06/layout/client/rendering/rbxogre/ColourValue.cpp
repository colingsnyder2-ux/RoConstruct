// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: Ogre headers not locatable by include path; minimal dllimport declarations
// give the same import symbol ?setBackgroundColour@Viewport@Ogre@@QAEXABVColourValue@2@@Z.
#include <G3D/ReferenceCountedObject.h>
#include <string>
#include <stdlib.h>
namespace Ogre {
class ColourValue {
public:
    float r, g, b, a;
    ColourValue(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
};
class __declspec(dllimport) Viewport {
public:
    void setBackgroundColour(const ColourValue& colour);
};
}

// INFERRED: arg types are opaque; only the offsets used by the disassembly are modelled.
struct FnColorSrc { char pad[0xc]; float r, g, b; };
struct FnViewTarget { char pad[0x10]; Ogre::Viewport* viewport; };
struct FnSelf { char pad[0xb8]; char enabled; };

extern "C" int __fastcall fn_0067f230(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0067f550(void* self, int unusedEdx, int a1, int a2);

extern "C" void __fastcall fn_0067f7f0(FnSelf* self, int unusedEdx, FnViewTarget* target, FnColorSrc* src)
{
    Ogre::ColourValue c(src->r, src->g, src->b, 1.0f);
    target->viewport->setBackgroundColour(c);
    if (self->enabled) {
        fn_0067f230(self, 0, (int)target, (int)src);
        fn_0067f550(self, 0, (int)target, (int)src);
    }
}

namespace Ogre {
class Vector3 {
public:
    float x, y, z;
};

class Camera {
public:
    __declspec(dllimport) const Vector3& getDerivedPosition() const;
};

class RenderQueueGroup {
public:
    char pad[0x28];
    bool mShadowsEnabled;
};

class RenderQueue {
public:
    __declspec(dllimport) RenderQueueGroup* getQueueGroup(unsigned char group);
};
}

// INFERRED: polymorphic bases used only so dynamic_cast emits RTDynamicCast.
class NodeBase {
public:
    virtual ~NodeBase() {}
};
class RenderableObj : public NodeBase {
public:
};

// INFERRED: std::list node of a hash_map<string, Node*> (next, prev, key[0x1c], value)
struct ChildListNode {
    ChildListNode* next;
    ChildListNode* prev;
    char key[0x1c];
    NodeBase* value;
};

// INFERRED: checked iterator pair returned by the child-iterator virtual.
struct ChildIterRange {
    void* proxyBegin;
    ChildListNode* cur;
    void* proxyEnd;
    ChildListNode* end;
};

struct CamAttachObj {
    char pad0[0x34];
    void* obj34;
    void* obj38;
    void* obj3c;
    void* obj40;
    void* obj44;
    void* obj48;
    char pad4c[0x84 - 0x4c];
    bool flag84;
    bool flag85;
    char pad86[0xbc - 0x86];
    Ogre::Vector3 off40;
    Ogre::Vector3 off44;
};

typedef void (__thiscall *PFn1)(void*, void*);
typedef void (__thiscall *PFnI)(void*, int);

static inline void* vslot(void* obj, int off)
{
    return *(void**)(*(char**)obj + off);
}

extern "C" void __fastcall fn_0067f850(CamAttachObj* self, int unusedEdx,
                                       Ogre::Camera* cam, Ogre::RenderQueue* queue, int arg3)
{
    const Ogre::Vector3& p = cam->getDerivedPosition();
    Ogre::Vector3 pos = p;

    Ogre::Vector3 v44;
    v44.x = pos.x + self->off44.x;
    v44.y = pos.y + self->off44.y;
    v44.z = pos.z + self->off44.z;
    ((PFn1)vslot(self->obj44, 0x6c))(self->obj44, &v44);

    Ogre::Vector3 v40;
    v40.x = self->off40.x + pos.x;
    v40.y = self->off40.y + pos.y;
    v40.z = self->off40.z + pos.z;
    ((PFn1)vslot(self->obj40, 0x6c))(self->obj40, &v40);

    ((PFn1)vslot(self->obj48, 0x6c))(self->obj48, &pos);

    queue->getQueueGroup(0xa)->mShadowsEnabled = false;
    queue->getQueueGroup(0x14)->mShadowsEnabled = false;

    ((PFnI)vslot(self->obj38, 0x98))(self->obj38, 0xa);
    ((PFn1)vslot(self->obj38, 0x60))(self->obj38, cam);
    ((PFn1)vslot(self->obj38, 0x70))(self->obj38, queue);

    ((PFnI)vslot(self->obj34, 0x98))(self->obj34, 0x14);
    ((PFn1)vslot(self->obj34, 0x60))(self->obj34, cam);
    ((PFn1)vslot(self->obj34, 0x70))(self->obj34, queue);

    if (self->flag84) {
        ((PFnI)vslot(self->obj3c, 0x98))(self->obj3c, 0x14);
        ((PFn1)vslot(self->obj3c, 0x60))(self->obj3c, cam);
        ((PFn1)vslot(self->obj3c, 0x70))(self->obj3c, queue);
    }

    if (self->flag85) {
        void* node = self->obj48;
        ChildIterRange it;
        ((PFn1)vslot(node, 0x168))(node, &it);
        while (it.cur != it.end) {
            NodeBase* child = it.cur->value;
            it.cur = it.cur->next;
            // INFERRED: child is dynamically cast to a movable-object type
            RenderableObj* r = dynamic_cast<RenderableObj*>(child);
            ((PFnI)vslot(r, 0x98))(r, 0xa);
            ((PFn1)vslot(r, 0x60))(r, cam);
            ((PFn1)vslot(r, 0x70))(r, queue);
        }
    }
}

// INFERRED: this is std::vector<Ogre::Vector3>::resize(size_type, Vector3) (checked-iterator layout).
// The three trailing stack dwords are a by-value 12-byte Vector3.
struct Vector3Local {
    float x, y, z;
};

struct Vec3Iter {
    void* cont;
    Vector3Local* ptr;
};

struct Vec3Vector {
    void* cont;              // +0x00 (checked iterator container / proxy)
    int pad[2];              // +0x04, +0x08
    Vector3Local* first;     // +0x0c
    Vector3Local* last;      // +0x10
    Vector3Local* end;       // +0x14
};

extern "C" int __fastcall fn_0067fa80(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" void __fastcall fn_004ddbc0(void* self, int unusedEdx, void* cont, Vector3Local* where,
                                        unsigned count, const Vector3Local* val);

extern "C" void __fastcall fn_0067fc70(Vec3Vector* self, int unusedEdx, unsigned newSize, Vector3Local val)
{
    unsigned size = (unsigned)(self->last - self->first);
    if (newSize > size) {
        fn_004ddbc0(self, 0, self->cont, self->last, newSize - size, &val);
    } else if (newSize < size) {
        Vec3Iter first;
        first.cont = self->cont;
        first.ptr = self->first + newSize;
        int ret[2];
        fn_0067fa80(self, 0, (int)&ret, (int)first.cont, (int)first.ptr, (int)self->cont, (int)self->last);
    }
}

// INFERRED: partial draft. The disassembly is truncated at 0x68065b, so this covers
// only the constructor prologue and the first part of the body. It is unverified.
// INFERRED: the Ogre headers are not on the include path (OgreTexture.h failed to
// open). The Ogre pointer types are therefore local 12-byte opaque stand-ins.
// INFERRED: the target looks like a sky-object constructor (vtable 0x84e56c).

// INFERRED: Ogre::TexturePtr and Ogre::MaterialPtr are 12 bytes each (stride 0xc in the binary).
struct OgrePtr12 { void* vtbl; void* pRep; int* pUseCount; };

struct SkyList { void* head; int a, b, c; }; // INFERRED: 0x14-byte list header at +0x88 and +0xa0

struct SkyObj {
    void* vtbl;                 // +0x00
    OgrePtr12 tex0;             // +0x04, sun.jpg
    OgrePtr12 tex1;             // +0x10, moon.jpg
    OgrePtr12 tex2;             // +0x1c
    OgrePtr12 tex3;             // +0x28, sun-rays.jpg
    char pad0[0x54 - 0x34];
    OgrePtr12 matl0;            // +0x54 sunMatl
    OgrePtr12 matl1;            // +0x60 sunRaysMatl
    OgrePtr12 matl2;            // +0x6c moonMatl
    OgrePtr12 matl3;            // +0x78
    bool flag84;                // +0x84
    char pad1[3];
    SkyList listA;              // +0x88
    SkyList listB;              // +0xa0
    bool flagB8;                // +0xb8
};

extern "C" SkyObj* __fastcall fn_0067fd60(SkyObj* self, int unusedEdx, int ctx, bool flag, void* sm)
{
    // INFERRED: the three stack args are (ctx, flag, scene manager); their types are guesses.
    // The Ogre pointer ctors (TexturePtr/MaterialPtr default ctors) are not callable without headers.
    self->flag84 = false;

    SkyList* l = &self->listA;
    void* n = (void*)::operator new(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    l = &self->listB;
    n = (void*)::operator new(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    self->flagB8 = flag;
    // INFERRED: the remainder (moon.jpg/sun.jpg/sun-rays.jpg loads, the sunMatl/sunRaysMatl/
    // moonMatl materials, the billboard sets and the skyNode/sunNode scene nodes) is unrecovered.
    return self;
}

// INFERRED: no native headers available for these classes; the types below are local stand-ins and the callees use the fn_ convention.
struct V3 { float x, y, z; };
struct V2 { float x, y; };

struct RC {
    void** vtbl;
    long refs;
};

extern "C" {
    __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
    __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
    extern char vtbl_00827184[];
    void __fastcall fn_00548570(void* self, int unusedEdx);
    void __fastcall fn_004dd2e0(void* self, int unusedEdx, int prim);
    void __fastcall fn_004dcbb0(void* arr, int unusedEdx, RC** p);
    void __fastcall fn_004fd430(void* self, int unusedEdx, RC** level, V3 size, int a, int b);
    V3* fn_005ec9d0(V3* out, const V3* in, int face, RC** level);
    const V2* __fastcall fn_005185d0(const V3* self, int unusedEdx);
    void __fastcall fn_00500ca0(void* builder, int unusedEdx, int face, int purpose);
}
extern "C" const float g_const_0081c434;

static void release(RC* p)
{
    if (p && InterlockedDecrement(&p->refs) == 0) {
        ((G3D::ReferenceCountedObject*)p)->ReferenceCountedObject_zeroWeakPointers();
        if (p)
            ((void* (__thiscall*)(RC*, int))p->vtbl[0])(p, 1);
    }
}

extern "C" void* __fastcall fn_004fd960(char* self, int unusedEdx, const V3* size, int face, const V2* scale)
{
    fn_00548570(self, 0);
    *(void**)self = vtbl_00827184;
    *(int*)(self + 0x84) = 3;

    RC* level = (RC*)::operator new(0x28);
    if (level)
        fn_004dd2e0(level, 0, 5);

    RC* ref = 0;
    if (level) {
        ref = level;
        InterlockedIncrement(&level->refs);
    }
    fn_004dcbb0(self + 0xc, 0, &ref);

    char builder[0x10];
    V3 sz = *size;
    fn_004fd430(builder, 0, (RC**)&level, sz, 0, 0xc);

    V3 uvw;
    fn_005ec9d0(&uvw, size, face, (RC**)&level);
    const V2* o = fn_005185d0(&uvw, 0);
    float c = g_const_0081c434;
    float u = (o->x * c) / scale->x;
    float v = (c * o->y) / scale->y;
    *(float*)(builder + 0x18) = u; // INFERRED: builder uv scale slots
    *(float*)(builder + 0x1c) = v;
    fn_00500ca0(builder, 0, face, 1);

    release(*(RC**)(builder + 0xc)); // INFERRED: builder-held level ref
    release(ref);
    return self;
}

// INFERRED: this is G3D RenderDevice::setDrawBuffer(Buffer b); RenderDevice layout is not
// available, so members are accessed by raw offset.
class RenderDevice;

namespace G3D {
namespace _internal {
void _releaseInputGrab_();
void _restoreInputGrab_();
}
}

extern "C" void __stdcall glDrawBuffer(unsigned int mode);

// INFERRED: G3D assertion hook (function pointer at 0x94278c), 6 cdecl args
extern "C" bool (*G3D_assertionHook)(const char* expr, const std::string& msg,
                                     const char* file, int line,
                                     bool& ignoreAlways, bool useGuiPrompt);

// INFERRED: per-assertion "ignore always" flags (0x96f055 / 0x96f054)
static bool s_ignoreNoFb = false;
static bool s_ignoreFb = false;

static inline int& intAt(RenderDevice* self, int off)
{
    return *(int*)((char*)self + off);
}

extern "C" void __fastcall fn_00478690(RenderDevice* self, int unusedEdx, int b)
{
    intAt(self, 0x78)++;

    if (b == 10)
        return;

    if (intAt(self, 0x3e8) == 0) {
        if (!s_ignoreNoFb && (b < 0 || b > 10)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Drawing to a color buffer is only supported by application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_NONE) && (b <= BUFFER_CURRENT)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a1,
                                           s_ignoreNoFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    } else {
        if (!s_ignoreFb && (b < 10 || b > 0x1a)) {
            G3D::_internal::_releaseInputGrab_();
            bool doExit = false;
            if (G3D_assertionHook) {
                std::string msg("Visible buffers cannot be specified for application-created framebuffers!");
                doExit = G3D_assertionHook("(b >= BUFFER_CURRENT) && (b <= BUFFER_COLOR15)", msg,
                                           ".\\glg3dcpp\\RenderDevice.cpp", 0x4a4,
                                           s_ignoreFb, true);
            }
            if (doExit)
                exit(-1);
            G3D::_internal::_restoreInputGrab_();
        }
    }

    if (b != intAt(self, 0x3e4)) {
        intAt(self, 0x70)++;
        intAt(self, 0x3e4) = b;
        glDrawBuffer((unsigned int)intAt(self, 0x80 + b * 4));
    }
}
