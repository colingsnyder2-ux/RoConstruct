// INFERRED: registry layout from offsets; globals named by address.
struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; };

extern "C" void __cdecl fn_00557330(void (__cdecl *init)(), long* flag); // boost::call_once
extern "C" void __cdecl fn_004d9870();                                   // once initializer
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);      // GuidRegistryMutex::lock
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);      // GuidRegistryMutex::unlock
extern "C" int __fastcall fn_004d8f10(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);     // G3D::System::alignedMalloc
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n); // G3D::System::memset
extern "C" void __fastcall fn_004d83e0(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (decal map)
extern "C" void __fastcall fn_004d8470(void* tree, int unusedEdx, TreeNode* root); // _Tree::_Erase (texture map)

extern char* g_registry_00972730;
extern long g_onceFlag_00972748;

namespace {
struct MutexGuard {
    void* m;
    explicit MutexGuard(void* mm) : m(mm) { fn_00563090(m, 0); }
    ~MutexGuard() { fn_005630e0(m, 0); }
};

inline void clearTree(char* tree, void (__fastcall *erase)(void*, int, TreeNode*))
{
    TreeNode* head = *(TreeNode**)(tree + 0x18);
    erase(tree, 0, head->parent);
    head = *(TreeNode**)(tree + 0x18);
    head->parent = head;
    head = *(TreeNode**)(tree + 0x18);
    *(int*)(tree + 0x1c) = 0;
    head->left = head;
    head = *(TreeNode**)(tree + 0x18);
    head->right = head;
}
}

extern "C" void fn_004db220()
{
    fn_00557330(fn_004d9870, &g_onceFlag_00972748);
    char* reg = g_registry_00972730;
    MutexGuard lock(reg + 0x10);

    fn_004d8f10(reg, 0);
    *(int*)(reg + 0xc) = 0x14;
    *(int*)(reg + 4) = 0;
    void* buf = fn_00508580(0x50, 0x10);
    *(void**)(reg + 8) = buf;
    fn_00508a30(buf, 0, *(int*)(reg + 0xc) * 4);

    clearTree(reg + 0x1c, fn_004d83e0);
    clearTree(reg + 0x3c, fn_004d8470);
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

// INFERRED: this is a G3D::Table-style hash table clear(); the layout below is guessed from the offsets used.
namespace G3D {
class System {
public:
    static void free(void* p);
    static void alignedFree(void* p);
};
}

// INFERRED: the disassembly pushes no stack args for this call, so it is declared with none (the supplied 4-arg declaration looks wrong).
extern "C" void __fastcall fn_004d7dc0(void* self);

// INFERRED: unknown global at 0x826bf4 is the vtable of the node's embedded polymorphic member.
extern "C" char g_00826bf4[];

struct HashNodeSub {
    void* vtable;
};

struct HashNode {
    int pad0;
    int pad1;
    HashNodeSub sub;   // +8, polymorphic member
    int pad2;
    int pad3;
    int pad4;  // INFERRED: next pointer sits at +0x18 in the disassembly
    HashNode* next;    // +0x18
};

struct HashTable {
    int pad0;
    int numElements;     // +4
    HashNode** buckets;  // +8
    int numBuckets;      // +0xc
};

extern "C" void __fastcall fn_004d8dc0(HashTable* self, int unusedEdx)
{
    for (int i = 0; i < self->numBuckets; ++i) {
        HashNode* node = self->buckets[i];
        while (node) {
            HashNode* next = node->next;
            node->sub.vtable = g_00826bf4;
            fn_004d7dc0(&node->sub);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->numBuckets = 0;
    self->numElements = 0;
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
