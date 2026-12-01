extern "C" char g_00826c14[];   // INFERRED: unnamed global at 0x00826c14 in the original
#include "G3D/System.h"

// INFERRED: the callee takes only ecx (the disassembly sets up no edx and pushes no stack args).
// Declared with a single fastcall argument so the compiler does not zero edx before the call.
extern "C" int __fastcall fn_004d7e30(void* self);

// INFERRED: the node payload is a polymorphic object at offset 8 whose vtable is reset before destruction.
struct Local_004d8f80Node {
    unsigned char data[8];
    void* vtable;
    unsigned char payload[12];
    Local_004d8f80Node* next;
};

// INFERRED: hash table container with buckets at +8 and bucketCount at +0xc.
struct Local_004d8f80Table {
    unsigned int field0;
    int size;
    Local_004d8f80Node** buckets;
    int bucketCount;
};

extern "C" void __fastcall fn_004d8f80(Local_004d8f80Table* self, int unusedEdx)
{
    for (int i = 0; i < self->bucketCount; ++i) {
        Local_004d8f80Node* node = self->buckets[i];
        while (node) {
            Local_004d8f80Node* next = node->next;
            node->vtable = (void*)((int)&g_00826c14);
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

// INFERRED: object layout: [0]=vptr/flag, [8..0x18) = 16-byte payload. Callee takes only a pointer to the first stack args.
struct Fn4e9fa0Obj {
    const void* vptr;
    int pad4;
    int v[4];
};

// INFERRED: unknown global/vtable at the stored address
extern "C" char g_00826f5c[];

extern "C" int fn_0060a2f0(int* out);

extern "C" Fn4e9fa0Obj* __fastcall fn_004e9fa0(Fn4e9fa0Obj* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5)
{
    int buf[4];
    buf[0] = a1; buf[1] = a2; buf[2] = a3; buf[3] = a4;
    self->vptr = 0;
    if ((char)fn_0060a2f0(buf) != 0) {
        self->vptr = 0;
        return self;
    }
    int* p = self->v;
    if (p) {
        p[0] = buf[0];
        p[1] = buf[1];
        p[2] = buf[2];
        p[3] = buf[3];
    }
    self->vptr = g_00826f5c;
    return self;
}

// INFERRED: partial, unverified draft. Layout and iterator types come from the disassembly only. I did not compile or diff it.
#include <windows.h>

extern "C" void fn_00557330(void (*once)(), long* flag);   // boost::call_once
extern "C" void fn_004d9930();
extern "C" void __fastcall fn_00563090(void* mutex, int unusedEdx);   // GuidRegistryMutex::lock
extern "C" void __fastcall fn_005630e0(void* mutex, int unusedEdx);   // GuidRegistryMutex::unlock
extern "C" int __fastcall fn_004e6cf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);

// INFERRED: refcounted holder whose slot is cleared when its count is 1
struct RefBase {
    virtual void destroy(int del) = 0;
    int pad;
    int count;
    struct Node* nodes;
};
struct Node {
    struct Dtor { virtual void v0(); virtual void release(); }* obj;
    Node* next;
};

struct Registry {
    int pad0[2];
    void** buckets;   // +8
    int nbuckets;     // +0xc
    char mutex[1];    // +0x10
};

extern "C" Registry* g_00972738;
extern "C" long g_00972750;

static void releaseSlot(void** slot)
{
    if (!*slot)
        return;
    int* rc = (int*)((char*)*slot + 4);
    if (*rc != 1)
        return;
    if (InterlockedDecrement((volatile LONG*)rc) == 0) {
        Node* n = ((RefBase*)*slot)->nodes;
        while (n) {
            n->obj->release();
            Node* next = n->next;
            operator delete(n);
            n = next;
        }
        if (*slot)
            ((RefBase*)*slot)->destroy(1);
    }
    *slot = 0;
}

extern "C" void fn_004ec630()
{
    fn_00557330(fn_004d9930, &g_00972750);
    Registry* reg = g_00972738;
    fn_00563090(reg->mutex, 0);

    for (int i = 0; i < reg->nbuckets; ++i) {
        char* e = (char*)reg->buckets[i];
        if (!e)
            continue;
        // INFERRED: inner hash table at e+8; each node's slot at +0x10 is released
        void** inner = *(void***)(e + 0x10);
        int n = *(int*)(e + 0x14);
        for (int j = 0; j < n; ++j) {
            char* ie = (char*)inner[j];
            if (ie)
                releaseSlot((void**)(ie + 0x10));
        }
    }
    // INFERRED: remaining +0x1c / +0x34 map walks release slots at +0x1c / +0x24
    fn_005630e0(reg->mutex, 0);
}

// INFERRED: WedgeMesh factory with a (size, NormalId) keyed cache behind a mutex.
// All types are guesses; no authentic headers were provided.

struct Vec3 { float x, y, z; };

extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);
extern "C" void fn_00557330(void (*fn)(), long* flag);
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f78d0(void* self, int unusedEdx, const Vec3* size, int normalId);
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
extern "C" void fn_004d9930();

extern long g_wedgeOnce;      // INFERRED: 0x972750 call_once flag
extern char* g_wedgeRegistry; // INFERRED: 0x972738 singleton

struct WedgeKey { float x, y, z; int id; };

extern "C" void* fn_004ee250(const Vec3* size, int normalId)
{
    fn_00557330(fn_004d9930, &g_wedgeOnce);
    char* reg = g_wedgeRegistry;
    void* mutex = reg + 0x10;
    char* map = reg + 0x1c;
    fn_00563090(mutex, 0);

    WedgeKey key;
    key.x = size->x;
    key.y = size->y;
    key.z = size->z;
    key.id = normalId;

    char* found;
    fn_004e8690(map, 0, (int)&found, (int)&key);
    char* end = *(char**)(map + 0x18);

    void* result;
    if (found == end) {
        void* mem = (void*)fn_006a0920(0, 0, 0x8c);
        result = mem ? fn_004f78d0(mem, 0, size, normalId) : 0;
        int slot = fn_004ea140(map, 0, (int)&key);
        fn_00598fa0((void*)slot, 0, result);
    } else {
        result = *(void**)(found + 0x1c);
    }
    fn_005630e0(mutex, 0);
    return result;
}
