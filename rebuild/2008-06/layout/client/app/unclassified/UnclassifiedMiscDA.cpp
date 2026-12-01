#include "G3D/System.h"

extern "C" char g_00826c04[];   // INFERRED: unnamed global at 0x00826c04 in the original

// INFERRED: the original sets only ecx (edx untouched, no stack args), so a one-parameter fastcall
// declaration matches the call site without an "xor edx, edx".
extern "C" void __fastcall fn_004d7e30(void* self);

struct Local_004d8ea0Payload {
    void* vtable;
    unsigned char data[12];
};

struct Local_004d8ea0Node {
    unsigned char data[8];
    Local_004d8ea0Payload value;
    Local_004d8ea0Node* next;
};

struct Local_004d8ea0Table {
    unsigned int field0;
    int size;
    Local_004d8ea0Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8ea0(Local_004d8ea0Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8ea0Node* node = self->buckets[i];
        while (node) {
            Local_004d8ea0Node* next = node->next;
            node->value.vtable = (void*)((int)&g_00826c04);
            fn_004d7e30(&node->value);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->bucketCount = 0;
    self->size = 0;
}


// INFERRED: layout from the disassembly offsets; +0 is untouched by this function.
struct Table4E7810 {
    int field0;
    int field4;
    void** buckets;
    int count;
};

// Callee only reads ecx; a single fastcall arg avoids the dummy edx zeroing.
extern "C" void* __fastcall fn_004e6eb0(void* self);

extern "C" void __fastcall fn_004e7810(Table4E7810* self, int unusedEdx, Table4E7810* other)
{
    self->field4 = other->field4;
    self->count = other->count;
    self->buckets = (void**)G3D::System::alignedMalloc(self->count * 4, 16);
    G3D::System::memset(self->buckets, 0, self->count * 4);
    for (int i = 0; i < self->count; ++i) {
        if (other->buckets[i] != 0) {
            self->buckets[i] = fn_004e6eb0(other->buckets[i]);
        }
    }
}

// INFERRED: copy-constructor-like routine for a hash-table style container:
// +4 = count, +8 = bucket array, +0xc = bucket count; cloning non-null chains.
// INFERRED: fn_004e6f50 clones a node chain, returns new head. The target never
// sets edx before the call, so the helper is declared with only the object pointer.

extern "C" int __fastcall fn_004e6f50(void* self);
extern "C" void* __cdecl fn_00508580(unsigned size, unsigned align);
extern "C" void __cdecl fn_00508a30(void* p, unsigned char v, unsigned n);

struct HashTable {
    int pad0;
    int count;
    void** buckets;
    int numBuckets;
};

extern "C" void __fastcall fn_004e7880(HashTable* self, int unusedEdx, HashTable* other)
{
    self->count = other->count;
    self->numBuckets = other->numBuckets;
    // INFERRED: G3D::System::alignedMalloc(size, alignment) and System::memset
    self->buckets = (void**)fn_00508580(self->numBuckets * 4, 16);
    fn_00508a30(self->buckets, 0, self->numBuckets * 4);
    for (int i = 0; i < self->numBuckets; ++i) {
        if (other->buckets[i]) {
            self->buckets[i] = (void*)fn_004e6f50(other->buckets[i]);
        }
    }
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

// INFERRED: layout from the disassembly. Only the touched offsets are modeled.
struct SpCountedBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long useCount;
    long weakCount;
};

struct ViewNewDerived {
    void* vtbl;
    char pad0[0xdc - 4];
    SpCountedBase* pn;
    char connB[0x14];
    char connA[0x14];
};

extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // boost::signals::scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // RBX::ViewNew::PartChunk::~PartChunk
extern "C" char g_00826f2c[]; // INFERRED: derived-class vtable

extern "C" void __fastcall fn_004e85f0(ViewNewDerived* self, int unusedEdx)
{
    // INFERRED: SEH unwind (states 2..0) comes from member dtors in the original; modeled as plain calls.
    self->vtbl = g_00826f2c;
    fn_005954b0(self->connA, 0);
    fn_005954b0(self->connB, 0);

    SpCountedBase* p = self->pn;
    if (p) {
        if (_InterlockedDecrement(&p->useCount) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weakCount) == 0)
                p->destroy();
        }
    }
    fn_004e8250(self, 0);
}
