// INFERRED: Ogre SceneManager::_setSkyDomePlane analog. 'self' has a std::string name at +4.
// INFERRED: The Ogre headers are not on the include path (OgreMesh.h was not found).
// So this file declares minimal Ogre stand-ins in namespace Ogre, so the imports keep their mangled names.
#include <string>

namespace Ogre {
struct Vector3 {
    float x, y, z;
    static const Vector3 UNIT_X, UNIT_Y, UNIT_Z;
};
struct Quaternion {
    float w, x, y, z;
    Vector3 operator*(const Vector3& v) const;
};
struct Plane {
    Vector3 normal;
    float d;
    Plane();
};
struct Resource {
    virtual ~Resource();
    virtual void destroy();
    char pad[0x54];
    unsigned long handle; // +0x5c
};
template <class T> struct SharedPtr {
    T* pRep;
    unsigned int* pUseCount;
};
struct Mesh;
struct MeshPtr {
    MeshPtr();
    MeshPtr(const MeshPtr&);
    MeshPtr(const SharedPtr<Resource>&);
    MeshPtr& operator=(const MeshPtr&);
    virtual ~MeshPtr();
    Resource* pRep;
    unsigned int* pUseCount;
};
struct HardwareBuffer {
    enum Usage { HBU_STATIC_WRITE_ONLY = 5, HBU_DYNAMIC_WRITE_ONLY = 6 };
};
struct MeshManager {
    static MeshManager& getSingleton();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void remove(unsigned long handle); // slot 0x3c
    virtual SharedPtr<Resource> getByName(const std::string& name); // slot 0x4c
    MeshPtr createCurvedIllusionPlane(const std::string& name, const std::string& group,
        const Plane& plane, float width, float height, float curvature,
        int xsegments, int ysegments, bool normals, unsigned short numTexCoordSets,
        float xTile, float yTile, const Vector3& upVector, const Quaternion& orientation,
        HardwareBuffer::Usage vbUsage, HardwareBuffer::Usage ibUsage,
        bool vbShadow, bool ibShadow, int ySegmentsToKeep);
};
}

using namespace Ogre;

struct SkyDomeHost {
    int vtbl;
    std::string name; // +4
};

extern "C" MeshPtr* __fastcall fn_0068f360(SkyDomeHost* self, int unusedEdx, MeshPtr* out, int bp,
    float curvature, float tiling, float distance, const Quaternion& orientation,
    int xsegments, int ysegments, int ySegmentsToKeep, const std::string& groupName)
{
    Plane plane;
    std::string meshName;
    meshName = self->name + "SkyDomePlane_";
    plane.d = distance;
    Vector3 up;
    switch (bp) {
    case 0: meshName += "Front"; plane.normal = Vector3::UNIT_Z; up = Vector3::UNIT_Y; break;
    case 1: meshName += "Back";
        plane.normal.x = -Vector3::UNIT_Z.x; plane.normal.y = -Vector3::UNIT_Z.y; plane.normal.z = -Vector3::UNIT_Z.z;
        up = Vector3::UNIT_Y; break;
    case 2: meshName += "Left"; plane.normal = Vector3::UNIT_X; up = Vector3::UNIT_Y; break;
    case 3: meshName += "Right";
        plane.normal.x = -Vector3::UNIT_X.x; plane.normal.y = -Vector3::UNIT_X.y; plane.normal.z = -Vector3::UNIT_X.z;
        up = Vector3::UNIT_Y; break;
    case 4: meshName += "Up";
        plane.normal.x = -Vector3::UNIT_Y.x; plane.normal.y = -Vector3::UNIT_Y.y; plane.normal.z = -Vector3::UNIT_Y.z;
        up = Vector3::UNIT_Z; break;
    default:
        new (out) MeshPtr();
        return out;
    }
    plane.normal = orientation * plane.normal;
    up = orientation * up;
    MeshManager& mm = MeshManager::getSingleton();
    {
        MeshPtr old(mm.getByName(meshName));
        if (old.pRep)
            mm.remove(old.pRep->handle);
    }
    MeshPtr m;
    m = mm.createCurvedIllusionPlane(meshName, groupName, plane,
        distance * 2.0f, distance * 2.0f, curvature, xsegments, ysegments,
        true, 1, tiling, tiling, up, orientation,
        HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY, HardwareBuffer::HBU_STATIC_WRITE_ONLY,
        true, true, ySegmentsToKeep);
    new (out) MeshPtr(m);
    return out;
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isnil;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);

