// INFERRED: the real target is the compiler-generated atexit destructor for
// RBX::Sky::prop_SkyRt; it cannot be named in source, so it is expressed
// with the fn_<address> convention. The static's members are modelled as
// unknown globals, and the base vtable as an unknown global as well.

extern "C" void* g_00976ce4;   // INFERRED: owned pointer member of prop_SkyRt
extern "C" void* g_00976ccc;   // INFERRED: vtable slot of prop_SkyRt
extern "C" char g_0080b730[];  // INFERRED: base-class vtable

extern "C" void fn_007fe280(void)
{
    if (g_00976ce4)
        operator delete(g_00976ce4);
    g_00976ccc = (void*)g_0080b730;
}

// INFERRED: the object layout is unknown; only the pointer at offset 4 is used.
struct Fn006764b0Inner;

struct Fn006764b0Obj {
    int field0;                 // INFERRED: unknown leading member
    Fn006764b0Inner* inner;     // [this + 4]
};

// INFERRED: the callee is a __thiscall member helper, so it is declared __fastcall with a dummy edx.
// The return type is also a guess.
extern "C" int __fastcall fn_00478cd0(Fn006764b0Inner* self, int unusedEdx);

// INFERRED: the target is really __thiscall (it uses ecx as this) and tail-calls fn_00478cd0 with this->inner.
extern "C" int __fastcall fn_006764b0(Fn006764b0Obj* self, int unusedEdx)
{
    return fn_00478cd0(self->inner, unusedEdx);
}

// INFERRED: callee is a __thiscall member helper; the object is the pointer stored at this+4.
extern "C" int __fastcall fn_004777e0(void* self, int unusedEdx);

struct Func00676570Obj {
    int field0;
    void* inner; // INFERRED: member at +4 forwarded as 'this' to the callee
};

// INFERRED: the target is a __thiscall thunk (ecx = this) that tail-calls fn_004777e0 on this->inner.
extern "C" int __fastcall fn_00676570(Func00676570Obj* self, int unusedEdx)
{
    return fn_004777e0(self->inner, unusedEdx);
}

#include <string>

// INFERRED: all class/layout names below are guesses from the disassembly
// (no headers were provided).

extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx); // ReferenceCountedObject::zeroWeakPointers

struct RcObj;

// INFERRED: G3D::ReferenceCountedPointer-like smart pointer
struct RcPtr {
    RcObj* p;
    RcPtr() {} // intentionally uninitialised (used as an out-parameter)
    inline ~RcPtr();
};

struct RcObj {
    virtual ~RcObj() {}
    long refCount; // +4
    int  pad8;     // +8 (weak pointer list)
    std::string name; // +0xc
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void getChild(RcPtr* out, int arg) {} // slot 6 (+0x18)
};

extern "C" long __stdcall InterlockedDecrement(volatile long*);

inline RcPtr::~RcPtr()
{
    RcObj* o = p;
    if (o) {
        if (InterlockedDecrement(&o->refCount) == 0) {
            fn_0045ad90(p, 0);
            if (p) delete p;
        }
        p = 0;
    }
}

// INFERRED: owner object: +4 an int id, +8 a std::string
struct Owner {
    int         unk0;
    int         id;
    std::string name;
};

extern "C" void __fastcall fn_006700e0(Owner* self, int unusedEdx, int arg1, RcPtr arg2)
{
    if (arg2.p == 0) {
        self->name = "";  // INFERRED: literal at 0x80b716
        return;
    }
    self->name = arg2.p->name;
    RcPtr child;
    arg2.p->getChild(&child, self->id);
}

// INFERRED: element is an 8-byte POD (two 32-bit words); copied word by word.
struct Elem8 {
    int a;
    int b;
};

extern "C" void fn_00670820(Elem8* first, Elem8* last, const Elem8* value)
{
    if (first != last) {
        do {
            first->a = value->a;
            first->b = value->b;
            ++first;
        } while (first != last);
    }
}

#include <map>
#include <math.h>

typedef unsigned long DWORD;

// Provided by OgreVisualEngine.cpp (0x00678510).
DWORD getVideoMemory();

namespace Ogre {
    class ParticleEmitter;
    class ParticleSystem {
    public:
        unsigned int getParticleQuota() const;
        void setParticleQuota(unsigned int quota);
        ParticleEmitter* getEmitter(unsigned short index) const;
    };
}

typedef std::map<std::string, void*> SystemMap;

