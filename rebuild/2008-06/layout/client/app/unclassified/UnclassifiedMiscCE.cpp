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

// INFERRED: this is std::_Tree::_Rrotate (MSVC 2008 std::map/set red-black tree).
// The node layout and the tree object layout below are local stand-ins, not taken from a header.
struct RbNode {
    RbNode* _Left;     // +0
    RbNode* _Parent;   // +4
    RbNode* _Right;    // +8
    char    _pad[0x2C];
    char    _Color;    // +0x38
    char    _Isnil;    // +0x39
};

struct RbTree {
    char    _pad[0x18];
    RbNode* _Myhead;   // +0x18
};

extern "C" void __fastcall fn_0068d140(RbTree* self, int unusedEdx, RbNode* _Wherenode)
{
    RbNode* _Pnode = _Wherenode->_Left;
    _Wherenode->_Left = _Pnode->_Right;
    if (!_Pnode->_Right->_Isnil)
        _Pnode->_Right->_Parent = _Wherenode;
    _Pnode->_Parent = _Wherenode->_Parent;

    RbNode* head = self->_Myhead;
    if (_Wherenode == head->_Parent)
        head->_Parent = _Pnode;
    else if (_Wherenode == _Wherenode->_Parent->_Right)
        _Wherenode->_Parent->_Right = _Pnode;
    else
        _Wherenode->_Parent->_Left = _Pnode;

    _Pnode->_Right = _Wherenode;
    _Wherenode->_Parent = _Pnode;
}

// INFERRED: no headers were provided for this class or for Ogre, so the types below are
// minimal file-local stand-ins. Field offsets come from the disassembly.
#include <string>

