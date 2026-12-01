extern "C" char g_00826f6c[];   // INFERRED: unnamed global at 0x00826f6c in the original
struct Local_004ea2c0 {
    int f(int a, int b, int c);
};

// INFERRED: callee takes a pointer to an 8-byte output and (by stack) the string reference pair
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004ea2c0* __fastcall fn_004ea2c0(Local_004ea2c0* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826f6c);
        return self;
    }
    *(int*)self = 0;
    return self;
}

extern "C" char g_00826f74[];   // INFERRED: unnamed global at 0x00826f74 in the original
// INFERRED: the convertToValue callee takes a pointer to a local 8-byte buffer (the first two args are stored there); its real signature is StringConverter<CoordinateFrame>::convertToValue(const std::string&, CoordinateFrame&), but only the stack layout matters here.
extern "C" bool __cdecl fn_0060a2f0(int* p);

struct Local_004ea320 {
    int f(int a, int b, int c);
};

extern "C" int __fastcall fn_004ea320(Local_004ea320* self, int unusedEdx, int a, int b, int c);

extern "C" int __fastcall fn_004ea320(Local_004ea320* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826f74);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

extern "C" char g_00826f7c[];   // INFERRED: unnamed global at 0x00826f7c in the original
// INFERRED: callee is StringConverter<CoordinateFrame>::convertToValue(const std::string&, CoordinateFrame&) per the mangled comment; the real signature is unknown here, so it is declared as an extern "C" fn_ taking the output pointer (the std::string argument is passed by the caller frame).
extern "C" bool __cdecl fn_0060a2f0(int* out);

// INFERRED: unnamed target, class unknown; declared as a fastcall member helper.
struct Local_004ea380 {
    int vtbl;
};

extern "C" Local_004ea380* __fastcall fn_004ea380(Local_004ea380* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    *(int*)self = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        *(int*)self = ((int)&g_00826f7c);
        return self;
    }
    *(int*)self = 0;
    return self;
}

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