// INFERRED: std::_Tree::_Erase style recursive node destruction
extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1)
{
    TreeNode* node = (TreeNode*)a1;
    while (!node->isnil) {
        fn_0068fff0(self, 0, (int)node->right);
        TreeNode* next = node->left;
        ::operator delete(node);
        node = next;
    }
    return 0;
}

// INFERRED: std::map/set-style tree erase(first, last) with checked iterators {container, node}.
struct TreeIter {
    void* cont;
    int* node;
};

struct TreeSelf {
    void* proxy;
    char pad[0x14]; // INFERRED: unused here
    int* head;
    int size;
};

extern "C" int __fastcall fn_0068fff0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0068d3e0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00691f90(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" TreeIter* __fastcall fn_006939b0(TreeSelf* self, int unusedEdx, TreeIter* out,
                                            TreeIter first, TreeIter last)
{
    if ((int)first.node == self->head[0] && (int)last.node == (int)self->head) {
        fn_0068fff0(self, 0, self->head[1]);
        self->head[1] = (int)self->head;
        self->size = 0;
        self->head[0] = (int)self->head;
        self->head[2] = (int)self->head;
        out->cont = self->proxy;
        out->node = (int*)self->head[0];
        return out;
    }
    while (first.node != last.node) {
        int* cur = first.node;
        void* c = first.cont;
        fn_0068d3e0(&first, 0);
        TreeIter tmp;
        fn_00691f90(self, 0, (int)&tmp, (int)c, (int)cur);
    }
    out->cont = self->proxy;
    out->node = first.node;
    return out;
}

// INFERRED: std::map/set hinted insert with checked-iterator asserts; layout from disassembly only. Not compiled or diffed.
extern "C" int __fastcall fn_006922f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_0068d2c0(void* self, int unusedEdx);
extern "C" int __fastcall fn_0068d210(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00693dc0(void* self, int unusedEdx, int a1, int a2);
extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Node { char pad[8]; Node* next; unsigned key; };
struct Head { char pad[8]; Node* first; unsigned key; };

struct Tree {
    void* proxy;        // 0x00
    char pad[0x14];
    Head* head;         // 0x18
    unsigned size;      // 0x1c
};

struct Iter { void* proxy; Node* node; Node* extra; Head* head; };

extern "C" int* __fastcall fn_006976f0(Tree* self, int unusedEdx, int* ret, void* proxy, Node* node, unsigned* key)
{
    if (self->size == 0) {
        fn_006922f0(self, 0, (int)ret, 1, (int)self->head, (int)key);
        return ret;
    }
    Head* head = self->head;
    if (proxy == 0 || proxy != self->proxy)
        _invalid_parameter_noinfo();
    if ((void*)node == (void*)head->first) {
        if (*key < ((unsigned*)node)[3]) {
            fn_006922f0(self, 0, (int)ret, 1, (int)node, (int)key);
            return ret;
        }
    } else {
        if (proxy == 0 || proxy != self->proxy)
            _invalid_parameter_noinfo();
        if ((void*)node == (void*)self->head) {
            Node* n = *(Node**)((char*)self->head + 8);
            if (((unsigned*)n)[3] < *key) {
                fn_006922f0(self, 0, (int)ret, 0, (int)n, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] > *key) {
            Iter it = { proxy, 0, node, 0 };
            fn_0068d2c0(&it, 0);
            Node* p = it.extra;
            if (((unsigned*)p)[3] < *key) {
                bool isNil = *((char*)p->next + 0x39) != 0;
                fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)p, (int)key);
                return ret;
            }
        } else if (((unsigned*)node)[3] < *key) {
            Iter it = { proxy, 0, node, self->head };
            fn_0068d210(&it, 0);
            bool isNil = *((char*)node->next + 0x39) != 0;
            fn_006922f0(self, 0, (int)ret, isNil ? 0 : 1, (int)node, (int)key);
            return ret;
        }
    }
    int* r = fn_00693dc0(self, 0, (int)ret, (int)key);
    ret[0] = r[0];
    ret[1] = r[1];
    return ret;
}

namespace Ogre {
class __declspec(dllimport) Viewport {
public:
    bool getShadowsEnabled() const;
};
}

// INFERRED: the argument is a struct pointer with a 16-bit count at offset 4.
struct fn_0068bf80_Arg {
    int unk0;
    unsigned short count;
};

// INFERRED: the class is unknown, so its fields are accessed by raw byte offset.
struct fn_0068bf80_Self;

typedef bool (__thiscall *fn_0068bf80_VFn)(void*);

