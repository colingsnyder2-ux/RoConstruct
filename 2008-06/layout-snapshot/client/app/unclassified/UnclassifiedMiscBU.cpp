struct SlotResult {
    int a0;
    int a4;
    int a8;
    char ac;
};

extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004d81c0(void* self, int unusedEdx, SlotResult* out, int* a2, int a3, int a4);

// INFERRED: arg1 is a hidden return struct, arg2 a signal desc pointer; ecx is unused.
extern "C" SlotResult* __fastcall fn_004d8390(void* self, int unusedEdx, SlotResult* out, void* desc, int a3, int a4)
{
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004d81c0((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->a4 = 0;
    out->a8 = 0;
    out->ac = 0;
    return out;
}

// INFERRED: layouts below come from the disassembly only; the real owner class is unknown.

namespace RBX {
struct GuidRegistryMutex {
    void lock();
    void unlock();
};
}

namespace G3D {
struct System {
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int n);
};
}

namespace boost {
void call_once(void (*func)(), long& flag);
}

extern "C" int __fastcall fn_004d8ff0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* tree, int unusedEdx, void* root);
extern "C" void __fastcall fn_004d8470(void* tree, int unusedEdx, void* root);

// INFERRED: call_once initializer at 0x4d9930, once flag at 0x972750, instance pointer at 0x972738.
extern "C" void fn_004d9930();
extern long g_registryOnceFlag_00972750;

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Registry {
    char pad0[4];
    int field4;
    void* buckets;
    unsigned int bucketCount;
    RBX::GuidRegistryMutex mutex;      // 0x10
    char pad11[0x1c - 0x11];
    char treeA[0x18];                  // 0x1c
    TreeNode* headA;                   // 0x34
    int sizeA;                         // 0x38
    char treeB[0x18];                  // 0x3c
    TreeNode* headB;                   // 0x54
    int sizeB;                         // 0x58
};

extern Registry* g_registry_00972738;

struct ScopedLock {
    RBX::GuidRegistryMutex* m;
    bool locked;
    explicit ScopedLock(RBX::GuidRegistryMutex* mm) : m(mm), locked(false) {
        m->lock();
        locked = true;
    }
    ~ScopedLock() {
        if (locked)
            m->unlock();
    }
};

extern "C" void fn_004db400()
{
    boost::call_once(fn_004d9930, g_registryOnceFlag_00972750);
    Registry* r = g_registry_00972738;
    ScopedLock lock(&r->mutex);

    fn_004d8ff0(r, 0);

    r->bucketCount = 0x14;
    r->field4 = 0;
    r->buckets = G3D::System::alignedMalloc(0x50, 0x10);
    G3D::System::memset(r->buckets, 0, r->bucketCount * 4);

    fn_004d83e0(r->treeA, 0, r->headA->parent);
    r->headA->parent = r->headA;
    r->sizeA = 0;
    r->headA->left = r->headA;
    r->headA->right = r->headA;

    fn_004d8470(r->treeB, 0, r->headB->parent);
    r->headB->parent = r->headB;
    r->sizeB = 0;
    r->headB->left = r->headB;
    r->headB->right = r->headB;
}

#include <typeinfo>

// INFERRED: boost::function-style functor manager; 8-byte small buffer, typeid at 0x941238 is the stored functor type.
struct FunctorBuf {
    const void* a;
    const void* b;
};

struct StoredFunctor {
    const void* a;
    const void* b;
};

extern "C" void fn_004db700(const FunctorBuf* in, FunctorBuf* out, int op)
{
    if (op == 3) {
        out->a = &typeid(StoredFunctor);
        return;
    }
    if (op == 0) {
        if (out) {
            out->a = in->a;
            out->b = in->b;
        }
        return;
    }
    if (op == 1)
        return;
    const std::type_info* t = (const std::type_info*)out->a;
    out->a = (*t == typeid(StoredFunctor)) ? (const void*)in : 0;
}

// INFERRED: small boost::function-style functor manager for an 8-byte trivially
// copyable functor stored in the function buffer. The real functor type is unknown,
// so a placeholder type stands in for the type_info at 0x9412d8.
struct fn_004db760_Functor {
    int a;
    int b;
};

