#include <windows.h>
#include <new>

// INFERRED: layout from disassembly; intrusive refcounted body with node list at +8.
struct NodeItem {
    virtual void slot0();
    virtual void slot1();
};
struct Node {
    NodeItem* data;
    Node* next;
};
struct Body {
    virtual ~Body();
    volatile LONG refs;
    Node* head;
};
struct BodyRef4 {
    Body* p[4];
};

extern "C" BodyRef4* __fastcall fn_004e6050(BodyRef4* self, int unusedEdx, BodyRef4* src)
{
    for (int i = 0; i < 4; ++i) {
        Body* n = src->p[i];
        if (n == self->p[i])
            continue;
        if (self->p[i]) {
            if (InterlockedDecrement(&self->p[i]->refs) == 0) {
                Node* node = self->p[i]->head;
                while (node) {
                    node->data->slot1();
                    Node* cur = node;
                    node = node->next;
                    ::operator delete(cur);
                }
                if (self->p[i])
                    delete self->p[i];
            }
            self->p[i] = 0;
        }
        if (n) {
            self->p[i] = n;
            InterlockedIncrement(&n->refs);
        }
    }
    return self;
}

// INFERRED: layout from disassembly only: MSVC std::map-style red-black tree, lower_bound with (int at +0x18, then address) ordering.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char value[12];
    int key;
    char pad[5];
    char isnil;
};
struct TreeHead { int unused; TreeNode* head; };
struct TreeKey { char pad[0xc]; int key; };
struct TreeOwner { char pad[0x18]; TreeHead* tree; };

extern "C" TreeNode* __fastcall fn_004e61e0(TreeOwner* self, int unusedEdx, TreeKey* arg)
{
    TreeNode* result = (TreeNode*)self->tree;
    TreeNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < arg->key ||
            (node->key == arg->key && (void*)node->value < (void*)arg)) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}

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

#include <typeinfo>

// INFERRED: boost::function-style manager(in, out, op): op 0 = clone 16 bytes, 1 = no-op, else = get-type query.
// INFERRED: 0x941678 is the type_info of the stored functor type.
extern "C" char fn_data_00941678[];

extern "C" void fn_004e63a0(void* in, void* out, int op)
{
    if (op == 0) {
        if (out) {
            unsigned* s = (unsigned*)in;
            unsigned* d = (unsigned*)out;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    } else if (op != 1) {
        const std::type_info** slot = (const std::type_info**)out;
        const std::type_info& ti = *(const std::type_info*)fn_data_00941678;
        *slot = (**slot == ti) ? (const std::type_info*)in : (const std::type_info*)0;
    }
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
