// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; layouts taken from the disassembly.
// Unverified: not compiled or diffed against the target.
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e8ac0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508530(unsigned size); // G3D::System::malloc
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int n); // Table::resize

struct ArrInt { // INFERRED: 16-byte value with vtable
    virtual ~ArrInt() {}
    int a, b, c;
};

struct Node {
    unsigned hash;
    unsigned key;
    ArrInt value;
    Node* next;
};

struct MeshTable {
    int pad;
    int count;
    Node** bucket;
    unsigned numBuckets;

    void set(const unsigned* key, const ArrInt* value);
};

void MeshTable::set(const unsigned* key, const ArrInt* value)
{
    unsigned h = *key;
    unsigned i = h % numBuckets;
    Node* n = bucket[i];

    if (!n) {
        Node* nn = (Node*)fn_00508530(0x1c);
        if (nn) {
            ArrInt tmp(*value);
            bucket[i] = (Node*)fn_004e8ac0(nn, 0, (int)*key, 0, 0, 0, 0, 0, 0);
        } else {
            bucket[i] = 0;
        }
        ++count;
        return;
    }

    int depth = 1;
    bool found = true;
    for (; n; n = n->next, ++depth) {
        if (found && h == n->hash)
            found = true;
        else
            found = false;
        if (h == n->hash && n->key == h) {
            if (&n->value != value) {
                fn_004d7e30(&n->value, 0);
                fn_004e7880(&n->value, 0, (int)value);
            }
            return;
        }
    }

    if (!found && depth > 5 && (int)numBuckets < count * 10)
        fn_004e5e10(this, 0, numBuckets * 2 + 1);

    i = h % numBuckets;
    Node* nn = (Node*)fn_00508530(0x1c);
    Node* r = 0;
    if (nn) {
        ArrInt tmp(*value);
        r = (Node*)fn_004e8ac0(nn, 0, (int)*key, (int)bucket[i], 0, 0, 0, 0, 0);
    }
    bucket[i] = r;
    ++count;
}

// INFERRED: std::map<K,V>::insert(hint, value) in debug-iterator form (_HAS_ITERATOR_DEBUGGING-style
// proxy check). Layout from the disassembly: +0 proxy, +8 comparator, +0x18 head node, +0x1c size.
// _invalid_parameter_noinfo checks are omitted; the debug-iterator proxy checks are not reproduced.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    int key[1];          // key lives at +0xc
    char pad[0x29 - 0x10];
    char isnil;          // +0x29
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeMap {
    void* proxy;
    int unused4;
    char cmp[0x10];      // comparator at +8
    TreeNode* head;      // +0x18
    int size;            // +0x1c
};

extern "C" int __fastcall fn_004e7cd0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_004e61a0(void* self, int unusedEdx, int a1, int a2);
extern "C" TreeIter* __fastcall fn_004e8d50(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004386e0(TreeIter* it);   // _Dec
extern "C" void __fastcall fn_00438770(TreeIter* it);   // _Inc
extern "C" bool __fastcall fn_005ecca0(TreeIter* a, int unusedEdx, TreeIter* b);   // operator==

extern "C" TreeIter* __fastcall fn_004e9a30(TreeMap* self, int unusedEdx,
                                            TreeIter* out, void* hintProxy,
                                            TreeNode* hintNode, int key)
{
    void* cmp = self->cmp;
    TreeNode* head = self->head;

    if (self->size == 0) {
        fn_004e7cd0(self, 0, (int)out, 1, (int)head, key);
        return out;
    }

    if (hintNode == head->left) {
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
            return out;
        }
    } else if (hintNode == head) {
        TreeNode* last = head->right;
        if (fn_004e61a0(cmp, 0, (int)&last->key[0], key)) {
            fn_004e7cd0(self, 0, (int)out, 0, (int)last, key);
            return out;
        }
    } else {
        TreeIter it;
        it.proxy = hintProxy;
        it.node = hintNode;
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004386e0(&it);
            TreeNode* prev = it.node;
            if (fn_004e61a0(cmp, 0, (int)&prev->key[0], key)) {
                if (prev->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)prev, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
                return out;
            }
        }
        if (fn_004e61a0(cmp, 0, (int)&hintNode->key[0], key)) {
            TreeIter end;
            end.proxy = self->proxy;
            end.node = self->head;
            it.proxy = hintProxy;
            it.node = hintNode;
            fn_00438770(&it);
            TreeNode* next = it.node;
            if (fn_005ecca0(&it, 0, &end) ||
                fn_004e61a0(cmp, 0, key, (int)&next->key[0])) {
                if (hintNode->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)hintNode, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)next, key);
                return out;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8d50(self, 0, (int)&tmp, key);
    out->proxy = r->proxy;
    out->node = r->node;
    return out;
}

extern "C" char g_00826ea8[];   // INFERRED: unnamed global at 0x00826ea8 in the original

// INFERRED: object layout is a vptr at +0 and a two-dword payload at +8.
struct Local_004e9e80 {
    int dummy;
};

// INFERRED: callee is RBX::StringConverter<G3D::CoordinateFrame>::convertToValue; its real signature is unknown, so it is declared as taking one pointer.
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004e9e80* __fastcall fn_004e9e80(Local_004e9e80* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826ea8);
        return self;
    }
    *(int*)self = 0;
    return self;
}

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

// INFERRED: the singleton layout and the class types below are guesses from the disassembly (offsets only).
#include <stddef.h>

namespace boost {
    void call_once(void (*f)(), long& flag);
}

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
}

extern "C" void fn_004d9750();
extern "C" int __fastcall fn_004d8dc0(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d83e0(void* self, int unusedEdx, void* node);
extern "C" void __fastcall fn_004d8470(void* self, int unusedEdx, void* node);

// INFERRED: globals at 0x972724 (instance pointer) and 0x97273c (call_once flag)
extern char* g_registryInstance;
extern long  g_registryOnceFlag;

namespace {
    struct TreeNode {
        TreeNode* left;
        TreeNode* parent;
        TreeNode* right;
    };

    struct MutexLock {
        RBX::GuidRegistryMutex* m;
        explicit MutexLock(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
        ~MutexLock() { m->unlock(); }
    };

    inline void clearTree(char* map, void (__fastcall *erase)(void*, int, void*))
    {
        TreeNode* head = *(TreeNode**)(map + 0x18);
        erase(map, 0, head->parent);
        head = *(TreeNode**)(map + 0x18);
        head->parent = head;
        head = *(TreeNode**)(map + 0x18);
        *(int*)(map + 0x1c) = 0;
        head->left = head;
        head = *(TreeNode**)(map + 0x18);
        head->right = head;
    }
}

extern "C" void fn_004daf50()
{
    boost::call_once(fn_004d9750, g_registryOnceFlag);
    char* self = g_registryInstance;

    MutexLock guard((RBX::GuidRegistryMutex*)(self + 0x10));

    fn_004d8dc0(self, 0);
    *(int*)(self + 0xc) = 0x14;
    *(int*)(self + 4) = 0;
    void* buf = G3D::System::alignedMalloc(0x50, 0x10);
    *(void**)(self + 8) = buf;
    G3D::System::memset(buf, 0, *(int*)(self + 0xc) * 4);

    clearTree(self + 0x1c, fn_004d83e0);
    clearTree(self + 0x3c, fn_004d8470);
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