// INFERRED: layout reconstructed only from the member accesses in the disassembly.
// The real class is unknown; the maps are at 0xb8 and 0xf4 and hold objects
// whose virtual slot 0x13c returns a ParticleSystem subobject at +0x20.
struct ParticleBudgetOwner {
    char pad0[0x44];
    int totalParticles;
    char pad1[0xb8 - 0x48];
    SystemMap systemsA;
    char pad2[0xf4 - 0xb8 - sizeof(SystemMap)];
    SystemMap systemsB;
};

typedef void* (__thiscall *GetPSFn)(void* self, int arg);
typedef float (__thiscall *GetFloatFn)(void* self);
typedef void  (__thiscall *SetFloatFn)(void* self, float v);

static Ogre::ParticleSystem* getPS(void* holder)
{
    void** vtbl = *(void***)holder;
    char* r = (char*)((GetPSFn)vtbl[0x13c / 4])(holder, 0);
    return r ? (Ogre::ParticleSystem*)(r - 0x20) : 0;
}

extern "C" void __fastcall fn_00670d50(ParticleBudgetOwner* self, int unusedEdx)
{
    DWORD vm = getVideoMemory();
    int limit = 10000;
    if (vm < 0x3938700)
        limit = 5000;
    else if (vm > 0x11e1a300)
        limit = 12000;

    self->totalParticles = 0;

    for (SystemMap::const_iterator it = self->systemsA.begin();
         it != self->systemsA.end(); ++it)
    {
        Ogre::ParticleSystem* ps = getPS(it->second);
        self->totalParticles += ps->getParticleQuota();
    }
    for (SystemMap::const_iterator it = self->systemsB.begin();
         it != self->systemsB.end(); ++it)
    {
        Ogre::ParticleSystem* ps = getPS(it->second);
        self->totalParticles += ps->getParticleQuota();
    }

    if (self->totalParticles <= limit)
        return;

    float scale = (float)limit / (float)self->totalParticles;

    for (SystemMap::const_iterator it = self->systemsA.begin();
         it != self->systemsA.end(); ++it)
    {
        Ogre::ParticleSystem* ps = getPS(it->second);
        Ogre::ParticleEmitter* e = ps->getEmitter(0);
        unsigned int quota = ps->getParticleQuota();
        void** vt = *(void***)e;

        float v54 = ((GetFloatFn)vt[0x54 / 4])(e);
        float v58 = ((GetFloatFn)vt[0x58 / 4])(e);
        float vbc = ((GetFloatFn)vt[0xbc / 4])(e);

        ps->setParticleQuota((unsigned int)((float)quota * scale));

        // INFERRED: exponent and constants come from data-section values.
        float p = (float)pow((double)scale, 0.5);
        ((SetFloatFn)vt[0x48 / 4])(e, p * v54);
        ((SetFloatFn)vt[0x4c / 4])(e, p * v58);
        vbc = (scale - 1.0f) * 0.5f + vbc;
        ((SetFloatFn)vt[0xc0 / 4])(e, vbc);
        ((SetFloatFn)vt[0xc4 / 4])(e, vbc);
    }

    for (SystemMap::const_iterator it = self->systemsB.begin();
         it != self->systemsB.end(); ++it)
    {
        Ogre::ParticleSystem* ps = getPS(it->second);
        ps->getEmitter(0);
        ps->setParticleQuota(1);
    }

    self->totalParticles = limit;
}

// INFERRED: no CRT header is included, so the CRT import is declared here (called via the IAT, as in the disassembly).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from the disassembly (std::_Tree map with checked iterators)
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct TreeIter {
    void* cont;       // proxy / container pointer, compared with tree[0]
    TreeNode* node;
};

struct TreeObj {
    void* proxy;      // +0x00
    int pad[5];       // +0x04..+0x17
    TreeNode* head;   // +0x18
    int size;         // +0x1c
};

extern "C" void __fastcall fn_00671160(TreeObj* self, int unusedEdx, TreeNode* n);          // _Erase
extern "C" void __fastcall fn_00409f60(TreeIter* it, int unusedEdx);                        // _Inc
extern "C" void* __fastcall fn_00670a50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                        void* cont, TreeNode* node);                        // erase(it)

