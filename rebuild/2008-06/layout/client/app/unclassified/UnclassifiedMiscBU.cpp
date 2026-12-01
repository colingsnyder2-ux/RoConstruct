// INFERRED: std::map-style lower_bound over an RB tree; layouts from the disassembly only.
struct Fn4e6220Key {
    char pad[0xc];
    int a;            // +0xc, signed compare
    unsigned int b;   // +0x10, unsigned compare
};
struct Fn4e6220Node {
    Fn4e6220Node* left;
    Fn4e6220Node* parent;
    Fn4e6220Node* right;
    Fn4e6220Key key;  // +0xc, 0x14 bytes
    char pad[0x29 - 0x20];
    char isNil;       // +0x29
};
struct Fn4e6220Tree {
    int pad;
    Fn4e6220Node* root; // +4
};
struct Fn4e6220Self {
    char pad[0x18];
    Fn4e6220Tree* tree;
};

extern "C" Fn4e6220Node* __fastcall fn_004e6220(Fn4e6220Self* self, int unusedEdx, Fn4e6220Key* k)
{
    Fn4e6220Node* result = (Fn4e6220Node*)self->tree;
    Fn4e6220Node* n = self->tree->root;
    while (!n->isNil) {
        const Fn4e6220Key* nk = &n->key;
        bool less;
        if (nk->b != k->b)
            less = nk->b < k->b;
        else if (nk->a != k->a)
            less = nk->a < k->a;
        else
            less = (const void*)nk < (const void*)k;
        if (less) {
            n = n->right;
        } else {
            result = n;
            n = n->left;
        }
    }
    return result;
}

// INFERRED: this looks like a post-increment iterator over a chained hash table.
// It copies the old state to the return slot, then advances to the next node
// (offset 0x20) or to the next non-empty bucket.
struct HashNodeE6C30 {
    char pad[0x20];
    HashNodeE6C30* next;
};

struct HashIterE6C30 {
    int index;                 // 0x00 current bucket
    HashNodeE6C30* node;       // 0x04 current node
    int field8;                // 0x08
    int bucketCount;           // 0x0c
    HashNodeE6C30** buckets;   // 0x10
    int endFlag;               // 0x14 (low byte set to 1 at end)
};

extern "C" HashIterE6C30* __fastcall fn_004e6c30(HashIterE6C30* self, int unusedEdx, HashIterE6C30* out, int unusedPostfix)
{
    out->index = self->index;
    out->node = self->node;
    out->field8 = self->field8;
    out->bucketCount = self->bucketCount;
    out->buckets = self->buckets;
    out->endFlag = self->endFlag;

    HashNodeE6C30* n = self->node->next;
    self->node = n;
    if (n == 0) {
        int count = self->bucketCount;
        for (;;) {
            ++self->index;
            if (self->index >= count) {
                *(unsigned char*)&self->endFlag = 1;
                break;
            }
            n = self->buckets[self->index];
            self->node = n;
            if (n != 0)
                break;
        }
    }
    return out;
}

// INFERRED: hash-table style iterator, post-increment returning the old value
// via a hidden return pointer. Layout deduced from field offsets.
struct HNode {
    char pad[0x18];
    HNode* next;
};

struct HIter {
    int bucket;          // +0
    HNode* node;         // +4
    int f8;              // +8
    int bucketCount;     // +0xc
    HNode** buckets;     // +0x10
    union {
        int raw;
        unsigned char atEnd;
    } flag;              // +0x14
};

extern "C" HIter* __fastcall fn_004e6c90(HIter* self, int unusedEdx, HIter* ret, int dummy)
{
    ret->bucket = self->bucket;
    ret->node = (HNode*)self->node;
    ret->f8 = self->f8;
    ret->bucketCount = self->bucketCount;
    ret->buckets = self->buckets;
    ret->flag.raw = self->flag.raw;

    self->node = self->node->next;
    if (self->node == 0) {
        int count = self->bucketCount;
        for (;;) {
            ++self->bucket;
            if (self->bucket >= count) {
                self->flag.atEnd = 1;
                break;
            }
            self->node = self->buckets[self->bucket];
            if (self->node != 0)
                break;
        }
    }
    return ret;
}

// INFERRED: hash-table iterator (bucket index, node, bucket count, bucket array, end flag); postfix ++ returns old state in *out.
struct HashNode {
    int pad[5];
    HashNode* next; // 0x14
};

