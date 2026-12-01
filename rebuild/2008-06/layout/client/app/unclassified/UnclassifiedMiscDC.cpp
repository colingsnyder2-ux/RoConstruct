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

// INFERRED: no headers were available, so every type below is reconstructed from the
// disassembly's field offsets. It is a best-effort reconstruction, not a verified match.
#include <windows.h>

namespace RBX {
    // INFERRED: mutex embedded at registry+0x10, lock()/unlock() are thiscall members
    class GuidRegistryMutex {
    public:
        void lock();
        void unlock();
    };
}

namespace boost {
    void call_once(void (*f)(), long& flag);
}

extern "C" void fn_004d97b0();
extern "C" long g_data_00972740;

extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004d7240(void* self, int unusedEdx);
extern "C" void __fastcall fn_00438770(void* self, int unusedEdx);

// INFERRED: intrusive ref-counted state block (refcount at +4, node list at +8)
struct StateNode {
    struct Obj { void** vtbl; }* obj;   // object destroyed through vtable slot 1
    StateNode* next;
};
struct StateBlock {
    void** vtbl;                        // slot 0 = deleting destructor
    volatile LONG refs;
    StateNode* list;
};

struct HashNode {
    char pad0[8];
    int  innerPad;                      // +8 (container id of the inner hash)
    char pad1[4];
    HashNode** innerBuckets;            // +0x10
    int  innerSize;                     // +0x14
};

struct HashIter {
    int idx;
    void* cur;
    void* owner;
    int size;
    void** buckets;
    bool atEnd;
};

struct Registry {
    char pad0[8];
    void** buckets;                     // +8
    int size;                           // +0xc
    RBX::GuidRegistryMutex mutex;       // +0x10
    char pad1[0x1c - 0x11];
    void* proxy1;                       // +0x1c
    char pad2[0x34 - 0x20];
    void** head1;                       // +0x34
    char pad3[0x3c - 0x38];
    void* proxy2;                       // +0x3c
    char pad4[0x54 - 0x40];
    void** head2;                       // +0x54
};

struct TreeIter {
    void* proxy;
    void* node;
};

static void releaseState(StateBlock** slot)
{
    StateBlock* p = *slot;
    if (p) {
        if (InterlockedDecrement(&p->refs) == 0) {
            StateNode* n = p->list;
            while (n) {
                // call virtual slot 1 of the held object
                typedef void (__fastcall *Fn)(void*, int);
                ((Fn)n->obj->vtbl[1])(n->obj, 0);
                StateNode* cur = n;
                n = n->next;
                operator delete(cur);
            }
            if (p) {
                typedef void (__fastcall *Dtor)(void*, int, int);
                ((Dtor)p->vtbl[0])(p, 0, 1);
            }
        }
        *slot = 0;
    }
}

static void beginIter(HashIter& it, void* owner, int size, void** buckets)
{
    it.owner = owner;
    it.size = size;
    it.buckets = buckets;
    it.idx = 0;
    it.cur = 0;
    it.atEnd = false;
    if (size == 0) {
        it.atEnd = true;
        return;
    }
    it.cur = buckets[0];
    if (!it.cur) {
        int i = 0;
        for (;;) {
            ++i;
            if (i >= size) {
                it.idx = i;
                it.atEnd = true;
                break;
            }
            if (buckets[i]) {
                it.cur = buckets[i];
                it.idx = i;
                break;
            }
        }
    }
}

namespace {
struct ScopedLock {
    RBX::GuidRegistryMutex* m;
    bool locked;
    explicit ScopedLock(RBX::GuidRegistryMutex* mm) : m(mm), locked(false) { m->lock(); locked = true; }
    ~ScopedLock() { if (locked) m->unlock(); }
};
}

extern "C" void fn_004ece90()
{
    boost::call_once(fn_004d97b0, g_data_00972740);

    extern Registry* g_data_00972728;
    Registry* reg = g_data_00972728;

    ScopedLock lock(&reg->mutex);

    HashIter outer;
    beginIter(outer, reg, reg->size, reg->buckets);

    while (!outer.atEnd) {
        HashNode* node = (HashNode*)outer.cur;
        HashIter inner;
        beginIter(inner, (char*)node + 8, node->innerSize, (void**)node->innerBuckets);

        while (!inner.atEnd) {
            char* e = (char*)inner.cur;
            StateBlock** slot = (StateBlock**)(e + 0x10);
            if (*slot && (*slot)->refs == 1) {
                releaseState(slot);
            }
            char tmp[16];
            fn_004e6cf0(&inner, 0, (int)tmp, 0);
        }
        char tmp2[16];
        fn_004e6c90(&outer, 0, (int)tmp2, 0);
    }

    // first tree: value pointer at node+0x1c
    {
        TreeIter it;
        it.proxy = reg->proxy1;
        it.node = *(void**)reg->head1;
        while (it.node != (void*)reg->head1) {
            StateBlock** slot = (StateBlock**)((char*)it.node + 0x1c);
            if (*slot && (*slot)->refs == 1) {
                releaseState(slot);
            }
            fn_004d7240(&it, 0);
        }
    }

    // second tree: value pointer at node+0x24
    {
        TreeIter it;
        it.proxy = reg->proxy2;
        it.node = *(void**)reg->head2;
        while (it.node != (void*)reg->head2) {
            StateBlock** slot = (StateBlock**)((char*)it.node + 0x24);
            if (*slot && (*slot)->refs == 1) {
                releaseState(slot);
            }
            fn_00438770(&it, 0);
        }
    }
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