namespace Ogre {
    class Resource;
    template <class T> class SharedPtr {
    public:
        T* pRep; int* pUseCount;
    };
    class SubMesh {
    public:
        __declspec(dllimport) const std::string& getMaterialName() const;
    };
    class Mesh {
    public:
        __declspec(dllimport) SubMesh* getSubMesh(unsigned short index) const;
    };
    class Material {
    public:
        __declspec(dllimport) void setSceneBlending(int src, int dst);
        __declspec(dllimport) void setSceneBlending(int type);
    };
    class MeshPtr : public SharedPtr<Mesh> {
    public:
        __declspec(dllimport) MeshPtr(const SharedPtr<Resource>& r);
        __declspec(dllimport) virtual ~MeshPtr();
        Mesh* operator->() const { return pRep; }
        bool isNull() const { return pRep == 0; }
    };
    class MaterialPtr : public SharedPtr<Material> {
    public:
        __declspec(dllimport) MaterialPtr(const SharedPtr<Resource>& r);
        __declspec(dllimport) virtual ~MaterialPtr();
        Material* operator->() const { return pRep; }
    };
    class ColourValue {
    public:
        float r, g, b, a;
    };
    class Billboard {
    public:
        __declspec(dllimport) void setColour(const ColourValue& c);
    };
    class BillboardSet {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
        virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
        virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
        virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
        virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
        virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
        virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
        virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
        virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void v48(); virtual void v49(); virtual void v4a(); virtual void v4b();
        virtual void v4c(); virtual void v4d(); virtual void v4e(); virtual void v4f();
        virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
        virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57();
        virtual void v58(); virtual void v59(); virtual void v5a(); virtual void v5b();
        virtual void v5c(); virtual void v5d(); virtual void v5e(); virtual void v5f();
        virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
        virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
        virtual void v68(); virtual void v69(); virtual void v6a(); virtual void v6b();
        virtual void v6c(); virtual void v6d(); virtual void v6e(); virtual void v6f();
        virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
        virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
        virtual void v78(); virtual void v79(); virtual void v7a(); virtual void v7b();
        virtual void v7c(); virtual void v7d(); virtual void v7e(); virtual void v7f();
        virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
        virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
        virtual void v88(); virtual void v89(); virtual void v8a(); virtual void v8b();
        virtual void v8c(); virtual void v8d(); virtual void v8e(); virtual void v8f();
        virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93();
        virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97();
        virtual void v98(); virtual void v99(); virtual void v9a(); virtual void v9b();
        virtual void v9c(); virtual void v9d(); virtual void v9e(); virtual void v9f();
        virtual void va0(); virtual void va1(); virtual void va2(); virtual void va3();
        virtual void va4(); virtual void va5(); virtual void va6(); virtual void va7();
        virtual void va8(); virtual void va9(); virtual void vaa(); virtual void vab();
        virtual void vac(); virtual void vad(); virtual void vae(); virtual void vaf();
        virtual void vb0(); virtual void vb1(); virtual void vb2(); virtual void vb3();
        virtual void vb4(); virtual void vb5(); virtual void vb6(); virtual void vb7();
        virtual void vb8(); virtual void vb9(); virtual void vba(); virtual void vbb();
        virtual void vbc(); virtual void vbd(); virtual void vbe(); virtual void vbf();
        virtual void vc0(); virtual void vc1(); virtual void vc2(); virtual void vc3();
        virtual void vc4(); virtual void vc5(); virtual void vc6(); virtual void vc7();
        virtual void vc8(); virtual void vc9(); virtual void vca(); virtual void vcb();
        virtual void vcc(); virtual void vcd(); virtual void vce(); virtual void vcf();
        virtual void vd0(); virtual void vd1(); virtual void vd2(); virtual void vd3();
        virtual void vd4(); virtual void vd5(); virtual void vd6(); virtual void vd7();
        virtual void vd8(); virtual void vd9(); virtual void vda(); virtual void vdb();
        virtual void vdc(); virtual void vdd(); virtual void vde(); virtual void vdf();
        virtual void ve0(); virtual void ve1(); virtual void ve2(); virtual void ve3();
        virtual void ve4(); virtual void ve5(); virtual void ve6(); virtual void ve7();
        virtual void ve8(); virtual void ve9(); virtual void vea(); virtual void veb();
        virtual void vec(); virtual void ved(); virtual void vee(); virtual void vef();
        virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
        virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
        virtual Billboard* getBillboard(int index);
    };
    class SceneNode {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
        virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
        virtual void v18(); virtual void v19();
        virtual void setScale(float x, float y, float z);
    };
    class MeshManager {
    public:
        __declspec(dllimport) static MeshManager& getSingleton();
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12();
        virtual SharedPtr<Resource> getByName(const std::string& name);
    };
    class MaterialManager {
    public:
        __declspec(dllimport) static MaterialManager& getSingleton();
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12();
        virtual SharedPtr<Resource> getByName(const std::string& name);
    };
}

struct StarsOwner {
    char pad0[0x38];
    Ogre::BillboardSet* billboards;   // +0x38
    char pad1[0x44 - 0x3c];
    Ogre::SceneNode* node;            // +0x44
    char pad2[0x85 - 0x48];
    bool starsVisible;                // +0x85
    char pad3[0xc8 - 0x86];
    float outA, outB, outC;           // +0xc8..0xd0
};

struct SkyParams {
    char pad0[0xc];
    float timeOfDay;      // +0x0c
    float f10;            // +0x10
    char pad1[0x4c - 0x14];
    bool useFirst;        // +0x4c
    char pad2[0x68 - 0x4d];
    float colA[3];        // +0x68
    float colB[3];        // +0x74
    float starAlpha;      // +0x78
};

// INFERRED: float constants live in .rdata; values are guesses.
static const float kStarThreshold = 0.0f;   // 0x84e55c
static const float kDayStart = 0.0f;        // 0x82711c
static const float kDayEnd = 1.0f;          // 0x8288b8
static const float kBias = 0.0f;            // 0x81e704
static const float kScale = 1.0f;           // 0x826cb4