extern "C" bool __fastcall fn_0068bf80(fn_0068bf80_Self* self, int unusedEdx, const fn_0068bf80_Arg* arg)
{
    char* base = reinterpret_cast<char*>(self);

    if (*(base + 0x8b82) == 0) {
        Ogre::Viewport* vp = *reinterpret_cast<Ogre::Viewport**>(base + 0xbc);
        if (vp->getShadowsEnabled()) {
            void** vtbl = *reinterpret_cast<void***>(base);
            fn_0068bf80_VFn fn = reinterpret_cast<fn_0068bf80_VFn>(vtbl[0x2f0 / 4]);
            int mode;
            bool hit = false;
            if (fn(self)) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 2)
                    hit = true;
            }
            if (!hit) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 1 || *(base + 0x8b81) != 0)
                    hit = true;
            }
            if (hit) {
                if (arg->count > 0)
                    return false;
            }
        }
    }
    return true;
}

// INFERRED: no class headers were available, so this uses raw offsets on an opaque object.
// INFERRED: the callee names and signatures below follow the fn_<addr> convention.
// INFERRED: the SEH unwind table is left to /EHsc and not reproduced by hand.
#include <new>

struct RbxSceneManager;

extern "C" void __fastcall fn_00698890(RbxSceneManager* self, int unusedEdx); // clearScene
extern "C" void __fastcall fn_006987c0(RbxSceneManager* self, int unusedEdx); // destroyAllCameras
extern "C" void __fastcall fn_0046b070(void* self, int unusedEdx);            // inner map dtor
extern "C" void __fastcall fn_0068d1a0(void* iter, int unusedEdx);            // const_iterator::_Inc
extern "C" void __fastcall fn_00693970(void* tree, int unusedEdx, void* node); // _Tree::_Erase

// INFERRED: imported destructors (std::string dtor and Ogre::SceneManager dtor).
extern "C" __declspec(dllimport) void __fastcall fn_imp_string_dtor(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __fastcall fn_imp_SceneManager_dtor(void* self, int unusedEdx);
// INFERRED: imported vtable symbol of Ogre::QueuedRenderableVisitor (address is stored).
extern "C" __declspec(dllimport) char rgmain_vtbl_QueuedRenderableVisitor[];

// INFERRED: unknown vtables of local classes (RbxSceneManager, shared-ptr holder, visitor base).
extern "C" char g_0084ed34[];
extern "C" char g_0084ec3c[];
extern "C" char g_0084e9a4[];

typedef void (__fastcall *VFn1)(void* self, int unusedEdx, int arg);
typedef void (__fastcall *VFn0)(void* self, int unusedEdx);

extern "C" void __fastcall fn_0069e220(RbxSceneManager* self, int unusedEdx)
{
    char* base = reinterpret_cast<char*>(self);
    *reinterpret_cast<void**>(base) = g_0084ed34;

    fn_00698890(self, 0);
    fn_006987c0(self, 0);

    // Destroy the map values stored in each node of the tree at +0x4268.
    char* tree = base + 0x4268;
    void* it = **reinterpret_cast<void***>(base + 0x4280);
    for (;;)
    {
        void* head = *reinterpret_cast<void**>(tree + 0x18);
        if (it == head)
            break;
        void* val = *reinterpret_cast<void**>(reinterpret_cast<char*>(it) + 0x28);
        if (val)
        {
            fn_0046b070(val, 0);
            ::operator delete(val);
        }
        fn_0068d1a0(&it, 0);
    }

    // Tree clear
    void** head = *reinterpret_cast<void***>(tree + 0x18);
    fn_00693970(tree, 0, head[1]);
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[1] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    *reinterpret_cast<int*>(tree + 0x1c) = 0;
    head[0] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[2] = head;

    // Owned object with virtual deleting destructor in slot 0.
    void* obj = *reinterpret_cast<void**>(base + 0x8be8);
    if (obj)
    {
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<VFn1>(vt[0])(obj, 0, 1);
    }

    // Embedded QueuedRenderableVisitor.
    *reinterpret_cast<void**>(base + 0x8bf0) = g_0084e9a4;
    *reinterpret_cast<void**>(base + 0x8bf0) = rgmain_vtbl_QueuedRenderableVisitor;

    // Ref-counted shared pointer member.
    void* sp = base + 0x8bd8;
    int* rc = *reinterpret_cast<int**>(base + 0x8be0);
    *reinterpret_cast<void**>(sp) = g_0084ec3c;
    if (rc)
    {
        --*rc;
        if (*rc == 0)
        {
            void** vt = *reinterpret_cast<void***>(sp);
            reinterpret_cast<VFn0>(vt[1])(sp, 0);
        }
    }

    fn_imp_string_dtor(base + 0x8bbc, 0);
    fn_imp_SceneManager_dtor(self, 0);
}
