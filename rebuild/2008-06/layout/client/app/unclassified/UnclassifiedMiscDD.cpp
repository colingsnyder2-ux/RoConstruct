// INFERRED: layouts guessed from the disassembly; the registry is a singleton with a mutex
// at +0x10, a hash container at +8/+0xc, and two std::map-like trees at +0x34 and +0x54.
#include <windows.h>

extern "C" int __fastcall fn_004e6c30(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
extern "C" void fn_00557330(void (*once)(), long* flag);
extern "C" void __fastcall fn_00563090(void* mutex);
extern "C" void __fastcall fn_005630e0(void* mutex);
extern "C" void fn_004d9750();

struct RefBase { virtual void destroy(int del) = 0; };
struct RefNode { RefBase* obj; RefNode* next; };
struct RefCount { void* vt; long count; RefNode* nodes; };

static void releaseRef(RefCount** slot)
{
    RefCount* rc = *slot;
    if (!rc) return;
    if (rc->count != 1) { *slot = 0; return; }
    if (InterlockedDecrement(&rc->count) == 0) {
        RefNode* n = rc->nodes;
        while (n) {
            RefNode* cur = n;
            cur->obj->destroy(0);
            n = n->next;
            operator delete(cur);
        }
        (*(void (**)(RefCount*, int))(*(void***)rc))(rc, 1);
    }
    *slot = 0;
}

struct TreeNode {
    TreeNode* left; TreeNode* parent; TreeNode* right;
};

struct Registry {
    char pad0[8];
    void** buckets;      // +8
    int bucketCount;     // +0xc
    char mutex[0x10];    // +0x10 (lock object)
};

extern Registry* g_registry;   // 0x972724
extern long g_registryOnce;    // 0x97273c

extern "C" void fn_004ec220()
{
    fn_00557330(fn_004d9750, &g_registryOnce);
    Registry* r = g_registry;
    fn_00563090((char*)r + 0x10);

    void** buckets = r->buckets;
    int count = r->bucketCount;
    for (int i = 0; i < count; ++i) {
        char* entry = (char*)buckets[i];
        if (!entry) continue;
        RefCount** slots = (RefCount**)(entry + 0x10);
        for (int k = 0; k < 4; ++k)
            releaseRef(&slots[k]);
    }

    TreeNode* head = *(TreeNode**)((char*)r + 0x34);
    for (TreeNode* n = head->left; n != head; n = n->right)
        releaseRef((RefCount**)((char*)n + 0x1c));

    head = *(TreeNode**)((char*)r + 0x54);
    for (TreeNode* n = head->left; n != head; n = n->right)
        releaseRef((RefCount**)((char*)n + 0x24));

    fn_005630e0((char*)r + 0x10);
}

#include <map>

// INFERRED: the layouts below are reconstructed from the disassembly offsets only.
// This is a best-effort approximation; the real class names are unknown.

namespace RBX {
    class GuidRegistryMutex {
    public:
        void lock();
        void unlock();
    };
}

namespace boost {
    void call_once(void (*f)(), long& flag);
}

// INFERRED: callback list node, vtable at +0, next at +4
struct CbNode {
    virtual void slot0();
    virtual void destroyPayload();
    CbNode* next;
};

// INFERRED: counted block, vtable at +0, refcount at +4, callback list at +8
struct Counted {
    virtual void deletingDtor(int flags);
    volatile LONG refs;
    CbNode* list;
};

// INFERRED: hand-rolled hash container header: buckets at +8, count at +0xc
struct HashEntry {
    HashEntry* pad0;
    HashEntry* pad1;
    void* inner[1]; // placeholder (not used directly)
};

struct InnerEntry {
    char pad[0x10];
    Counted* value; // +0x10
};

struct InnerTable {
    int pad[2];
    InnerEntry** buckets; // +8
    int count;            // +0xc
};

struct OuterEntry {
    char pad[8];
    InnerTable inner; // +8
};

struct Key12 {
    int a, b, c;
    bool operator<(const Key12& o) const {
        if (a != o.a) return a < o.a;
        if (b != o.b) return b < o.b;
        return c < o.c;
    }
};

struct Key20 {
    int a, b, c, d, e;
    bool operator<(const Key20& o) const {
        if (a != o.a) return a < o.a;
        if (b != o.b) return b < o.b;
        if (c != o.c) return c < o.c;
        if (d != o.d) return d < o.d;
        return e < o.e;
    }
};

struct GuidRegistry {
    int pad0[2];
    OuterEntry** buckets;           // +8
    int bucketCount;                // +0xc
    RBX::GuidRegistryMutex mutex;   // +0x10
    std::map<Key12, Counted*> mapA;
    std::map<Key20, Counted*> mapB;
};

extern "C" GuidRegistry* g_guidRegistry_00972730;
extern "C" long g_onceFlag_00972748;
extern "C" void fn_004d9870();

static void releaseIfUnique(Counted*& p)
{
    if (p && p->refs == 1) {
        if (InterlockedDecrement(&p->refs) == 0) {
            CbNode* n = p->list;
            while (n) {
                n->destroyPayload();
                CbNode* cur = n;
                n = n->next;
                ::operator delete(cur);
            }
            if (p)
                p->deletingDtor(1);
        }
        p = 0;
    }
}

struct LockGuard {
    RBX::GuidRegistryMutex* m;
    explicit LockGuard(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
    ~LockGuard() { m->unlock(); }
};

extern "C" void fn_004eca60()
{
    boost::call_once(fn_004d9870, g_onceFlag_00972748);
    GuidRegistry* reg = g_guidRegistry_00972730;

    LockGuard guard(&reg->mutex);

    for (int i = 0; i < reg->bucketCount; ++i) {
        OuterEntry* oe = reg->buckets[i];
        if (!oe)
            continue;
        InnerTable& t = oe->inner;
        for (int j = 0; j < t.count; ++j) {
            InnerEntry* ie = t.buckets[j];
            if (!ie)
                continue;
            releaseIfUnique(ie->value);
        }
    }

    for (std::map<Key12, Counted*>::iterator it = reg->mapA.begin(); it != reg->mapA.end(); ++it) {
        releaseIfUnique(it->second);
    }

    for (std::map<Key20, Counted*>::iterator it = reg->mapB.begin(); it != reg->mapB.end(); ++it) {
        releaseIfUnique(it->second);
    }
}

extern "C" char g_00826c1c[];   // INFERRED: unnamed global at 0x00826c1c in the original
#include "G3D/System.h"

// INFERRED: callee only receives ecx; the original never sets edx before this call
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: layout from the disassembly; the node/table types are local helpers
struct Local_004d8ff0Node {
    unsigned char pad[8];
    void* vtable;            // +8, payload start
    unsigned char data[12];
    Local_004d8ff0Node* next; // +0x18
};

struct Local_004d8ff0Table {
    unsigned int field0;
    int size;
    Local_004d8ff0Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8ff0(Local_004d8ff0Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8ff0Node* node = self->buckets[i];
        while (node) {
            Local_004d8ff0Node* next = node->next;
            node->vtable = (void*)((int)&g_00826c1c);
            fn_004d7e30(&node->vtable);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->bucketCount = 0;
    self->size = 0;
}

// INFERRED: layouts below are guesses from the disassembly. This draft is not byte-matched.
// INFERRED: singleton at 0x972734 built by call_once(0x4d98d0, flag 0x97274c).
// INFERRED: the singleton holds a hash table of nodes and two std::map members. Each node has a
// refcounted slot that is released while iterating.

struct RefCounted {
    virtual void* destroyNode() = 0;
    virtual void destroy(int del) = 0;
};

struct GuidRegistryMutex {
    void lock();
    void unlock();
};

namespace boost { void call_once(void (*fn)(), long& flag); }

extern "C" void fn_004d98d0();
extern long g_guidOnceFlag;      // 0x97274c
extern char* g_guidRegistry;     // 0x972734
extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);

extern "C" void fn_004ed6f0()
{
    boost::call_once(fn_004d98d0, g_guidOnceFlag);
    char* reg = g_guidRegistry;
    GuidRegistryMutex* m = (GuidRegistryMutex*)(reg + 0x10);
    m->lock();

    // INFERRED: outer iteration over the buckets at reg+8, count at reg+0xc;
    // per node the inner slots are released via fn_004e6cf0/fn_004e6c90 helpers.
    int count = *(int*)(reg + 0xc);
    void** buckets = *(void***)(reg + 8);
    for (int i = 0; i < count; ++i) {
        char* node = (char*)buckets[i];
        if (!node)
            continue;
        int zero = 0;
        fn_004e6cf0(node + 8, 0, (int)&zero, 0);
    }
    fn_004e6c90(reg, 0, 0, 0);

    m->unlock();
}

// INFERRED: opaque types; singleton cache with mutex at +0x10 and map at +0x3c
struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };
struct Key { Vec3 v; int normalId; Vec2 uv; };

extern "C" void fn_004d9750();
extern "C" void fn_00557330(void (*f)(), long* flag);
extern "C" int __fastcall fn_004e8720(void* self, int unusedEdx, int a1, int a2);
extern "C" void* __fastcall fn_004ea000(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" void* __fastcall fn_004f4b20(void* self, int unusedEdx, Vec3* v, int n, Vec2* uv);
extern "C" void __fastcall fn_00563090(void* self);
extern "C" void __fastcall fn_005630e0(void* self);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void* fn_00972724_ptr;
extern long g_once_flag_00972738;

struct Cache { char pad[0x10]; char mutex[0x2c]; char map[1]; };
extern Cache* g_cache_00972724;

extern "C" void* fn_004edeb0(Vec3* v, int normalId, Vec2* uv)
{
    fn_00557330(fn_004d9750, &g_once_flag_00972738);
    Cache* c = g_cache_00972724;
    void* mtx = (char*)c + 0x10;
    fn_00563090(mtx);

    Key key;
    key.v = *v;
    key.normalId = normalId;
    key.uv.x = uv->x;
    key.uv.y = uv->y;

    char* map = (char*)c + 0x3c;
    int it[2];
    fn_004e8720(map, 0, (int)it, (int)&key);

    void* result;
    if (it[1] == *(int*)(map + 0x18)) {
        void* mem = fn_006a0920(0, 0, 0x8c);
        result = mem ? fn_004f4b20(mem, 0, v, normalId, uv) : 0;
        void* slot = fn_004ea000(map, 0, (int)&key);
        fn_00598fa0(slot, 0, result);
    } else {
        result = *(void**)(it[1] + 0x24);
    }
    fn_005630e0(mtx);
    return result;
}
