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

// INFERRED: local layouts from disassembly; no native header found.
struct Vec3 { float x, y, z; };

struct Vec3Node {
    unsigned int hash;   // +0
    Vec3 key;            // +4
    unsigned int pad;    // +0x10 INFERRED: unused by this function
    Vec3Node* next;      // +0x14
};

struct Vec3Table {
    unsigned int pad0;       // +0
    unsigned int pad1;       // +4
    Vec3Node** buckets;      // +8
    unsigned int bucketCount; // +0xc
};

extern "C" unsigned int __fastcall fn_005183a0(const Vec3* self); // G3D::Vector3::hashCode

extern "C" bool __fastcall fn_004e5cd0(Vec3Table* self, int unusedEdx, const Vec3* v)
{
    unsigned int h = fn_005183a0(v);
    Vec3Node* n = self->buckets[h % self->bucketCount];
    for (; n; n = n->next) {
        if (n->hash == h && v->x == n->key.x && v->y == n->key.y && v->z == n->key.z)
            return true;
    }
    return false;
}

extern "C" char g_00826bfc[];   // INFERRED: unnamed global at 0x00826bfc in the original
#include "G3D/System.h"

// INFERRED: the disassembly pushes no stack args and does not set edx before this call, so only ecx is passed.
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: file-local layout types; offsets taken from the disassembly
struct Local_004d8e30_Node {
    unsigned char data[8];
    void* vtable;            // +8
    unsigned char payload[12];
    Local_004d8e30_Node* next; // +0x18
};

struct Local_004d8e30 {
    unsigned int field0;
    int size;                // +4
    Local_004d8e30_Node** buckets; // +8
    int bucketCount;         // +0xc
};

extern "C" void __fastcall fn_004d8e30(Local_004d8e30* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8e30_Node* node = self->buckets[i];
        while (node) {
            Local_004d8e30_Node* next = node->next;
            node->vtable = (void*)((int)&g_00826bfc);
            fn_004d7e30(&node->vtable);
            G3D::System::free(node);
            node = next;
        }
    }
    G3D::System::alignedFree(self->buckets);
    self->buckets = 0;
    self->bucketCount = 0;
    self->size = 0;
}

#include <windows.h>

// INFERRED: layouts reconstructed from the disassembly; real class names are unknown.
struct Item {
    virtual ~Item();
    virtual void onRelease();   // vtable slot 1, called with no args
};

struct Node {
    Item* item;   // +0
    Node* next;   // +4
};

struct Counted {
    virtual ~Counted();         // slot 0, called with flag 1 (scalar deleting dtor)
    volatile LONG refs;         // +4
    Node* head;                 // +8
};

struct Handle {
    Counted* p;
};

// INFERRED: this is an intrusive shared-pointer assignment operator
extern "C" Handle* __fastcall fn_004e60f0(Handle* self, int unusedEdx, Handle* other)
{
    Counted* nb = other->p;
    if (nb == self->p)
        return self;

    if (self->p) {
        if (InterlockedDecrement(&self->p->refs) == 0) {
            Node* n = self->p->head;
            while (n) {
                n->item->onRelease();
                Node* cur = n;
                n = n->next;
                delete cur;
            }
            if (self->p)
                delete self->p;
        }
        self->p = 0;
    }
    if (nb) {
        self->p = nb;
        InterlockedIncrement(&nb->refs);
    }
    return self;
}

extern "C" char g_00826c0c[];   // INFERRED: unnamed global at 0x00826c0c in the original

// INFERRED: the original sets ecx only and pushes nothing, so the callee is declared
// with the object pointer alone. A dummy edx argument would add an extra "xor edx, edx".
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: file-local types; layout from disassembly offsets
struct Local_004d8f10Payload {
    void* vtable;
    unsigned char data[12];
};

struct Local_004d8f10Node {
    unsigned char data[8];
    Local_004d8f10Payload value;
    Local_004d8f10Node* next;
};

struct Local_004d8f10Table {
    unsigned int field0;
    int size;
    Local_004d8f10Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8f10(Local_004d8f10Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8f10Node* node = self->buckets[i];
        while (node) {
            Local_004d8f10Node* next = node->next;
            // INFERRED: vtable pointer constant ((int)&g_00826c0c) from the original
            node->value.vtable = (void*)((int)&g_00826c0c);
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
