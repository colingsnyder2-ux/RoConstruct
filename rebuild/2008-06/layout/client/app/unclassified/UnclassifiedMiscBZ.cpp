// INFERRED: layout from the disassembly offsets. Registry = singleton holding a hash bucket array
// (+4 count, +8 buckets, +0xc capacity), a mutex at +0x10 and two std::map-style trees at +0x1c / +0x3c.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree {
    int pad[6];
    TreeNode* head;
    int size;
};

struct Registry {
    int unused0;
    int count;
    void* buckets;
    int capacity;
    char mutex[12];
    Tree decals;
    Tree textures;
};

extern "C" {
void fn_004d9810();
void fn_00557330(void (*fn)(), long* flag);
void __fastcall fn_00563090(void* mutex, int unusedEdx);
void __fastcall fn_005630e0(void* mutex, int unusedEdx);
int __fastcall fn_004d8ea0(void* self, int unusedEdx);
void* fn_00508580(unsigned size, unsigned align);
void fn_00508a30(void* p, unsigned char value, unsigned count);
void __fastcall fn_004d83e0(Tree* self, int unusedEdx, TreeNode* root);
void __fastcall fn_004d8470(Tree* self, int unusedEdx, TreeNode* root);
extern Registry* g_registry_0097272c;
extern long g_registryOnce_00972744;
}

namespace {
struct Lock {
    void* m;
    explicit Lock(void* mutex) : m(mutex) { fn_00563090(m, 0); }
    ~Lock() { fn_005630e0(m, 0); }
};

void resetTree(Tree* t) {
    TreeNode* head = t->head;
    head->parent = head;
    t->size = 0;
    head->left = head;
    t->head->right = t->head;
}
}

extern "C" void fn_004db130()
{
    fn_00557330(fn_004d9810, &g_registryOnce_00972744);
    Registry* r = g_registry_0097272c;
    Lock lock(r->mutex);

    fn_004d8ea0(r, 0);
    r->capacity = 0x14;
    r->count = 0;
    r->buckets = fn_00508580(0x50, 0x10);
    fn_00508a30(r->buckets, 0, r->capacity * 4);

    fn_004d83e0(&r->decals, 0, r->decals.head->parent);
    resetTree(&r->decals);

    fn_004d8470(&r->textures, 0, r->textures.head->parent);
    resetTree(&r->textures);
}

#include <windows.h>

// INFERRED: minimal local declarations, since no headers for these types were provided.
// The names and signatures are chosen so the MSVC mangled names match the call comments.

namespace boost {
    void call_once(void (*f)(), long& flag);
}

namespace RBX {
    class GuidRegistryMutex {
    public:
        void lock();
        void unlock();
    };
}

namespace G3D {
    class System {
    public:
        static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
        static void memset(void* dst, unsigned char value, unsigned int n);
    };

    class ReferenceCountedObject {
    public:
        virtual ~ReferenceCountedObject() {}
        volatile long refCount;
        void ReferenceCountedObject_zeroWeakPointers();
    };

    class Texture : public ReferenceCountedObject {
    };
}

extern "C" G3D::Texture* fn_004ef430(unsigned int a1, unsigned int a2);

namespace G3D {
    template <class T>
    class ReferenceCountedPointer {
        T* m_p;
        void setPointer(T* p);
        friend G3D::Texture* ::fn_004ef430(unsigned int, unsigned int);
    public:
        ReferenceCountedPointer() : m_p(0) {}
        T* get() const { return m_p; }
    };
}

