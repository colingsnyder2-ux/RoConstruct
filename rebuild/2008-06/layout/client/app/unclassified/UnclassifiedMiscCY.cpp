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
