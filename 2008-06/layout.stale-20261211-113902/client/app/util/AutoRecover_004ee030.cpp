// INFERRED: simplified recovery; registry layout and helper types guessed from the disassembly.
extern "C" int __fastcall fn_004e9210(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_006a0920(int a1);
extern "C" int fn_004ec630(void);
extern "C" void __fastcall fn_004f7780(void* self, int unusedEdx, int a1, int a2);
extern "C" void fn_00557330(void (*f)(), long* flag);
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx);

struct Registry {
    char pad0[8];
    unsigned** buckets;   // 0x08
    unsigned count;       // 0x0c
    char mutex[1];        // 0x10
    char pad1[0x5c - 0x11];
    int counter;          // 0x5c
};

extern Registry* g_registry;   // 0x972738
extern long g_once;            // 0x972750
extern "C" void fn_004d9930();

extern "C" void* fn_004ee030(int a1, unsigned key)
{
    fn_00557330(fn_004d9930, &g_once);
    Registry* r = g_registry;
    fn_00563090(r->mutex, 0);

    unsigned* n = r->buckets[key % r->count];
    while (n && !(n[0] == key && n[1] == key))
        n = (unsigned*)n[6];
    if (!n) {
        void* mem = fn_00508580(0x28, 0x10);
        fn_00508a30(mem, 0, 0x28);
        fn_004e9210(r, 0, (int)&key, (int)mem);
        fn_004d7e30(mem, 0);
    }

    n = r->buckets[key % r->count];
    while (n && !(n[0] == key && n[1] == key))
        n = (unsigned*)n[6];

    void* slot = n + 2;
    if (!fn_004e5cd0(slot, 0, a1)) {
        fn_004e7630(slot, 0, a1, 0);
    }
    int* p = (int*)fn_004e5d30(slot, 0, a1);
    void* result = (void*)*p;
    if (!result) {
        void* mem = (void*)fn_006a0920(0x8c);
        result = 0;
        if (mem) {
            fn_004f7780(mem, 0, a1, (int)key);
            result = mem;
        }
        fn_00598fa0(p, 0, result);
        if (++r->counter % 100 == 0)
            fn_004ec630();
    }
    fn_005630e0(r->mutex, 0);
    return result;
}

// INFERRED: best-effort reconstruction, not compiled or diffed. Locals, lock guard and temp type are guesses from the disassembly.
#include <windows.h>

namespace boost { void call_once(void (*f)(), long& flag); }

extern "C" {
int __fastcall fn_004e9550(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7e30(void* self, int unusedEdx);
int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_004fcfb0(void* self, int unusedEdx, int a1, int a2);
int fn_004ece90(void);
void __fastcall fn_00563090(void* self, int unusedEdx);
void __fastcall fn_005630e0(void* self, int unusedEdx);
void fn_004d97b0(void);
void* fn_00508580(unsigned size, unsigned align);
void fn_00508a30(void* p, unsigned char v, unsigned n);
extern long g_00972740;
}

struct Local_004eea30_Node {
    unsigned key;
    unsigned key2;
    int value[4];
    Local_004eea30_Node* next;
};

struct Local_004eea30_Registry {
    int pad0[2];
    Local_004eea30_Node** buckets;
    unsigned bucketCount;
    char mutex[0x4c];
    int insertCount;
};

extern Local_004eea30_Registry* g_00972728;

struct Local_004eea30_Lock {
    void* m;
    explicit Local_004eea30_Lock(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~Local_004eea30_Lock() { fn_005630e0(m, 0); }
};

static Local_004eea30_Node* Local_004eea30_find(Local_004eea30_Registry* r, unsigned k)
{
    Local_004eea30_Node* n = r->buckets[k % r->bucketCount];
    while (n) {
        if (n->key == k && n->key2 == k)
            break;
        n = n->next;
    }
    return n;
}

extern "C" int fn_004eea30(unsigned guid)
{
    boost::call_once(fn_004d97b0, g_00972740);
    Local_004eea30_Registry* r = g_00972728;
    Local_004eea30_Lock lock(r->mutex);

    int result = 0;
    if (!Local_004eea30_find(r, guid)) {
        struct Tmp { int vt; int size; int data; } tmp;
        tmp.size = 10;
        tmp.data = (int)fn_00508580(0x28, 0x10);
        fn_00508a30((void*)tmp.data, 0, 0x28);
        fn_004e9550(r, 0, (int)&guid, (int)&tmp);
        fn_004d7e30(&tmp, 0);
    }
    Local_004eea30_Node* n = Local_004eea30_find(r, guid);
    if (!fn_004e5cd0(&n->value, 0, guid)) {
        fn_004e7630(&n->value, 0, guid, 0);
    }
    int* slot = (int*)fn_004e5d30(&n->value, 0, guid);
    result = *slot;
    if (!result) {
        int obj = fn_006a0920(0x8c);
        if (obj)
            obj = fn_004fcfb0((void*)obj, 0, guid, guid);
        result = obj;
        *slot = obj;
        if (++r->insertCount % 100 == 0)
            fn_004ece90();
    }
    return result;
}

// INFERRED: best-effort reconstruction, not compiled or diffed. Table layout is a guess from the disassembly.

extern "C" int __fastcall fn_004e96f0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_006a0920(int a1);
extern "C" int fn_004ed2c0(void);
extern "C" void fn_00557330(void (*f)(), long* flag);
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);
extern "C" void __fastcall fn_004fd6b0(void* self, int unusedEdx, int vec, int type);
extern "C" void fn_004d9810(void);

// INFERRED: local stand-ins for the registry table and its hash nodes
struct Local_004eef30Node {
    unsigned key;
    unsigned key2;
    char value[0x10];
    Local_004eef30Node* next;
};

struct Local_004eef30Table {
    char pad[8];
    Local_004eef30Node** buckets;
    unsigned numBuckets;
    char mutex[0x4c];
    int counter;
};

extern Local_004eef30Table* g_0097272c;
extern long g_00972744;

extern "C" void* fn_004eef30(int vec, unsigned type)
{
    fn_00557330(fn_004d9810, &g_00972744);
    Local_004eef30Table* t = g_0097272c;
    fn_00563090(t->mutex, 0);

    Local_004eef30Node* n = t->buckets[type % t->numBuckets];
    for (; n; n = n->next)
        if (n->key == type && n->key2 == type)
            break;
    if (!n) {
        fn_004e96f0(t, 0, 0, 0);
        n = t->buckets[type % t->numBuckets];
        for (; n; n = n->next)
            if (n->key == type && n->key2 == type)
                break;
    }

    if (!fn_004e5cd0(n->value, 0, vec))
        fn_004e7630(n->value, 0, vec, 0);

    void** slot = (void**)fn_004e5d30(n->value, 0, vec);
    void* result = *slot;
    if (!result) {
        void* mem = (void*)fn_006a0920(0x8c);
        if (mem) {
            fn_004fd6b0(mem, 0, vec, (int)type);
            result = mem;
        }
        *slot = result;
        if (++t->counter % 100 == 0)
            fn_004ed2c0();
    }
    fn_005630e0(t->mutex, 0);
    return result;
}

// INFERRED: minimal local declarations, since no headers for these types were provided.
// The names and signatures are chosen so the MSVC mangled names match the call comments.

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