extern "C" int __fastcall fn_004e9890(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00500180(void* self, int unusedEdx, int a1, int a2);
extern "C" int fn_004ed6f0(void);
extern "C" void fn_004d98d0(void);  // INFERRED: one-time init callback

// INFERRED: layout of the registry singleton
struct TexRegistry {
    int pad0;
    int pad4;
    void** buckets;          // +8
    unsigned int bucketCount; // +0xc
    RBX::GuidRegistryMutex mutex; // +0x10
    char pad[0x5c - 0x11];
    int counter;             // +0x5c
};

struct TexNode {
    unsigned int hash;   // +0
    unsigned int key;    // +4
    char value[0x10];    // +8 (inner table lives here)
    TexNode* next;       // +0x18
};

extern "C" long g_0097274c;          // once flag
extern "C" TexRegistry* g_00972734;  // registry singleton pointer
extern "C" char g_00826c14[];        // INFERRED: vtable of temporary inner table

// INFERRED: temporary inner table, 10 buckets
struct TmpTable {
    void* vtbl;
    int a;
    void* buckets;
    int n;
};

struct LockGuard {
    RBX::GuidRegistryMutex* m;
    explicit LockGuard(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
    ~LockGuard() { m->unlock(); }
};

struct SlotTemp {
    void* p;
    SlotTemp() : p(0) {}
    ~SlotTemp() {}
};

static TexNode* findNode(TexRegistry* r, unsigned int key)
{
    TexNode* n = (TexNode*)r->buckets[key % r->bucketCount];
    while (n) {
        if (n->hash == key && n->key == key)
            break;
        n = n->next;
    }
    return n;
}

extern "C" G3D::Texture* fn_004ef430(unsigned int a1, unsigned int a2)
{
    boost::call_once(fn_004d98d0, g_0097274c);
    TexRegistry* reg = g_00972734;
    LockGuard guard(&reg->mutex);

    G3D::Texture* result = 0;

    if (!findNode(reg, a2)) {
        TmpTable tmp;
        tmp.vtbl = (void*)g_00826c14;
        tmp.n = 10;
        tmp.a = 0;
        tmp.buckets = G3D::System::alignedMalloc(0x28, 0x10);
        G3D::System::memset(tmp.buckets, 0, 0x28);
        fn_004e9890(reg, 0, (int)&a2, (int)&tmp);
        tmp.vtbl = (void*)g_00826c14;
        fn_004d7e30(&tmp, 0);
    }

    TexNode* node = findNode(reg, a2);
    void* table = node->value;

    if (!(fn_004e5cd0(table, 0, (int)a1) & 0xff)) {
        SlotTemp v;
        fn_004e7630(table, 0, (int)a1, (int)&v);
    }

    G3D::ReferenceCountedPointer<G3D::Texture>* slot =
        (G3D::ReferenceCountedPointer<G3D::Texture>*)fn_004e5d30(table, 0, (int)a1);

    result = slot->m_p;
    if (result == 0) {
        void* mem = (void*)fn_006a0920(0x8c);
        G3D::Texture* t = 0;
        if (mem) {
            fn_00500180(mem, 0, (int)a1, (int)a2);
            t = (G3D::Texture*)mem;
        }
        slot->setPointer(t);
        result = t;

        reg->counter++;
        if (reg->counter % 100 == 0) {
            G3D::Texture* held = slot->m_p;
            if (held)
                InterlockedIncrement(&held->refCount);
            fn_004ed6f0();
            if (held) {
                if (InterlockedDecrement(&held->refCount) == 0) {
                    held->ReferenceCountedObject_zeroWeakPointers();
                    delete held;
                }
            }
        }
    }
    return result;
}

// INFERRED: arg1 is a render-device-like object with vtable slots 0x38 (set frame) and 0x40 (draw).
// INFERRED: callees are named only by mangled symbol, so they use the fn_ convention.
struct Dev;
struct Dev {
    void** vtbl;
};

struct Pts {
    float* data; // INFERRED: array of 16-byte elements (x,y,z,w)
    int size;
};

extern "C" void* __fastcall fn_004782d0(void* self, int unusedEdx); // CoordinateFrame::CoordinateFrame()
extern "C" const void* fn_007baf10();                                // Color4::zero()

extern const float kA;   // 0x8249f8
extern const float kC;   // 0x819bac
extern const float kB;   // 0x8222f0

typedef void (__fastcall *SetFrameFn)(Dev*, int, void*);
typedef void (__fastcall *DrawFn)(Dev*, int, void*, void*, const void*);

extern "C" void __fastcall fn_00608890(Pts* self, int unusedEdx, Dev* dev)
{
    // INFERRED: one scratch block (CoordinateFrame, then per-item struct reuses it)
    float buf[16];
    void* cf = fn_004782d0(&buf[4], 0);
    ((SetFrameFn)dev->vtbl[0x38 / 4])(dev, 0, cf);

    for (int i = 0; i < self->size; ++i) {
        const float* p = self->data + i * 4;
        float x = p[0], y = p[1], z = p[2], w = p[3];
        buf[0] = 1.0f;
        buf[1] = kA;
        buf[2] = kA;
        buf[3] = kC;
        buf[4] = x;
        buf[5] = 0.0f;
        buf[6] = y;
        buf[7] = z;
        buf[8] = kB;
        buf[9] = w;
        ((DrawFn)dev->vtbl[0x40 / 4])(dev, 0, &buf[4], &buf[0], fn_007baf10());
    }
}

#include <limits>

// INFERRED: this is the static initializer for a G3D Vector3 constant
// (Vector3::inf) built from three inlined calls to G3D::inf().
// inf() holds a function-local static, which explains the repeated guard
// checks on the one guard bit at 0x96f020.
// INFERRED: the three destination floats are the x/y/z members of a global
// Vector3 at 0x973834.
extern float g_00973834;
extern float g_00973838;
extern float g_0097383c;

static inline double g3d_inf()
{
    static double i = std::numeric_limits<double>::infinity();
    return i;
}

extern "C" void fn_007f25e0()
{
    float x = (float)g3d_inf();
    float y = (float)g3d_inf();
    float z = (float)g3d_inf();
    g_00973834 = x;
    g_00973838 = y;
    g_0097383c = z;
}
