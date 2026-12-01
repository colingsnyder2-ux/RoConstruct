#include <new>
#include <cstdlib>

// INFERRED: Minimal declarations for the imported string constructor.
namespace std {
    template<class T> struct char_traits;
    template<class T> class allocator;

    template<class T, class Traits, class Allocator>
    class basic_string {
    public:
        __declspec(dllimport) basic_string(const T*);
    };
}

extern char g_0097dba8;
extern "C" void __cdecl fn_00801570();

extern "C" void __cdecl fn_007f90e0()
{
    new (&g_0097dba8) std::basic_string<char, std::char_traits<char>, std::allocator<char> >("Entity");
    atexit(fn_00801570);
}

// INFERRED: the owning class is unknown, so the object is accessed through raw
// byte offsets, and the virtual calls go through the vtable by offset.
namespace Ogre {
class Viewport {
public:
    __declspec(dllimport) bool getShadowsEnabled() const;
};
}

typedef bool (__fastcall *VBoolFn)(void* self, int unusedEdx);

struct ArgObj2 {
    virtual void v00() {}
};

static inline bool callVirt(void* obj, unsigned byteOffset)
{
    void** vtbl = *(void***)obj;
    VBoolFn fn = (VBoolFn)vtbl[byteOffset / 4];
    return fn(obj, 0);
}

// INFERRED: arg1 is a struct with a 16-bit count at +4; arg2 is an object with a virtual at vtable+0x30.
extern "C" bool __fastcall fn_0068bfe0(void* self, int unusedEdx, void* arg1, void* arg2)
{
    char* p = (char*)self;

    if (*(unsigned char*)(p + 0x8b82) == 0) {
        Ogre::Viewport* vp = *(Ogre::Viewport**)(p + 0xbc);
        if (vp->getShadowsEnabled()) {
            if (callVirt(self, 0x2ec)) {
                if (*(int*)(p + 0x8a54) == 2) {
                    if (callVirt(arg2, 0x30)) {
                        if (*(unsigned char*)(p + 0x8af8) == 0)
                            return false;
                    }
                }
                bool cond = false;
                if (callVirt(self, 0x2f0) && *(int*)(p + 0x8a54) == 2)
                    cond = true;
                else if (*(int*)(p + 0x8a54) == 1)
                    cond = true;
                else if (*(unsigned char*)(p + 0x8b81) != 0)
                    cond = true;
                if (cond) {
                    if (*(unsigned short*)((char*)arg1 + 4) != 0)
                        return false;
                }
            }
        }
    }
    return true;
}

// INFERRED: red-black tree node (std::map-style); _Left is the first field, _Isnil is at offset 0x39.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x39 - 3 * sizeof(TreeNode*)];
    char isNil;
};

// INFERRED: walks left until the left child is the sentinel; returns the leftmost node (tree minimum).
extern "C" TreeNode* fn_0068d120(TreeNode* node)
{
    TreeNode* next = node->left;
    while (!next->isNil) {
        node = next;
        next = node->left;
    }
    return node;
}

// The original calls this through the import pointer at 0x802890, so it is declared dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is an MSVC 2008 std::set/map iterator operator++ (checked iterator).
// Layout: [0] = container/proxy pointer, [4] = current node pointer.
struct RbNode {
    RbNode* left;    // +0
    RbNode* parent;  // +4
    RbNode* right;   // +8
    char    pad[0x39 - 0xc];
    char    isnil;   // +0x39
};

struct RbIter {
    void*   cont;
    RbNode* ptr;
};

extern "C" void __fastcall fn_0068d210(RbIter* self, int unusedEdx)
{
    if (self->cont == 0)
        _invalid_parameter_noinfo();

    RbNode* node = self->ptr;
    if (node->isnil) {
        _invalid_parameter_noinfo();
        return;
    }

    RbNode* r = node->right;
    if (!r->isnil) {
        RbNode* n = r;
        RbNode* l = n->left;
        while (!l->isnil) {
            n = l;
            l = n->left;
        }
        self->ptr = n;
        return;
    }

    RbNode* p = node->parent;
    while (!p->isnil && self->ptr == p->right) {
        self->ptr = p;
        p = p->parent;
    }
    self->ptr = p;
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

// INFERRED: no headers were supplied, so the types below are minimal local stand-ins.
// INFERRED: the call shapes (Vector3 by value, ctor tail args, buildFace args) are read off the disassembly.

extern "C" int fn_006a0920(int a1);

struct Vector3 { float x, y, z; };
struct Vector2 { float x, y; };

struct Level {
    virtual ~Level();
    int refCount;
    Level(int primitive);
};

struct LevelPtr {
    Level* p;
};

struct LevelArray {
    void append(LevelPtr* const& v);
};

struct Mesh {
    int vtbl;
    LevelArray levels;
    Mesh();
};

struct LevelBuilder {
    int pad[16];
    float uvScaleX;
    float uvScaleY;
    LevelBuilder(LevelPtr& level, Vector3 size, int arg);
    void buildFace(int normalId, int purpose);
};

Vector3* mapToUvw_Legacy(Vector3* out, const Vector3* size, int normalId);
Vector2 x0y0(const Vector3* v);
extern const float kUvScale;

extern "C" Mesh* __fastcall fn_004fd270(Mesh* self, int unusedEdx, const Vector3* size, int normalId, int arg3)
{
    LevelPtr level;
    Level* raw = (Level*)fn_006a0920(0x28);
    level.p = raw ? new (raw) Level(5) : 0;

    self->levels.append(&level);

    LevelBuilder builder(level, *size, 0);
    Vector3 tmp;
    Vector2 uv = x0y0(mapToUvw_Legacy(&tmp, size, normalId));
    builder.uvScaleX = uv.x * kUvScale / size->x;
    builder.uvScaleY = uv.y * kUvScale / size->y;
    builder.buildFace(normalId, 1);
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
    int fn_006a0920(int a1);
    void __fastcall fn_004dd2e0(void* self, int unusedEdx, int prim);
    void __fastcall fn_004dcbb0(void* arr, int unusedEdx, RC** p);
    void __fastcall fn_004fd430(void* self, int unusedEdx, RC** level, V3 size, int a, int b);
    V3* fn_005ec9d0(V3* out, const V3* in, int face, RC** level);
    const V2* __fastcall fn_005185d0(const V3* self, int unusedEdx);
    void __fastcall fn_00500ca0(void* builder, int unusedEdx, int face, int purpose);
    void __fastcall fn_0045ad90(RC* self, int unusedEdx);
}
extern "C" const float g_const_0081c434;

static void release(RC* p)
{
    if (p && InterlockedDecrement(&p->refs) == 0) {
        fn_0045ad90(p, 0);
        if (p)
            ((void* (__thiscall*)(RC*, int))p->vtbl[0])(p, 1);
    }
}

extern "C" void* __fastcall fn_004fd960(char* self, int unusedEdx, const V3* size, int face, const V2* scale)
{
    fn_00548570(self, 0);
    *(void**)self = vtbl_00827184;
    *(int*)(self + 0x84) = 3;

    RC* level = (RC*)fn_006a0920(0x28);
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
