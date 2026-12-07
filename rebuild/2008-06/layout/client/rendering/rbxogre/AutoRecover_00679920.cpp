extern "C" int __fastcall fn_00679120(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: std::vector<float>-like with a dword at 0 (proxy/allocator) and begin/last/end at +0xc/+0x10/+0x14
struct FloatVec {
    int proxy;
    int pad[2];
    float* first;
    float* last;
    float* end;
};

extern "C" void __fastcall fn_00679920(FloatVec* self, int unusedEdx, const float* val)
{
    int cap = self->first ? (int)(self->end - self->first) : 0;
    if ((int)(self->last - self->first) < cap) {
        *self->last++ = *val;
        return;
    }
    int out[2];
    fn_00679120(self, 0, (int)out, self->proxy, (int)self->last, (int)val);
}

#include <windows.h>
#include <objbase.h>

// INFERRED: globals at 0x97db4c (result) / 0x97db50 (initialized flag); GUIDs at 0x81e448 / 0x81e458.
extern void* g_cachedResult;
extern bool g_cachedInit;
extern const CLSID g_clsid;
extern const IID g_iid;

// INFERRED: COM interface, only vtable slots 0x48, 0x5c and Release(2) are used.
struct IUnknownLike {
    void** vtbl;
};

extern "C" void* fn_00678510()
{
    if (!g_cachedInit) {
        IUnknownLike* obj = 0;
        void* out = 0;
        CoInitialize(0);
        if (CoCreateInstance(g_clsid, 0, CLSCTX_INPROC_SERVER, g_iid, (void**)&obj) >= 0) {
            ((HRESULT (__stdcall*)(IUnknownLike*, int))obj->vtbl[0x48 / 4])(obj, 0);
            DWORD flags = 0x10004000;
            if (((HRESULT (__stdcall*)(IUnknownLike*, DWORD*, void**, void**))obj->vtbl[0x5c / 4])(obj, &flags, &g_cachedResult, &out) < 0) {
                g_cachedResult = 0;
                out = 0;
            }
            ((ULONG (__stdcall*)(IUnknownLike*))obj->vtbl[8 / 4])(obj);
        }
        CoUninitialize();
        g_cachedInit = true;
    }
    return g_cachedResult;
}

// INFERRED: std::__adjust_heap shape (sift down to leaf, then push-heap via fn_00678660)
extern "C" void fn_00678660(float* first, int hole, int top, float value);

extern "C" void fn_00678780(float* first, int hole, int len, float value)
{
    int top = hole;
    int child = 2 * hole + 2;
    while (child < len) {
        if (first[child - 1] > first[child])
            --child;
        first[hole] = first[child];
        hole = child;
        child = 2 * child + 2;
    }
    if (child == len) {
        first[hole] = first[len - 1];
        hole = len - 1;
    }
    fn_00678660(first, hole, top, value);
}

#include <string>

// INFERRED: red-black tree node layout of a std::map<std::string, T> (MSVC 2008 release).
struct MapNode {
    MapNode*    left;      // +0x00
    MapNode*    parent;    // +0x04
    MapNode*    right;     // +0x08
    std::string key;       // +0x0c
    char        pad[0x7d - 0x0c - sizeof(std::string)];
    char        isnil;     // +0x7d
};

// INFERRED: owner class holds the map's head node pointer at +0x18
struct MapOwner {
    char     pad[0x18];
    MapNode* head;
};

// lower_bound on a string-keyed map; returns head node if not found
extern "C" MapNode* __fastcall fn_00678830(MapOwner* self, int unusedEdx, const std::string& key)
{
    MapNode* result = self->head;
    MapNode* node = result->parent;
    while (!node->isnil) {
        if (node->key < key) {
            node = node->right;
        } else {
            result = node;
            node = node->left;
        }
    }
    return result;
}

// INFERRED: this is an MSVC 2008 std::_Sort introsort loop on 4-byte elements.
// The disassembly pushes 3 args and pops them with add esp,0xc, so it is plain cdecl.

struct SortPair {
    int* first;
    int* second;
};

// _Unguarded_partition(pair* out, first, last)
extern "C" int fn_006789e0(SortPair* out, int* first, int* last);
// _Insertion_sort-like helper (first, last, 0)
extern "C" int fn_00678950(int* first, int* last, int zero);
// make_heap-like helper (first, last, 0, 0)
extern "C" int fn_00678910(int* first, int* last, int a3, int a4);
// sort_heap-like helper (first, last)
extern "C" int fn_00678d70(int* first, int* last);

extern "C" void fn_006791e0(int* first, int* last, int ideal)
{
    while ((last - first) > 32)
    {
        if (ideal <= 0)
        {
            if ((last - first) > 1)
                fn_00678910(first, last, 0, 0);
            fn_00678d70(first, last);
            return;
        }

        SortPair mid;
        fn_006789e0(&mid, first, last);

        ideal /= 2;
        ideal += ideal / 2;

        if ((mid.first - first) < (last - mid.second))
        {
            fn_006791e0(first, mid.first, ideal);
            first = mid.second;
        }
        else
        {
            fn_006791e0(mid.second, last, ideal);
            last = mid.first;
        }
    }

    if ((last - first) > 1)
        fn_00678950(first, last, 0);
}

extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006790b0(void* self, int unusedEdx, int a1, int a2);

struct Node {
    Node* owner;
};

struct Obj {
    Node* node;
};

// INFERRED: __thiscall ctor, one stack arg forwarded to fn_006790b0 with a 0.0f float; node alloc size 4 with back pointer
extern "C" Obj* __fastcall fn_006798b0(Obj* self, int unusedEdx, int arg1)
{
    Node* n = (Node*)fn_006a0920(4, 0, 0, 0, 0);
    if (n)
        n->owner = (Node*)self;
    self->node = n;
    float zero = 0.0f;
    fn_006790b0(self, 0, arg1, (int)&zero);
    return self;
}

// Draft file for RBX::World member functions
// Will be moved to rebuild/2008-06/native-classes/RBXWorldRecovery_005e9170.cpp after proving

#include "engine-world/v8world/World.h"

namespace RBX {

// TODO: Add function definitions here

} // namespace RBX
