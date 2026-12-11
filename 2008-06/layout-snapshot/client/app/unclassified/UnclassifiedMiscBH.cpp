#include <new>
#include <string>

// INFERRED: global string object at 0x97dc3c
extern char g_0097dc3c[];

// INFERRED: destructor thunk registered with atexit
extern "C" void fn_008015a0(void);

extern "C" int __cdecl atexit(void (__cdecl *)(void));

extern "C" void fn_007f9100(void)
{
    new (g_0097dc3c) std::string("RbxSceneManager"); // real std::string(const char*) ctor (msvcp import)
    atexit(fn_008015a0);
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

// INFERRED: no headers were available, so the types below are minimal local stand-ins.
namespace Ogre {
    class Matrix4 {
    public:
        float m[4][4];
        __declspec(dllimport) static const Matrix4 IDENTITY;
    };
}

// INFERRED: the class and argument types are unknown; members are reached by raw offset.
struct Renderer;
struct StateArg;

typedef void (__stdcall *SetMatrixFn)(const Ogre::Matrix4* m);
typedef void (__stdcall *MulMatrixFn)(const Ogre::Matrix4* a, Ogre::Matrix4* out, int flag);
typedef void (__stdcall *ApplyMatrixFn)(Ogre::Matrix4* m);

extern "C" void __fastcall fn_0068c410(Renderer* self, int unusedEdx, StateArg* arg)
{
    char* s = reinterpret_cast<char*>(self);
    char* a = reinterpret_cast<char*>(arg);
    Ogre::Matrix4 tmp;

    if (a[0x26]) {
        // INFERRED: device object at this+0x34 exposes a vtable; slot 0x68 sets a matrix
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        // INFERRED: thiscall with one stack arg; callee pops it
        reinterpret_cast<SetMatrixFn>(vt[0x68 / 4])(&Ogre::Matrix4::IDENTITY);
        s[0x41d8] = 1;
    }
    if (a[0x25]) {
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<MulMatrixFn>(vt[0x110 / 4])(&Ogre::Matrix4::IDENTITY, &tmp, 0);
        dev = *reinterpret_cast<void**>(s + 0x34);
        vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<ApplyMatrixFn>(vt[0x6c / 4])(&tmp);
        s[0x41d9] = 1;
    }
}

namespace Ogre {
class Matrix4;
class __declspec(dllimport) Camera {
public:
    const Matrix4& getViewMatrix(bool) const;
};
}

#define P4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

// INFERRED: vtable layout from slot offsets 0x68/0x6c (sink) and 0x148 (camera); padding slots unused
struct ViewSink {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f)
    virtual void padg(); virtual void padh();
    virtual void setViewMatrix(const Ogre::Matrix4* m);
    virtual void setSecond(const void* p);
};

struct CameraV {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f) P4(g) P4(h) P4(i) P4(j)
    P4(k) P4(l) P4(m) P4(n) P4(o) P4(p) P4(q) P4(r) P4(s)
    virtual void padt(); virtual void padu();
    virtual const void* getSecond();
};

// INFERRED: layout from disassembly
struct ViewOwner {
    char pad0[0x34];
    ViewSink* sink;
    char pad1[0xb8 - 0x38];
    Ogre::Camera* camera;
    char pad2[0x41d8 - 0xbc];
    bool dirtyView;
    bool dirtySecond;
};

extern "C" void __fastcall fn_0068c480(ViewOwner* self, int unusedEdx)
{
    if (self->dirtyView) {
        self->sink->setViewMatrix(&self->camera->getViewMatrix(true));
        self->dirtyView = false;
    }
    if (self->dirtySecond) {
        self->sink->setSecond(((CameraV*)self->camera)->getSecond());
        self->dirtySecond = false;
    }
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
    // Enumerators copied from OgreBlendMode.h so the imports mangle as the binary's W4SceneBlendType / W4SceneBlendFactor.
    enum SceneBlendType { SBT_TRANSPARENT_ALPHA, SBT_TRANSPARENT_COLOUR, SBT_ADD, SBT_MODULATE, SBT_REPLACE };
    enum SceneBlendFactor { SBF_ONE, SBF_ZERO, SBF_DEST_COLOUR, SBF_SOURCE_COLOUR, SBF_ONE_MINUS_DEST_COLOUR,
                            SBF_ONE_MINUS_SOURCE_COLOUR, SBF_DEST_ALPHA, SBF_SOURCE_ALPHA, SBF_ONE_MINUS_DEST_ALPHA,
                            SBF_ONE_MINUS_SOURCE_ALPHA };
    class Material {
    public:
        __declspec(dllimport) void setSceneBlending(SceneBlendFactor src, SceneBlendFactor dst);
        __declspec(dllimport) void setSceneBlending(SceneBlendType type);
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
                    mat->setSceneBlending(Ogre::SBF_ONE_MINUS_DEST_COLOUR, Ogre::SBF_ZERO);
                }
            } else {
                for (int i = 0; i < 3; ++i) {
                    Ogre::MaterialManager& mm = Ogre::MaterialManager::getSingleton();
                    Ogre::MaterialPtr mat(mm.getByName(mesh->getSubMesh((unsigned short)i)->getMaterialName()));
                    mat->setSceneBlending(Ogre::SBT_REPLACE);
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