struct HashIter {
    int bucket;         // 0x00
    HashNode* node;     // 0x04
    int f8;             // 0x08
    int bucketCount;    // 0x0c
    HashNode** buckets; // 0x10
    union {
        int f14;
        char done;      // 0x14
    };
};

extern "C" HashIter* __fastcall fn_004e6cf0(HashIter* self, int unusedEdx, HashIter* out, int unusedPostfix)
{
    out->bucket = self->bucket;
    out->node = self->node;
    out->f8 = self->f8;
    out->bucketCount = self->bucketCount;
    out->buckets = self->buckets;
    out->f14 = self->f14;

    self->node = self->node->next;
    if (!self->node) {
        do {
            ++self->bucket;
            if (self->bucket >= self->bucketCount) {
                self->done = 1;
                return out;
            }
            self->node = self->buckets[self->bucket];
        } while (!self->node);
    }
    return out;
}

// INFERRED: this is G3D::Table<Vector3, Array<int>>::set(const Vector3& key, const Array<int>& value).
// Node layout: +0 hash, +4 Vector3 key, +0x10 value (Array<int>), +0x14 next.
// Table layout: +4 numElements, +8 bucket array, +0xc numBuckets.
// Simplifications: the vector-copy-constructor call (??__C...) used to copy the
// Array<int> value is replaced by a plain 12-byte copy, and the EH registration is omitted.

struct V3Node {
    unsigned hash;
    float x, y, z;
    int value[3];
    V3Node* next;
};

struct V3Table {
    int pad0;
    int numElements;
    V3Node** bucket;
    int numBuckets;
};

