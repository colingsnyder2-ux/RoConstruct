// INFERRED: red-black tree left rotate (MSVC std::_Tree::_Lrotate); node layout left,parent,right,color,isnil
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isnil;
};

struct TreeHead {
    int pad[6];
    TreeNode* head; // +0x18
};

extern "C" void __fastcall fn_0068df50(TreeHead* self, int unusedEdx, TreeNode* x)
{
    TreeNode* y = x->right;
    x->right = y->left;
    if (!y->left->isnil)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == self->head->parent)
        self->head->parent = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

// INFERRED: local opaque Ogre::TexturePtr (12 bytes, imported operator=) stands in for the real header.
namespace Ogre {
class __declspec(dllimport) TexturePtr {
public:
    TexturePtr& operator=(const TexturePtr& r);
private:
    void* a;
    void* b;
    void* c;
};
}

extern "C" Ogre::TexturePtr* fn_0068e0b0(Ogre::TexturePtr* first, Ogre::TexturePtr* last, Ogre::TexturePtr* dest)
{
    Ogre::TexturePtr* end = dest + (last - first);
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return end;
}

#include <string>
#include <new>

// INFERRED: no headers were provided, so the Ogre base class is declared locally.
// Its constructor is the rgmain import called through [0x8048e4].
namespace Ogre {
class SceneManager {
public:
    __declspec(dllimport) SceneManager(const std::string& name);
    __declspec(dllimport) virtual ~SceneManager();
    char pad[0x8bbc - 4]; // INFERRED: opaque base body up to 0x8bbc
};
}

extern "C" int fn_006a0920(int a1);

// INFERRED: small helper object allocated with 0x20 bytes (vtable 0x84e994)
struct SmObjA {
    virtual void vf0() {}
    void* owner;     // +4
    int   f8;        // +8
    char  fC;        // +0xc
    int   f10;       // +0x10
    int   f14;       // +0x14
};

// INFERRED: embedded sub-object at 0x8bd8 (vtable 0x84ec3c)
struct SmSubB {
    virtual void vf0() {}
    int f4;
    int f8;
};

// INFERRED: embedded sub-object at 0x8bf0 (vtable 0x84e9a4)
struct SmSubC {
    virtual void vf0() {}
    char pad[8];
    char fC;
};

struct SceneManagerDerived : public Ogre::SceneManager {
    std::string name;      // 0x8bbc
    SmSubB      subB;      // 0x8bd8
    int         pad8be4;
    SmObjA*     objA;      // 0x8be8
    SmSubC*     objCPtr;   // 0x8bec
    SmSubC      subC;      // 0x8bf0

    SceneManagerDerived(const std::string& n)
        : Ogre::SceneManager(n)
    {
        subB.f4 = 0;
        subB.f8 = 0;
        subC.fC = 0;
        SmObjA* p = (SmObjA*)fn_006a0920(0x20);
        if (p) {
            new (p) SmObjA();
            p->owner = this;
            p->f8 = 0;
            p->fC = 0;
            p->f10 = 0;
            p->f14 = 0;
        }
        objCPtr = &subC;
        objA = p;
    }
};

extern "C" SceneManagerDerived* __fastcall fn_0068e7c0(SceneManagerDerived* self, int unusedEdx, const std::string& n)
{
    return new (self) SceneManagerDerived(n);
}

// INFERRED: Ogre SceneManager::_setSkyDomePlane analog. 'self' has a std::string name at +4.
// INFERRED: The Ogre headers are not on the include path (OgreMesh.h was not found).
// So this file declares minimal Ogre stand-ins in namespace Ogre, so the imports keep their mangled names.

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