extern "C" TreeIter* __fastcall fn_00671830(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* firstCont, TreeNode* firstNode,
                                            void* lastCont, TreeNode* lastNode)
{
    TreeIter first;
    first.cont = firstCont;
    first.node = firstNode;
    TreeNode* begin = self->head->left;

    if (!first.cont || first.cont != self->proxy)
        _invalid_parameter_noinfo();

    if (first.node == begin) {
        TreeNode* head = self->head;
        if (!lastCont || lastCont != self->proxy)
            _invalid_parameter_noinfo();
        if (lastNode == head) {
            fn_00671160(self, 0, self->head->parent);
            self->head->parent = self->head;
            self->size = 0;
            self->head->left = self->head;
            self->head->right = self->head;
            ret->node = self->head->left;
            ret->cont = self->proxy;
            return ret;
        }
    }

    for (;;) {
        if (!first.cont || first.cont != lastCont)
            _invalid_parameter_noinfo();
        TreeNode* n = first.node;
        if (n == lastNode)
            break;
        fn_00409f60(&first, 0);
        TreeIter tmp;
        fn_00670a50(self, 0, &tmp, first.cont, n);
    }
    ret->cont = self->proxy;
    ret->node = first.node;
    return ret;
}

// INFERRED: opaque types; callees are rgmain imports / fn_ externs, member layout from disassembly only.
struct Sub;
struct Mesh;
struct Vec3 { float x, y, z; };
struct MeshPtr { void* rep; Mesh* mesh; };

extern "C" MeshPtr* __fastcall fn_006719f0(void* map, int unusedEdx, void* key, const MeshPtr* src);
extern "C" MeshPtr* __fastcall fn_MeshPtrAssign(MeshPtr* self, int unusedEdx);
extern "C" float __fastcall fn_getBoundingSphereRadius(Mesh* m);
extern "C" const void* __fastcall fn_getBounds(Mesh* m, int unusedEdx, void* ret);
extern "C" Vec3* __fastcall fn_getCenter(const void* box, int unusedEdx, void* ret);
extern "C" unsigned short __fastcall fn_getNumSubMeshes(Mesh* m);
extern "C" Sub* __fastcall fn_getSubMesh(Mesh* m, int unusedEdx, unsigned short i);

typedef void (__thiscall *SinkFn)(void*, Sub*, float*);

struct MeshHolder {
    char pad0[0x34];
    void** sink;      // +0x34, object whose vtable slot 0x1c4 takes (Sub*, float*)
    char pad1[0x78 - 0x38];
    char meshMap[1];  // +0x78 std::map<std::string, Ogre::MeshPtr>
};

extern "C" void __fastcall fn_00671b60(MeshHolder* self, int unusedEdx, void* key, const MeshPtr* src)
{
    fn_MeshPtrAssign(fn_006719f0(self->meshMap, 0, key, src), 0);
    Mesh* mesh = src->mesh;
    float data[4];
    char boxTmp[16];
    data[0] = fn_getBoundingSphereRadius(mesh);
    Vec3* c = fn_getCenter(fn_getBounds(mesh, 0, boxTmp), 0, boxTmp);
    data[1] = c->x;
    data[2] = c->y;
    data[3] = c->z;
    for (int i = 0; i < (int)fn_getNumSubMeshes(src->mesh); ++i) {
        void* obj = self->sink;
        SinkFn f = *(SinkFn*)((char*)*(void**)obj + 0x1c4);
        f(obj, fn_getSubMesh(src->mesh, 0, (unsigned short)i), data);
    }
}

#include <new>

namespace Ogre {
class SceneManager;
// INFERRED: minimal SceneNode stand-in; real layout is in the Ogre 1.4.5 client-import headers.
// The derived map member sits at +0x228, so the base is that large.
class __declspec(dllimport) SceneNode {
public:
    SceneNode(SceneManager* creator, const std::string& name);
    virtual ~SceneNode();
private:
    char pad[0x228 - 4];
};
}

// 0x446110: std::_Tree<_Tmap_traits<int, LDraw2RobloxColorMap*, less<int>, ...>> ctor (thiscall, 2 stack args)
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* pred, void* alloc);

// INFERRED: class name unknown; SceneNode subclass holding an int -> LDraw2RobloxColorMap* map at +0x228
class Fn00674160Node : public Ogre::SceneNode {
public:
    Fn00674160Node(Ogre::SceneManager* creator, const std::string& name)
        : Ogre::SceneNode(creator, name)
    {
        char pred, alloc;
        fn_00446110(mapStorage, 0, &pred, &alloc);
    }
    virtual ~Fn00674160Node() {}
    char mapStorage[0x10];
};

extern "C" void* __fastcall fn_00674160(void* self, int unusedEdx, Ogre::SceneManager* creator, const std::string& name)
{
    return new (self) Fn00674160Node(creator, name);
}
