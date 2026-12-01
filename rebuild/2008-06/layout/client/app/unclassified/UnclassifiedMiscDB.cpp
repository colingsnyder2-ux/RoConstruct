extern "C" char g_00826eb0[];   // INFERRED: unnamed global at 0x00826eb0 in the original
#include <string>

// INFERRED: the callee takes the std::string by const reference plus the output
// pointer; the disassembly pushes one stack arg (&local) with the string
// reference carried in the stack slot as the 3rd argument.
struct Local_004e9ee0 {
    int vtbl;
    int pad;
    int val[2];
};

extern "C" bool __cdecl fn_0060a2f0(int* out);

extern "C" Local_004e9ee0* __fastcall fn_004e9ee0(Local_004e9ee0* self, int unusedEdx, int a, int b, int c)
{
    int local[2];
    local[0] = a;
    local[1] = b;
    self->vtbl = 0;
    if (!fn_0060a2f0(local)) {
        int* p = (int*)((char*)self + 8);
        if (p) {
            p[0] = local[0];
            p[1] = local[1];
        }
        self->vtbl = ((int)&g_00826eb0);
        return self;
    }
    self->vtbl = 0;
    return self;
}

struct S {
    int f(int a, int b, int c);
};

// StringConverter<CoordinateFrame>::convertToValue
extern "C" bool __cdecl fn_0060a2f0(int* p);

// INFERRED: the value stored at offset 0 is the address of an unknown global (likely a vtable)
extern "C" char g_00826eb8;

// INFERRED: unnamed target, so it is defined as the fixed-name extern "C" __fastcall function
extern "C" int __fastcall fn_004e9f40(S* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = (int)&g_00826eb8;
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

extern "C" char g_00826f64[];   // INFERRED: unnamed global at 0x00826f64 in the original
struct Local_004ea260 {
    int f(int a, int b, int c);
};

// INFERRED: convertToValue(const std::string&, CoordinateFrame&) analog; first stack arg is passed through a local 2-dword block
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" int __fastcall fn_004ea260(Local_004ea260* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826f64);
        return (int)self;
    }
    *(int*)self = 0;
    return (int)self;
}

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