extern "C" void __fastcall fn_0067f230(StarsOwner* self, int unusedEdx, SkyParams* p, int arg2)
{
    if (p->starAlpha > kStarThreshold) {
        self->starsVisible = true;

        std::string name("starsMesh");
        Ogre::MeshPtr mesh(Ogre::MeshManager::getSingleton().getByName(name));

        if (!mesh.isNull()) {
            if (p->timeOfDay > kDayStart && kDayEnd > p->timeOfDay) {
                for (int i = 0; i < 3; ++i) {
                    Ogre::MaterialManager& mm = Ogre::MaterialManager::getSingleton();
                    Ogre::MaterialPtr mat(mm.getByName(mesh->getSubMesh((unsigned short)i)->getMaterialName()));
                    mat->setSceneBlending(4, 1);
                }
            } else {
                for (int i = 0; i < 3; ++i) {
                    Ogre::MaterialManager& mm = Ogre::MaterialManager::getSingleton();
                    Ogre::MaterialPtr mat(mm.getByName(mesh->getSubMesh((unsigned short)i)->getMaterialName()));
                    mat->setSceneBlending(4);
                }
            }
        }
    } else {
        self->starsVisible = false;
    }

    const float* c = p->useFirst ? p->colA : p->colB;
    float x = c[0], y = c[1], z = c[2];

    float t = 1.0f - p->f10 + kBias;
    float s = (t > 1.0f) ? 1.0f : t;

    self->node->setScale(x * kScale, y * kScale, z * kScale);

    Ogre::ColourValue col;
    col.r = s; col.g = s; col.b = s; col.a = 1.0f;
    self->billboards->getBillboard(0)->setColour(col);

    // INFERRED: stored values mirror the disassembly (first, second, second).
    self->outA = x * kScale;
    self->outB = y * kScale;
    self->outC = y * kScale;
}

// INFERRED: best-effort draft, not compiled or diffed. Types, field names and the
// constants K1..K5 are guesses from the disassembly.
struct Vec3f { float x, y, z; };
struct ColourValue { float r, g, b, a; };

struct LightArg {
    Vec3f dir;            // +0x00
    char pad[0x40];
    char useAlt;          // +0x4c
    Vec3f colA;           // +0x50
    Vec3f colB;           // +0x5c
};

struct IBillboardSet {
    virtual void v0();
};

// INFERRED: Ogre::Billboard::setColour imported from rgmain
extern "C" void __fastcall fn_setColour(void* self, int unusedEdx, const ColourValue* c);

extern const float K_scale;   // 0x819b48
extern const float K_bias;    // 0x81e704
extern const float K_mul;     // 0x827490
extern const float K_amb;     // 0x826cb4
extern const double K_d0;     // 0x84ae00
extern const double K_d1;     // 0x826fd0
extern const double K_d2;     // 0x84e560

struct LightOwner {
    char pad0[0x34];
    void** billboards;    // +0x34 (vtable slot 0xf8: get billboard by index)
    char pad1[4];
    void** billboards2;   // +0x3c
    void** sink;          // +0x40 (vtable slot 0x68: take 3 floats)
    char pad2[0x7c - 0x44];
    float pad3;
    char pad4[0xbc - 0x80];
    Vec3f lastColour;     // +0xbc
    char pad5[0x84 - 0xc8 + 0x44];
    // INFERRED: flag at +0x84 written separately below
};

extern "C" void __fastcall fn_0067f550(LightOwner* self, int unusedEdx, int unusedArg, LightArg* a)
{
    const Vec3f* c = a->useAlt ? &a->colA : &a->colB;
    float r = c->x, g = c->y, b = c->z;
    float vx = a->dir.x * K_scale;
    float vy = a->dir.y * K_scale;
    float vz = a->dir.z * K_scale;

    if (!(0.0f <= r)) {
        float t = (r + K_bias) * K_mul;
        float m = (r < t) ? t : r;
        vx *= m; vy *= m; vz *= m;
    }
    (void)g; (void)b; (void)K_amb; (void)K_d0; (void)K_d1; (void)K_d2;
    // INFERRED: remaining body (billboard colour updates through vtable +0xf8,
    // flag store at +0x84) not reconstructed.
    self->lastColour.x = vx;
    self->lastColour.y = vy;
    self->lastColour.z = vz;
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

extern "C" int fn_006a0920(int a1);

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
    void* n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    l = &self->listB;
    n = (void*)fn_006a0920(4);
    l->head = n ? (*(void**)n = l, n) : 0;
    l->a = 0; l->b = 0; l->c = 0;

    self->flagB8 = flag;
    // INFERRED: the remainder (moon.jpg/sun.jpg/sun-rays.jpg loads, the sunMatl/sunRaysMatl/
    // moonMatl materials, the billboard sets and the skyNode/sunNode scene nodes) is unrecovered.
    return self;
}

