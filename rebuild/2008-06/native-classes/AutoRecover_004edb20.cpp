// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: best-effort draft. Types and the registry layout are guessed from the disassembly. It has not been compiled or diffed.
#include "util/GuidRegistry.h"
#include <G3D/System.h>
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)

extern "C" {
int __fastcall fn_004e9070(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004d7dc0(void* self, int unusedEdx);
int __fastcall fn_004e5c70(void* self, int unusedEdx, int a1);
int __fastcall fn_004e7450(void* self, int unusedEdx, int a1, int a2);
int __fastcall fn_004e5c10(void* self, int unusedEdx, int a1);
int __fastcall fn_004f4cb0(void* self, int unusedEdx, int a1, int a2);
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
int fn_004ec220(void);
void fn_004d9750(void);
int __cdecl fn_00515780(int lo, int hi);
void __fastcall fn_00598fa0(void* slot, int unusedEdx, void* p);
}

struct RegNode {
    unsigned key0;
    unsigned key1;
    char pad[0x10];
    RegNode* next;
};

struct Registry {
    char pad0[8];
    RegNode** buckets;
    unsigned bucketCount;
    char mutex[0x4c];
    int counter;
};

extern long g_registryOnce;
extern Registry* g_registry;

extern "C" void* fn_004edb20(int a0, unsigned key)
{
    Registry* r = g_registry;
    boost::call_once(fn_004d9750, g_registryOnce);
    ((RBX::GuidRegistryMutex*)(r->mutex))->lock();

    void* result = 0;
    RegNode* n = r->buckets[key % r->bucketCount];
    while (n) {
        if (n->key0 == key && n->key1 == key)
            break;
        n = n->next;
    }
    if (!n) {
        void* mem = G3D::System::alignedMalloc(0x28, 0x10);
        G3D::System::memset(mem, 0, 0x28);
        fn_004e9070(r, 0, 0, 0);
        fn_004d7dc0(0, 0);
    }

    n = r->buckets[key % r->bucketCount];
    while (n) {
        if (n->key0 == key && n->key1 == key)
            break;
        n = n->next;
    }
    void* sub = (char*)n + 8;
    if (!fn_004e5c70(sub, 0, a0)) {
        fn_004e7450(sub, 0, a0, 0);
    }
    int arr = fn_004e5c10(sub, 0, a0);
    int idx = fn_00515780(0, 3);
    void** slot = (void**)(arr + idx * 4);
    if (!*slot) {
        int mem = (int)::operator new(0x8c); // 006a0920
        int obj = mem ? fn_004f4cb0((void*)mem, 0, a0, key) : 0;
        fn_00598fa0(slot, 0, (void*)obj);
        result = (void*)obj;
        r->counter++;
        if (r->counter % 100 == 0)
            fn_004ec220();
    } else {
        result = *slot;
    }
    ((RBX::GuidRegistryMutex*)(r->mutex))->unlock();
    return result;
}