extern "C" unsigned __fastcall fn_005183a0(const void* vec, int unusedEdx); // Vector3::hashCode
extern "C" void* __cdecl fn_00508530(unsigned size);                        // G3D::System::malloc
extern "C" int __fastcall fn_004e6e00(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" int __fastcall fn_004e60f0(void* self, int unusedEdx, const void* a1);
extern "C" void __fastcall fn_004e5e90(void* self, int unusedEdx, int newSize);

static inline int fbits(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return u.i;
}

extern "C" void __fastcall fn_004e7630(V3Table* self, int unusedEdx, const float* key, const int* value)
{
    unsigned h = fn_005183a0(key, 0);
    unsigned idx = h % (unsigned)self->numBuckets;
    V3Node* head = self->bucket[idx];

    if (head == 0) {
        V3Node* node = (V3Node*)fn_00508530(0x18);
        if (node) {
            int tmp[3];
            tmp[0] = value[0];
            tmp[1] = value[1];
            tmp[2] = value[2];
            fn_004e6e00(node, 0, fbits(key[0]), fbits(key[1]), fbits(key[2]), tmp[0], (int)h, 0);
        }
        self->bucket[idx] = node;
        self->numElements++;
        return;
    }

    int count = 1;
    bool allSame = true;
    V3Node* n = head;
    do {
        allSame = allSame && (h == n->hash);
        if (h == n->hash && key[0] == n->x && key[1] == n->y && key[2] == n->z) {
            fn_004e60f0(&n->value, 0, value);
            return;
        }
        n = n->next;
        count++;
    } while (n);

    if (count > 5 && !allSame) {
        if (self->numBuckets < self->numElements * 10) {
            fn_004e5e90(self, 0, self->numBuckets * 2 + 1);
        }
    }

    idx = h % (unsigned)self->numBuckets;
    V3Node* node = (V3Node*)fn_00508530(0x18);
    if (node) {
        V3Node* nextNode = self->bucket[idx];
        int tmp[3];
        tmp[0] = value[0];
        tmp[1] = value[1];
        tmp[2] = value[2];
        fn_004e6e00(node, 0, fbits(key[0]), fbits(key[1]), fbits(key[2]), tmp[0], (int)h, (int)nextNode);
    }
    self->bucket[idx] = node;
    self->numElements++;
}

#include <intrin.h>

// INFERRED: layout from disassembly offsets only; no native header found.
extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // PartChunk::~PartChunk

struct ScopedConn {
    char pad[0x14];
    ~ScopedConn() { fn_005954b0(this, 0); }
};

// INFERRED: boost sp_counted_base (use count +4, weak count +8, vtbl[1]=dispose, vtbl[2]=destroy)
struct CountedBase {
    virtual void unused() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use;
    long weak;
};

struct SpPtr {
    void* px;
    CountedBase* pn;
    ~SpPtr() {
        if (pn && _InterlockedDecrement(&pn->use) == 0) {
            pn->dispose();
            if (_InterlockedDecrement(&pn->weak) == 0)
                pn->destroy();
        }
    }
};

struct PartChunkBase {
    virtual ~PartChunkBase() { fn_004e8250(this, 0); }
    char pad[0xdc - 4];
};

struct PartChunkDerived : PartChunkBase {
    SpPtr ptr;        // +0xdc
    ScopedConn connA; // +0xe0
    ScopedConn connB; // +0xf4
    virtual ~PartChunkDerived() {}
};

// Target body is the destructor above (vtable 0x826ef8); this extern "C" entry
// forwards for the fn_ naming convention.
extern "C" void __fastcall fn_004e8550(PartChunkDerived* self, int unusedEdx)
{
    self->~PartChunkDerived();
}

// INFERRED: no class header was available, so this is the constructor of a ViewBase-derived
// class. Types are minimal local stand-ins and unknown callees use the fn_<addr> convention.

struct SpCountedBase {
    virtual void dispose() = 0;   // vtbl[0]
    virtual void destroy() = 0;   // vtbl[1]
    int use_count;                // +4
    int weak_count;               // +8
};

struct IDeletable {
    virtual void* scalarDelete(int flags) = 0;
};

typedef void (__fastcall *SceneInitFn)(void* self, int edx, float a, float b, int c, float d);

struct NativeView {
    void* vtbl;                   // +0x00
    char* obj4;                   // +0x04
    void** scene;                 // +0x08
    void** textureMgr;            // +0x0c
    void* materialFactory;        // +0x10
    char pad14[0x1c - 0x14];
    char conn1[0x14];             // +0x1c scoped_connection
    char conn2[0x14];             // +0x30 scoped_connection
    char pad44[4];
    unsigned char flag48;         // +0x48
};

extern "C" {
    extern char vtbl_00826c70[];
    extern char vtbl_00826b64[];
    extern char vtbl_00819cd8[];
    extern char signalDesc_0097a88c[];
    extern char signalDesc_00973e40[];

    int  fn_006a0920(int size);                      // operator new
    void fn_006a067a(void* p);                       // operator delete
    void* __fastcall fn_004d8a20(void* self, int edx, void* px, SpCountedBase* pn);   // ViewBase ctor
    void* __fastcall fn_007aae40(void* self, int edx);                                // RenderScene ctor
    void* __fastcall fn_0047e400(void* self, int edx, unsigned size);                 // TextureManager ctor
    void  __fastcall fn_0045c680(void* self, int edx);                                // Table::freeMemory
    int   __fastcall fn_004f0920(void* self, int edx, int a1);
    void  __fastcall fn_004d7460(void* self, int edx);                                // ~MaterialFactory
    int   __fastcall fn_004b3870(void* self, int edx);
    int   __fastcall fn_004d9610(void* self, int edx, int a1);
    int   __fastcall fn_004d8390(void* self, int edx, int a1, int a2, int a3, int a4);
    int   __fastcall fn_004d7c00(void* self, int edx, int a1, int a2);
    int   __fastcall fn_004d96b0(void* self, int edx, int a1);
    void* __fastcall fn_00595540(void* self, int edx, void* conn);                    // scoped_connection::operator=
    void  __fastcall fn_00595370(void* self, int edx);                                // ~connection
    void  __fastcall fn_0049f710(void* self, int edx);                                // ~slot
    int   __fastcall fn_004a3340(void* self, int edx, int a1, int a2, int a3, int a4);// TSignalDesc::connect

    void* __fastcall fn_004d9990(NativeView* self, int unusedEdx, void* dmPx, SpCountedBase* dmPn);
}

struct SlotBinder {
    int target;
    void* owner;
};

extern "C" void* __fastcall fn_004d9990(NativeView* self, int unusedEdx, void* dmPx, SpCountedBase* dmPn)
{
    if (dmPn)
        _InterlockedExchangeAdd((volatile long*)&dmPn->use_count, 1);
    fn_004d8a20(self, 0, dmPx, dmPn);

    self->vtbl = vtbl_00826c70;
    self->flag48 = 0;

    // render scene
    {
        void* mem = (void*)fn_006a0920(0x590);
        void** scene = mem ? (void**)fn_007aae40(mem, 0) : 0;
        void** old = self->scene;
        if (scene != old && old) {
            typedef void (__fastcall *DelFn)(void*, int, int);
            ((DelFn)(*(void***)old)[0])(old, 0, 1);
        }
        self->scene = scene;
    }

    // texture manager
    {
        void* mem = (void*)fn_006a0920(0x18);
        void** tm = mem ? (void**)fn_0047e400(mem, 0, 0xa00000) : 0;
        void** old = self->textureMgr;
        if (tm != old && old) {
            *(void**)old = vtbl_00819cd8;
            fn_0045c680(old, 0);
            fn_006a067a(old);
        }
        self->textureMgr = tm;
    }

    // small object referencing the scene
    {
        void** mem = (void**)fn_006a0920(8);
        void** obj = 0;
        if (mem) {
            mem[1] = self->scene;
            mem[0] = vtbl_00826b64;
            obj = mem;
        }
        char* old = self->obj4;
        if ((char*)obj != old && old) {
            typedef void (__fastcall *DelFn)(void*, int, int);
            ((DelFn)(*(void***)old)[6])(old, 0, 1);
        }
        self->obj4 = (char*)obj;
    }

    // material factory
    {
        void* mem = (void*)fn_006a0920(0x10);
        void* mf = mem ? (void*)fn_004f0920(mem, 0, (int)self->textureMgr) : 0;
        void* old = self->materialFactory;
        if (mf != old && old) {
            fn_004d7460(old, 0);
            fn_006a067a(old);
        }
        self->materialFactory = mf;
    }

    // scene init (virtual slot 2)
    {
        void** scene = self->scene;
        SceneInitFn fn = (SceneInitFn)(*(void***)scene)[2];
        fn(scene, 0, 0.0f, 0.0f, 0, 0.0f);
    }

    // first connection
    int edi = dmPx ? fn_004b3870(dmPx, 0) : 0;
    {
        SlotBinder binder;
        char slot[0x14];
        char conn[0x10];
        binder.target = 0x4db600;
        binder.owner = self;
        fn_004d9610(slot, 0, (int)&binder);
        int sigObj = edi ? edi + 0x14 : 0;
        int c = fn_004d8390(signalDesc_0097a88c, 0, (int)conn, sigObj, (int)slot, 10);
        fn_00595540(self->conn1, 0, (void*)c);
        fn_00595370(conn, 0);
        fn_0049f710(slot, 0);
    }

    // second connection
    {
        int dm204 = *(int*)((char*)dmPx + 0x204);
        fn_004d7c00((void*)dm204, 0, 0x4db5f0, (int)self);

        SlotBinder binder;
        char slot[0x14];
        char conn[0x10];
        binder.target = 0x4db5f0;
        binder.owner = self;
        fn_004d96b0(slot, 0, (int)&binder);
        int p = *(int*)((char*)dmPx + 0x204);
        int sigObj = p ? p + 0x14 : 0;
        int c = fn_004a3340(signalDesc_00973e40, 0, (int)conn, sigObj, (int)slot, 10);
        fn_00595540(self->conn2, 0, (void*)c);
        fn_00595370(conn, 0);
        fn_0049f710(slot, 0);
    }

    // release the by-value shared_ptr argument
    if (dmPn) {
        if (_InterlockedExchangeAdd((volatile long*)&dmPn->use_count, -1) == 1) {
            dmPn->dispose();
            if (_InterlockedExchangeAdd((volatile long*)&dmPn->weak_count, -1) == 1)
                dmPn->destroy();
        }
    }
    return self;
}

extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);
// INFERRED: vtable of the G3D-style array type
extern "C" char g_00826c1c[];

// INFERRED: G3D-style array member (vtable, size, data, capacity) passed by value
struct Arr {
    void* vt;
    int a;
    void* data;
    int cap;
    ~Arr() { vt = g_00826c1c; fn_004d7e30(this, 0); }
};

struct Obj {
    int first;
    int f4;
    Arr arr;
    int f18;
    Obj(int a1, Arr src, int a6, int a7);
};

Obj::Obj(int a1, Arr src, int a6, int a7)
{
    f4 = 0;
    arr.vt = g_00826c1c;
    arr.a = 0;
    arr.cap = 10;
    arr.data = fn_00508580(0x28, 0x10);
    fn_00508a30(arr.data, 0, arr.cap * 4);
    f4 = a1;
    if (&arr != &src) {
        fn_004d7e30(&arr, 0);
        fn_004e7880(&arr, 0, (int)&src);
    }
    first = a6;
    f18 = a7;
}