// INFERRED: no native headers were available for this class, so every type
// below is a local stand-in and all callees use the fn_<addr> convention.

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

struct Level {
    void** vtbl;
    volatile long refCount;
};

struct LevelPtr {
    Level* p;
};

struct LevelArray {
    LevelPtr* data;
    int size;
};

struct Vec3 {
    float x, y, z;
};

// INFERRED: the target is a Mesh subclass constructor; layout reconstructed from offsets only.
struct MeshObj {
    void** vtbl;          // 0x00
    int    pad0[2];       // 0x04
    LevelArray levels;    // 0x0c
    char   pad1[0x84 - 0x14];
    int    kind;          // 0x84
};

// INFERRED: LevelBuilder layout from offsets: vtable at 0, level ref at 0x14, mode at 0x20.
struct LevelBuilderObj {
    void** vtbl;          // 0x00
    int   pad0[4];        // 0x04
    Level* level;         // 0x14
    int   pad1[2];        // 0x18
    int   mode;           // 0x20
    int   pad2[2];        // 0x24
};

// INFERRED: vtables of the derived mesh class and the derived level builder.
extern "C" void* g_00827154[];
extern "C" void* g_00827134[];

extern "C" int  fn_006a0920(int a1);
extern "C" void __fastcall fn_00548570(MeshObj* self, int unusedEdx);                       // RBX::RenderBase::Mesh::Mesh()
extern "C" Level* __fastcall fn_004dd2e0(Level* self, int unusedEdx, int primitive);        // Mesh::Level::Level(Primitive)
extern "C" void __fastcall fn_004dcbb0(LevelArray* self, int unusedEdx, LevelPtr* item);    // Array<RCP<Level>>::append
extern "C" void __fastcall fn_00500d80(LevelBuilderObj* self, int unusedEdx, LevelPtr* level, Vec3 size, int arg); // LevelBuilder ctor
extern "C" void __fastcall fn_00500d30(void* self, int unusedEdx, int purpose);             // LevelBuilder::build
extern "C" void __fastcall fn_0045ad90(Level* self, int unusedEdx);                         // zeroWeakPointers

static inline void releaseLevel(Level* l)
{
    if (l) {
        if (InterlockedDecrement(&l->refCount) == 0) {
            fn_0045ad90(l, 0);
            typedef void (__fastcall *DtorFn)(Level*, int, int);
            ((DtorFn)l->vtbl[0])(l, 0, 1);
        }
    }
}

extern "C" MeshObj* __fastcall fn_004fcfb0(MeshObj* self, int unusedEdx, const Vec3* size, int arg)
{
    fn_00548570(self, 0);
    self->vtbl = g_00827154;
    self->kind = 2;

    Level* lvl = 0;
    void* mem = (void*)fn_006a0920(0x28);
    if (mem)
        lvl = fn_004dd2e0((Level*)mem, 0, 5);

    LevelPtr tmp;
    tmp.p = lvl;
    if (lvl)
        InterlockedIncrement(&lvl->refCount);

    fn_004dcbb0(&self->levels, 0, &tmp);

    {
        Level* t = tmp.p;
        if (t) {
            releaseLevel(t);
        }
    }

    Vec3 sz = *size;
    LevelBuilderObj builder;
    fn_00500d80(&builder, 0, &self->levels.data[self->levels.size - 1], sz, arg);
    builder.vtbl = g_00827134;
    builder.mode = 6;
    fn_00500d30((char*)&builder + 4, 0, 0);

    releaseLevel(builder.level);
    return self;
}
