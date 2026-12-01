// INFERRED: partial, unverified draft. Layout and iterator types come from the disassembly only. I did not compile or diff it.
#include <windows.h>

extern "C" void fn_00557330(void (*once)(), long* flag);   // boost::call_once
extern "C" void fn_004d9930();
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);   // GuidRegistryMutex::lock
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);   // GuidRegistryMutex::unlock
extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);

// INFERRED: refcounted holder whose slot is cleared when its count is 1
struct RefBase {
    virtual void destroy(int del) = 0;
    int pad;
    int count;
    struct Node* nodes;
};
struct Node {
    struct Dtor { virtual void v0(); virtual void release(); }* obj;
    Node* next;
};

struct Registry {
    int pad0[2];
    void** buckets;   // +8
    int nbuckets;     // +0xc
    char mutex[1];    // +0x10
};

extern "C" Registry* g_00972738;
extern "C" long g_00972750;

static void releaseSlot(void** slot)
{
    if (!*slot)
        return;
    int* rc = (int*)((char*)*slot + 4);
    if (*rc != 1)
        return;
    if (InterlockedDecrement((volatile LONG*)rc) == 0) {
        Node* n = ((RefBase*)*slot)->nodes;
        while (n) {
            n->obj->release();
            Node* next = n->next;
            operator delete(n);
            n = next;
        }
        if (*slot)
            ((RefBase*)*slot)->destroy(1);
    }
    *slot = 0;
}

extern "C" void fn_004ec630()
{
    fn_00557330(fn_004d9930, &g_00972750);
    Registry* reg = g_00972738;
    fn_00563090(reg->mutex, 0);

    for (int i = 0; i < reg->nbuckets; ++i) {
        char* e = (char*)reg->buckets[i];
        if (!e)
            continue;
        // INFERRED: inner hash table at e+8; each node's slot at +0x10 is released
        void** inner = *(void***)(e + 0x10);
        int n = *(int*)(e + 0x14);
        for (int j = 0; j < n; ++j) {
            char* ie = (char*)inner[j];
            if (ie)
                releaseSlot((void**)(ie + 0x10));
        }
    }
    // INFERRED: remaining +0x1c / +0x34 map walks release slots at +0x1c / +0x24
    fn_005630e0(reg->mutex, 0);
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

// INFERRED: no headers were provided, so every type below is declared locally to match the disassembly offsets.

namespace RBX {
class GuidRegistryMutex {
public:
    void lock();
    void unlock();
private:
    char pad[12];
};
}

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

namespace boost {
void call_once(void (*f)(), long& flag);
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

// INFERRED: std::map-like tree layout; the head pointer is at +0x18 and the size at +0x1c.
struct TreeMap {
    char pad[0x18];
    TreeNode* head;
    unsigned int size;
};

// INFERRED: the singleton object whose address is stored at 0x972728.
struct GuidRegistryLike {
    int pad0;
    int f4;
    void* buffer;
    int capacity;
    RBX::GuidRegistryMutex mutex;
    TreeMap mapA;   // +0x1c
    TreeMap mapB;   // +0x3c
};

extern "C" void fn_004d97b0();
extern "C" int __fastcall fn_004d8e30(void* self, int unusedEdx);
// _Tree::_Erase(node), __thiscall
extern "C" void __fastcall fn_004d83e0(void* self, int unusedEdx, TreeNode* node);
extern "C" void __fastcall fn_004d8470(void* self, int unusedEdx, TreeNode* node);

// INFERRED: globals at fixed addresses, named by address.
extern "C" long g_00972740;
extern "C" GuidRegistryLike* g_00972728;

namespace {
struct ScopedMutexLock {
    RBX::GuidRegistryMutex* m;
    explicit ScopedMutexLock(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
    ~ScopedMutexLock() { m->unlock(); }
};
}

extern "C" void fn_004db040()
{
    boost::call_once(fn_004d97b0, g_00972740);
    GuidRegistryLike* reg = g_00972728;

    ScopedMutexLock guard(&reg->mutex);

    fn_004d8e30(reg, 0);
    reg->capacity = 0x14;
    reg->f4 = 0;
    reg->buffer = G3D::System::alignedMalloc(0x50, 0x10);
    G3D::System::memset(reg->buffer, 0, reg->capacity * 4);

    TreeMap* a = &reg->mapA;
    fn_004d83e0(a, 0, a->head->parent);
    a->head->parent = a->head;
    a->size = 0;
    a->head->left = a->head;
    a->head->right = a->head;

    TreeMap* b = &reg->mapB;
    fn_004d8470(b, 0, b->head->parent);
    b->head->parent = b->head;
    b->size = 0;
    b->head->left = b->head;
    b->head->right = b->head;
}

// INFERRED: WedgeMesh factory with a (size, NormalId) keyed cache behind a mutex.
// All types are guesses; no authentic headers were provided.

struct Vec3 { float x, y, z; };

extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
extern "C" void fn_00557330(void (*fn)(), long* flag);
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f78d0(void* self, int unusedEdx, const Vec3* size, int normalId);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void fn_004d9930();

extern long g_wedgeOnce;      // INFERRED: 0x972750 call_once flag
extern char* g_wedgeRegistry; // INFERRED: 0x972738 singleton

struct WedgeKey { float x, y, z; int id; };

extern "C" void* fn_004ee250(const Vec3* size, int normalId)
{
    fn_00557330(fn_004d9930, &g_wedgeOnce);
    char* reg = g_wedgeRegistry;
    void* mutex = reg + 0x10;
    char* map = reg + 0x1c;
    fn_00563090(mutex, 0);

    WedgeKey key;
    key.x = size->x;
    key.y = size->y;
    key.z = size->z;
    key.id = normalId;

    char* found;
    fn_004e8690(map, 0, (int)&found, (int)&key);
    char* end = *(char**)(map + 0x18);

    void* result;
    if (found == end) {
        void* mem = (void*)fn_006a0920(0, 0, 0x8c);
        result = mem ? fn_004f78d0(mem, 0, size, normalId) : 0;
        int slot = fn_004ea140(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, result);
    } else {
        result = *(void**)(found + 0x1c);
    }
    fn_005630e0(mutex, 0);
    return result;
}
