// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/g3d-6.09/source/include
// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set. Node layout and
// helper roles are guessed from the disassembly; I did not compile or diff this.

#include <G3D/System.h>
struct HashTable47880 { int pad0; int count; void** buckets; int numBuckets; };
extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other);
// 004e6f50: G3D Table Node::clone() chain copy (G3D/Table.h:164 Node::clone; Node layout from
// AutoRecover_004e93b0 Node {hashCode, key, ArrayInt value[16], next}, alloc 0x1c via System::malloc).
struct CloneNode4e6f50 {
    unsigned int hashCode;
    unsigned int key;
    char value[16];
    CloneNode4e6f50* next;
    CloneNode4e6f50* clone() {
        CloneNode4e6f50* nn = (CloneNode4e6f50*)G3D::System::malloc(0x1c); // 00508530
        if (nn) {
            nn->hashCode = hashCode;
            nn->key = key;
            fn_004e7880((HashTable47880*)&nn->value, 0, (HashTable47880*)&value);
            nn->next = next ? next->clone() : 0;
        }
        return nn;
    }
};
extern "C" int __fastcall fn_004e6f50(void* self)
{
    return (int)((CloneNode4e6f50*)self)->clone();
}
extern "C" void __fastcall fn_004e7880(HashTable47880* self, int unusedEdx, HashTable47880* other)
{
    self->count = other->count;
    self->numBuckets = other->numBuckets;
    self->buckets = (void**)G3D::System::alignedMalloc(self->numBuckets * 4, 16); // 00508580
    G3D::System::memset(self->buckets, 0, self->numBuckets * 4); // 00508a30
    for (int i = 0; i < self->numBuckets; ++i) {
        if (other->buckets[i]) {
            self->buckets[i] = (void*)fn_004e6f50(other->buckets[i]);
        }
    }
}
// 006a165b: compiler helper __ehvec_dtor(ptr, size, count, dtor) - expanded to an explicit loop.
namespace G3D {
class VertexAndPixelShader;
template <class T> class ReferenceCountedPointer {
public:
    ~ReferenceCountedPointer();
};
}
// 00502a70: G3D::ReferenceCountedPointer<VertexAndPixelShader>::zeroPointer (registry mangled
// name; defined via qualified destructor call, cf. fn_00540370 recovery in Pair.cpp).
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx)
{
    reinterpret_cast<G3D::ReferenceCountedPointer<G3D::VertexAndPixelShader>*>(self)->~ReferenceCountedPointer();
}
// 00507d00: G3D::System::free; 00507d20: G3D::System::alignedFree (registry mangled names).
struct TableNode4d7e30 { int pad[4]; int value; TableNode4d7e30* next; };
struct Table4d7e30 { int unused0; int _size; TableNode4d7e30** bucket; int numBuckets; };
// INFERRED: hash-table clear-and-deallocate (body AutoRecover_004d7e30.cpp).
extern "C" int __fastcall fn_004d7e30(Table4d7e30* self)
{
    for (int i = 0; i < self->numBuckets; ++i) {
        TableNode4d7e30* node = self->bucket[i];
        while (node) {
            TableNode4d7e30* next = node->next;
            for (int k = 0; k < 1; ++k)
                reinterpret_cast<void(__thiscall*)(void*)>(&fn_00502a70)((char*)&node->value + k * 4); // 006a165b __ehvec_dtor
            G3D::System::free(node); // 00507d00
            node = next;
        }
    }
    G3D::System::alignedFree(self->bucket); // 00507d20
    self->bucket = 0;
    self->numBuckets = 0;
    self->_size = 0;
    return 0;
}
struct Table1648940 { void* vptr; int count; void* buffer; int capacity; };
struct Obj_004e8940 { int field0; int field4; Table1648940 table; int field18; };
extern "C" void* g_00826c0c[];
// INFERRED: container ctor (body AutoRecover_004e8940.cpp), adapted to the sketch signature.
extern "C" int __fastcall fn_004e8940(void* selfPtr, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    Obj_004e8940* self = (Obj_004e8940*)selfPtr;
    Table1648940 src;
    src.vptr = (void*)a2; src.count = a3; src.buffer = (void*)a4; src.capacity = a5;
    self->field4 = 0;
    self->table.vptr = (void*)g_00826c0c;
    self->table.capacity = 10;
    self->table.count = 0;
    self->table.buffer = G3D::System::alignedMalloc(0x28, 0x10); // 00508580
    G3D::System::memset(self->table.buffer, 0, (unsigned)self->table.capacity * 4); // 00508a30
    self->field4 = a1;
    if (&self->table != &src) {
        fn_004d7e30((Table4d7e30*)&self->table);
        fn_004e7880((HashTable47880*)&self->table, 0, (HashTable47880*)&src);
    }
    self->field0 = a6;
    self->field18 = a7;
    src.vptr = (void*)g_00826c0c;
    fn_004d7e30((Table4d7e30*)&src);
    return (int)self;
}
// (fn_004d7e30 defined above)
// 004e5e10: G3D::Table<MeshDirectedEdgeKey, Array<int> >::resize (registry pdb mangling;
// private member in Table.h, so the body is defined locally from Table.h:190 resize logic).
struct ResizeNode4e5e10 {
    unsigned int hashCode;
    unsigned int key;
    char value[16];
    ResizeNode4e5e10* next;
};
struct ResizeTable4e5e10 {
    void* vtbl;
    int count;
    ResizeNode4e5e10** bucket;
    unsigned int numBuckets;
};
extern "C" void __fastcall fn_004e5e10(ResizeTable4e5e10* self, int unusedEdx, int newNumBuckets)
{
    ResizeNode4e5e10** oldBucket = self->bucket;
    self->bucket = (ResizeNode4e5e10**)G3D::System::alignedMalloc(sizeof(ResizeNode4e5e10*) * newNumBuckets, 16);
    G3D::System::memset(self->bucket, 0, sizeof(ResizeNode4e5e10*) * newNumBuckets);
    for (int b = 0; b < (int)self->numBuckets; b++) {
        ResizeNode4e5e10* node = oldBucket[b];
        while (node != 0) {
            ResizeNode4e5e10* nextNode = node->next;
            int i = node->hashCode % newNumBuckets;
            node->next = self->bucket[i];
            self->bucket[i] = node;
            node = nextNode;
        }
    }
    G3D::System::alignedFree(oldBucket);
    self->numBuckets = newNumBuckets;
}

