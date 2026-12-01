struct Vec3 { float x, y, z; };

// INFERRED: layout of an MSVC9 std::vector<Ogre::Vector3>: +0 unknown (passed to the insert helper), +8 allocator, +0xc first, +0x10 last, +0x14 end of storage.
struct Vec3Vector {
    int field0;
    int field4;
    char alloc;
    char pad[3];
    Vec3* first;
    Vec3* last;
    Vec3* end;
};

extern "C" void fn_004dca70(Vec3* dest, int count, const Vec3* val, void* alloc, const Vec3* valty, int tag);
extern "C" int __fastcall fn_004de100(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" void __stdcall _invalid_parameter_noinfo(void);

extern "C" void __fastcall fn_004de250(Vec3Vector* self, int unusedEdx, const Vec3* val)
{
    Vec3* first = self->first;
    Vec3* last = self->last;
    unsigned cap = first ? (unsigned)(self->end - first) : 0;
    if ((unsigned)(last - first) < cap) {
        fn_004dca70(last, 1, val, &self->alloc, val, 0);
        self->last = last + 1;
        return;
    }
    if (first > last)
        _invalid_parameter_noinfo();
    int tmp[2];
    fn_004de100(self, 0, (int)tmp, self->field0, (int)last, (int)val);
}

// INFERRED: draft only. Types and the control flow of the face-quad builder are guessed from the disassembly.
#include <stdlib.h>

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Rect2D { float x0, y0, x1, y1; };
struct IntArray { unsigned* data; int num; int cap; };   // G3D::Array<unsigned>
struct MeshData { int pad[3]; IntArray indices; };       // INFERRED: array lives at +0xc

extern "C" Vector3* __cdecl fn_005ec1a0(Vector3* out, const Vector3* in);
extern "C" unsigned __cdecl fn_00548000(const Vector3* pos, const Vector3* normal, const Vector2* uv, bool flag);
extern "C" Vector2* __fastcall fn_005185d0(Rect2D* self, int unusedEdx, Vector2* ret);
extern "C" void __fastcall fn_004dc6a0(IntArray* self, int unusedEdx, const unsigned* a, const unsigned* b, const unsigned* c, const unsigned* d);

static float s_jitter[4];
static bool s_jitterInit;

static inline float absf(float v) { return v < 0 ? -v : v; }

extern "C" void __cdecl fn_004de360(const Vector3* size, float depth, int face, float step,
                                    MeshData** mesh, unsigned* outVerts)
{
    Vector3 obj;
    fn_005ec1a0(&obj, size);
    float ax = absf(obj.x), ay = absf(obj.y), az = absf(obj.z);
    float rx = depth - ax, ry = depth - ay, rz = depth - az;
    (void)rx; (void)ry; (void)rz; (void)step;

    face &= 7;
    Vector3 uvw = { 0, 0, 0 };
    Vector3 nrm = { 0, 0, 1 };
    Vector2 uv = { 0, 0 };
    Rect2D rect = { 0, 0, 1, 1 };
    Vector2 origin;
    fn_005185d0(&rect, 0, &origin);

    if (!s_jitterInit) {
        s_jitterInit = true;
        s_jitter[0] = (float)rand() * (1.0f / 32768.0f);
        s_jitter[1] = (float)rand() * (1.0f / 32768.0f);
    }

    Vector3 p0, p1, p2, p3;
    fn_005ec1a0(&p0, &uvw);
    unsigned v0 = fn_00548000(&p0, &nrm, &uv, true);
    fn_005ec1a0(&p1, &uvw);
    unsigned v1 = fn_00548000(&p1, &nrm, &uv, true);
    fn_005ec1a0(&p2, &uvw);
    unsigned v2 = fn_00548000(&p2, &nrm, &uv, true);
    fn_005ec1a0(&p3, &uvw);
    unsigned v3 = fn_00548000(&p3, &nrm, &uv, true);

    fn_004dc6a0(&(*mesh)->indices, 0, &v0, &v1, &v2, &v3);
    outVerts[0] = v0;
    outVerts[1] = v1;
    outVerts[2] = v2;
    outVerts[3] = v3;
}

// INFERRED: no class header was provided, so the types below are local stand-ins.
// Layout and cast types are guessed from the disassembly. Not compiled or diffed.

struct Vector3;
struct Texture { virtual ~Texture() {} };      // INFERRED: ReferenceCountedPointer<Texture> target
struct BrickMeshBase { virtual ~BrickMeshBase() {} };   // INFERRED: RTTI source type at 0x9413f4
struct BrickMeshDerived : BrickMeshBase {};             // INFERRED: RTTI target type at 0x941418

struct TexturePtr {                            // INFERRED: G3D::ReferenceCountedPointer<Texture>
    Texture* p;
    void setPointer(Texture* t);               // 0x598fa0
};

extern "C" void* fn_006a0920(int a1);          // operator new, 0x88 bytes
extern "C" int __fastcall fn_004e3720(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e53c0(void* self, int unusedEdx, const Vector3* v,
                                        int a, int b, int c, int d, int e, float f); // BrickMesh ctor

extern bool g_flagA;     // 0x9413c0
extern float g_scratch;  // 0x972758
extern bool g_scratchB;  // 0x97275c

extern "C" TexturePtr* fn_004e54e0(TexturePtr* out, const Vector3* v,
                                   int a, int b, int c, int d, int e, float f)
{
    out->p = 0;
    g_scratchB = false;
    if (g_flagA) {
        g_scratch = 1.0f;   // INFERRED: constant at 0x826e80
        void* mem = fn_006a0920(0x88);
        void* obj = mem ? fn_004e53c0(mem, 0, v, a, b, c, d, e, f) : 0;
        out->setPointer((Texture*)obj);
        g_scratch = 0.0f;
        g_scratchB = true;
        BrickMeshDerived* d2 = dynamic_cast<BrickMeshDerived*>((BrickMeshBase*)out->p);
        fn_004e3720(d2, 0);
        g_scratchB = false;
        return out;
    }
    g_scratch = 0.0f;
    void* mem = fn_006a0920(0x88);
    void* obj = mem ? fn_004e53c0(mem, 0, v, a, b, c, d, e, f) : 0;
    out->setPointer((Texture*)obj);
    return out;
}

// INFERRED: callee 0x598fa0 is ReferenceCountedPointer<Texture>::setPointer (thiscall, 1 arg, ret void).
// Target is a thiscall wrapper that forwards its arg and returns this.
struct FakeTexturePtr;

extern "C" void __fastcall fn_00598fa0(FakeTexturePtr* self, int unusedEdx, void* tex);

extern "C" FakeTexturePtr* __fastcall fn_004dc4e0(FakeTexturePtr* self, int unusedEdx, void* tex)
{
    fn_00598fa0(self, 0, tex);
    return self;
}

// INFERRED: std::map<Key,...> lower_bound over an MSVC red-black tree; layout from the disassembly.
struct Key {
    float x, y, z;
    unsigned int a;
    int b;
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    Key key;
    char pad[0x35 - 0x24];
    char isnil;
};

struct Tree {
    char pad[0x18];
    TreeNode* head;
};

static inline bool nodeLess(const Key& n, const Key& k)
{
    if (n.x < k.x) return true;
    if (k.x < n.x) return false;
    if (n.y < k.y) return true;
    if (k.y < n.y) return false;
    if (n.z < k.z) return true;
    if (k.z < n.z) return false;
    if (n.a < k.a) return true;
    if (n.a > k.a) return false;
    return n.b < k.b;
}

extern "C" TreeNode* __fastcall fn_004dc590(Tree* self, int unusedEdx, const Key* key)
{
    TreeNode* result = self->head;
    TreeNode* node = result->parent;
    while (!node->isnil) {
        if (nodeLess(node->key, *key)) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}

// INFERRED: disassembly shows a cdecl 3-pointer-arg thunk (std::copy_backward<Vector3*,Vector3*>)
// forwarding to _Copy_backward_opt(first, last, dest, dest, dest, tag). Naming follows fn_<addr> convention.
namespace Ogre { class Vector3; }

extern "C" Ogre::Vector3* fn_0067f1d0(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest,
                                      Ogre::Vector3* destA, Ogre::Vector3* destB, char tag);

extern "C" Ogre::Vector3* fn_004dcd60(Ogre::Vector3* first, Ogre::Vector3* last, Ogre::Vector3* dest)
{
    char tag = 0;
    return fn_0067f1d0(first, last, dest, dest, dest, tag);
}

namespace Ogre {
struct Vector3 {
    float x, y, z;
};
}

// INFERRED: empty tag struct passed by value (std::_Scalar_ptr_iterator_tag style)
struct UninitCopyTag {};

// INFERRED: std::_Uninit_copy<const Vector3*, Vector3*, allocator<Vector3>> argument layout from the push sequence
extern "C" Ogre::Vector3* __cdecl fn_004dc670(const Ogre::Vector3* first,
                                              const Ogre::Vector3* last,
                                              Ogre::Vector3* dest,
                                              void* alloc,
                                              Ogre::Vector3* dest2,
                                              UninitCopyTag tag);

// INFERRED: object is a vector-like container with its allocator at offset 8
extern "C" Ogre::Vector3* __fastcall fn_004dd7a0(void* self, int unusedEdx,
                                                 const Ogre::Vector3* first,
                                                 const Ogre::Vector3* last,
                                                 Ogre::Vector3* dest)
{
    UninitCopyTag tag;
    return fn_004dc670(first, last, dest, (char*)self + 8, dest, tag);
}
