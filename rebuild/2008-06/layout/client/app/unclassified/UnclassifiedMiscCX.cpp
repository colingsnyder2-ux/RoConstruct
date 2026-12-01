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

struct Vec3Node {
    unsigned hash;
    float x, y, z;
    int pad[4]; // INFERRED: layout gap up to next pointer at 0x20
    Vec3Node* next;
};

struct Vec3Table {
    int unk0;
    int unk4;
    Vec3Node** buckets;
    unsigned numBuckets;
    bool contains(const float* v);
};

// G3D::Vector3::hashCode() const
extern "C" unsigned __fastcall fn_005183a0(const float* v, int unusedEdx);

extern "C" bool __fastcall fn_004e5c70(Vec3Table* self, int unusedEdx, const float* v)
{
    unsigned h = fn_005183a0(v, 0);
    Vec3Node* n = self->buckets[h % self->numBuckets];
    while (n) {
        if (n->hash == h && v[0] == n->x && v[1] == n->y && v[2] == n->z)
            return true;
        n = n->next;
    }
    return false;
}

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int numBytes);
    static void alignedFree(void* ptr);
};
}

// INFERRED: node layout of a G3D-style hash table node (hash code first, chain link at +0x20)
struct HashNode {
    unsigned int hashCode;      // +0x00
    unsigned char payload[0x1c];// +0x04..+0x1f
    HashNode* next;             // +0x20
};

// INFERRED: hash table layout: bucket array at +8, bucket count at +0xc
struct HashTable {
    int unknown0;
    int unknown4;
    HashNode** buckets;
    int numBuckets;
};

extern "C" void __fastcall fn_004e5d90(HashTable* self, int unusedEdx, unsigned int newCount)
{
    HashNode** oldBuckets = self->buckets;

    self->buckets = (HashNode**)G3D::System::alignedMalloc(newCount * 4, 0x10);
    G3D::System::memset(self->buckets, 0, newCount * 4);

    for (int i = 0; i < self->numBuckets; ++i) {
        HashNode* node = oldBuckets[i];
        while (node) {
            unsigned int idx = node->hashCode % newCount;
            HashNode* next = node->next;
            node->next = self->buckets[idx];
            self->buckets[idx] = node;
            node = next;
        }
    }

    G3D::System::alignedFree(oldBuckets);
    self->numBuckets = (int)newCount;
}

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