struct fn_004db760_Buffer {
    union {
        const std::type_info* type;
        void* obj_ptr;
        int words[2];
    };
};

extern "C" void fn_004db760(const fn_004db760_Buffer* in, fn_004db760_Buffer* out, int op)
{
    if (op == 3) {
        // get_functor_type_tag
        out->type = &typeid(fn_004db760_Functor);
        return;
    }
    if (op == 0) {
        // clone
        if (out) {
            out->words[0] = in->words[0];
            out->words[1] = in->words[1];
        }
        return;
    }
    if (op == 1) {
        // destroy: trivial
        return;
    }
    // check_functor_type
    if (*out->type == typeid(fn_004db760_Functor))
        out->obj_ptr = (void*)in;
    else
        out->obj_ptr = 0;
}

#include <new>

// INFERRED: layout from the disassembly: a tag/vtable dword at +0, payload of two dwords at +8.
struct PairVal {
    int a;
    int b;
};

struct Fn004db9e0Obj {
    const void* tag;    // +0 (vtable-like pointer / state)
    int pad;            // +4
    PairVal data;       // +8
};

// INFERRED: unknown global whose address is stored in the tag (originally immediate 0x826df0).
extern "C" char g_00826df0[];

// INFERRED: callee is StringConverter<CoordinateFrame>::convertToValue; cdecl, one stack arg.
extern "C" char fn_0060a2f0(PairVal* arg);

extern "C" Fn004db9e0Obj* __fastcall fn_004db9e0(Fn004db9e0Obj* self, int unusedEdx, int a, int b, int c)
{
    PairVal local;
    local.a = a;
    local.b = b;
    self->tag = 0;
    if (!fn_0060a2f0(&local)) {
        new (&self->data) PairVal(local);
        self->tag = g_00826df0;
        return self;
    }
    self->tag = 0;
    return self;
}

// Looks like boost::signals::slot<F>::slot(const F&):
//   slot_function(f) { data.reset(new data_t); create_connection(); }
// INFERRED: layout is shared_ptr<data_t> at +0/+4, slot function storage at +8.

struct SlotArg {
    int a;
    int b;
};

struct SlotObj {
    void* px;      // shared_ptr<data_t>::px
    void* pn;      // shared_ptr<data_t>::pn
    char  func[1]; // INFERRED: slot function storage at +8, real size unknown
};

extern "C" int  __fastcall fn_004dba40(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// boost::signals::detail::slot_base::data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self);
// shared_ptr<data_t>::reset<data_t>(data_t*)
extern "C" void  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004dbb40(SlotObj* self, int unusedEdx, const SlotArg* arg)
{
    self->px = 0;
    self->pn = 0;

    fn_004dba40(self->func, 0, arg->a, arg->b, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem);

    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

// INFERRED: no headers were provided, so G3D::Vector3 and the table layout are declared locally.
namespace G3D {
struct Vector3 {
    float x, y, z;
    unsigned int hashCode() const;   // resolves to ?hashCode@Vector3@G3D@@QBEIXZ
};
}

// INFERRED: value payload is 16 bytes (node +0x10..+0x20), contents unknown.
struct Fn4e5c10Value {
    unsigned int data[4];
};

// INFERRED: chained hash node layout from the offsets used in the disassembly.
struct Fn4e5c10Node {
    unsigned int hash;          // +0x00
    G3D::Vector3 key;           // +0x04
    Fn4e5c10Value value;        // +0x10
    Fn4e5c10Node* next;         // +0x20
};

// INFERRED: table has buckets pointer at +8 and bucket count at +0xc.
struct Fn4e5c10Table {
    unsigned int pad0;
    unsigned int pad1;
    Fn4e5c10Node** buckets;     // +0x08
    unsigned int numBuckets;    // +0x0c
};

extern "C" Fn4e5c10Value* __fastcall fn_004e5c10(Fn4e5c10Table* self, int unusedEdx, const G3D::Vector3* key)
{
    unsigned int h = key->hashCode();
    Fn4e5c10Node* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h &&
            key->x == n->key.x &&
            key->y == n->key.y &&
            key->z == n->key.z)
            break;
        n = n->next;
    }
    // Note: when not found, n is null and the original returns &n->value (offset 0x10) without a check.
    return &n->value;
}
