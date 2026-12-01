extern "C" char g_00826df8[];   // INFERRED: unnamed global at 0x00826df8 in the original

// INFERRED: layout of the target object; only the first dword (vtable-like tag) and the pair at +8 are touched.
struct Local_004dba40 {
    int tag;
    int pad;
    int v[2];
};

// INFERRED: real callee is RBX::StringConverter<G3D::CoordinateFrame>::convertToValue; one stack arg per the disassembly.
extern "C" bool __cdecl fn_0060a2f0(int* p);

extern "C" Local_004dba40* __fastcall fn_004dba40(Local_004dba40* self, int unusedEdx, int a, int b, int c)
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
        *(int*)self = ((int)&g_00826df8);
        return self;
    }
    *(int*)self = 0;
    return self;
}

// INFERRED: boost::signals slot-like object: shared_ptr<data_t> at +0, sub-object at +8.
struct SlotObj {
    void* px;
    void* pn;
};

extern "C" int __fastcall fn_004db9e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
extern "C" void __fastcall fn_0041ad40(void* self, int unusedEdx);
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004dbaa0(SlotObj* self, int unusedEdx, int* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004db9e0((char*)self + 8, 0, arg[0], arg[1], 0);
    void* d = (void*)fn_006a0920(0x28);
    if (d)
        fn_0041ad40(d, 0);
    fn_0041b0f0(self, 0, d);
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

// INFERRED: this is a boost::signals slot-style constructor. Layout is a
// shared_ptr<slot_base::data_t> at +0/+4, followed by a function-like member at +8.
struct SlotLike {
    void* px;   // +0
    void* pn;   // +4
    int   fn[4]; // +8 ... (INFERRED: boost::function-like member, size unknown)
};

extern "C" int __fastcall fn_004d8760(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
extern "C" void __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotLike* __fastcall fn_004d96b0(SlotLike* self, int unusedEdx, const int* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004d8760(&self->fn[0], 0, arg[0], arg[1], 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem) {
        fn_0041ad40(mem, 0);
        data = mem;
    }
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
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
