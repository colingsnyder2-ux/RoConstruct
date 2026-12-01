#include <typeinfo>

// INFERRED: this looks like a boost::function functor manager for an 8-byte,
// trivially copyable functor stored in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 2 = check type, 3 = get type.

// INFERRED: the type_info object at 0x00940b90 is referenced as an external symbol.
extern "C" const std::type_info ti_00940b90;

struct fn_buf_004d77b0 {
    union {
        struct {
            unsigned int a;
            unsigned int b;
        } data;
        const std::type_info* type;
        const void* obj_ptr;
    };
};

extern "C" void fn_004d77b0(const fn_buf_004d77b0* in, fn_buf_004d77b0* out, int op)
{
    if (op == 3) {
        out->type = &ti_00940b90;
        return;
    }
    if (op == 0) {
        if (out) {
            out->data.a = in->data.a;
            out->data.b = in->data.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check type
    bool same = (*out->type == ti_00940b90);
    out->obj_ptr = same ? (const void*)in : (const void*)0;
}

// INFERRED: fn_006a0920 is an allocator (operator new style); only the size is pushed.
extern "C" void* fn_006a0920(int size);
extern "C" void* __fastcall fn_004d7a10(void* self, int unusedEdx, int a1);

// INFERRED: the code does `new T(this + 8)`, where T is a 0x28-byte object, and returns null if allocation fails.
extern "C" void* __fastcall fn_004d7a80(char* self, int unusedEdx)
{
    void* mem = fn_006a0920(0x28);
    if (mem)
    {
        return fn_004d7a10(mem, 0, (int)(self + 8));
    }
    return 0;
}

#include <intrin.h>

// INFERRED: slot list layout from disassembly: {begin@+0, end@+0xc/+0x10 of data_t}; vector of 8-byte shared_ptr-like entries.
struct SpCount { void** vtbl; long use; long weak; };
struct SlotEntry { void* px; SpCount* pn; };
struct SlotData { SlotEntry* begin; int pad[2]; SlotEntry* cur; SlotEntry* end; };

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004e6300(void* self, int unusedEdx, int arg);
extern "C" void fn_004915b0(void* slot, SlotData** out);

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2)
{
    // INFERRED: signal member at +0x108; null means no slots connected
    char* sig = (char*)self + 0x108;
    if (*(int*)sig != 0) {
        SlotData* d;
        fn_004915b0(sig, &d);
        for (SlotEntry* it = d->cur; it != d->end; ++it) {
            SlotEntry tmp = *it;
            if (tmp.pn)
                _InterlockedIncrement(&tmp.pn->use);
            fn_004e6300(&tmp, 0, a1);
            fn_004d7c00(it->px, 0, a1, a2);
        }
    }
    return 0;
}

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