// INFERRED: vtable of the 16-byte Array<int> temporary
extern "C" void* g_00826c0c[];

struct ArrayInt { // INFERRED: 16-byte G3D Array<int> with vtable
    void* vtbl; int a, b, c;
};

struct Node {
    unsigned int hashCode; // INFERRED
    unsigned int key;
    ArrayInt value;
    Node* next;
};

struct EdgeTable {
    void* vtbl;
    int count;
    Node** bucket;
    unsigned int numBuckets;
};

extern "C" void __fastcall fn_004e93b0(EdgeTable* self, int unusedEdx, const unsigned int* key, const ArrayInt* value)
{
    unsigned int hash = *key;
    unsigned int b = hash % self->numBuckets;
    Node* n = self->bucket[b];

    if (n == 0) {
        void* mem = G3D::System::malloc(0x1c);
        Node* nn = 0;
        if (mem) {
            ArrayInt tmp;
            tmp.vtbl = g_00826c0c;
            fn_004e7880((HashTable47880*)&tmp, 0, (HashTable47880*)(int)value);
            nn = (Node*)fn_004e8940(mem, 0, tmp.a, 0, 0, 0, 0, 0, 0);
        }
        self->bucket[b] = nn;
        ++self->count;
        return;
    }

    bool found = false;
    int depth = 1;
    Node* p = n;
    do {
        found = (p->hashCode == hash);
        if (hash == p->hashCode && p->key == hash) {
            if (&p->value != value) {
                fn_004d7e30((Table4d7e30*)&p->value);
                fn_004e7880((HashTable47880*)&p->value, 0, (HashTable47880*)(int)value);
            }
            return;
        }
        p = p->next;
        ++depth;
    } while (p);

    if (!found && depth > 5 && self->numBuckets < (unsigned)(self->count * 20)) {
        fn_004e5e10((ResizeTable4e5e10*)self, 0, self->numBuckets * 2 + 1);
    }
    b = hash % self->numBuckets;
    void* mem = G3D::System::malloc(0x1c);
    Node* nn = 0;
    if (mem) {
        ArrayInt tmp;
        tmp.vtbl = g_00826c0c;
        fn_004e7880((HashTable47880*)&tmp, 0, (HashTable47880*)(int)value);
        nn = (Node*)fn_004e8940(mem, 0, tmp.a, hash, (int)self->bucket[b], 0, 0, 0, 0);
    }
    self->bucket[b] = nn;
    ++self->count;
}
