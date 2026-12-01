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

// INFERRED: this is the median-of-9 step of std::sort (_Median) over 4-byte
// elements. fn_00678720 is the three-element median (_Med3).
// The disassembly pushes exactly 3 stack args per call and the caller pops
// them, so I declare fn_00678720 as plain cdecl with 3 args instead of the
// suggested __fastcall form. ecx is only incidentally live at those calls.
extern "C" void fn_00678720(int* a, int* b, int* c);

extern "C" void fn_00678880(int* first, int* mid, int* last)
{
    int n = (int)(last - first);
    if (n > 40)
    {
        int step = (n + 1) / 8;
        fn_00678720(first, first + step, first + step * 2);
        fn_00678720(mid - step, mid, mid + step);
        fn_00678720(last - step * 2, last - step, last);
        fn_00678720(first + step, mid, last - step);
    }
    else
    {
        fn_00678720(first, mid, last);
    }
}

// INFERRED: the disassembly pushes only 4 stack args (add esp,0x10) and the caller pops them,
// so the callee is declared as a plain cdecl helper rather than the 7-arg __fastcall form.
extern "C" void __cdecl fn_00678780(float* first, int parent, int count, float value);

// INFERRED: this is a make_heap over a float range: sift down from count/2 - 1 to 0.
extern "C" void fn_00678910(float* first, float* last)
{
    int count = (int)(last - first);
    int parent = count / 2;
    while (parent > 0)
    {
        --parent;
        fn_00678780(first, parent, count, first[parent]);
    }
}

#include <algorithm>

// INFERRED: the original was built with fast floating point (fcom + test ah,5 / jp, value kept in a register).
#pragma float_control(precise, off)

// INFERRED: this is std::_Insertion_sort<float*>(first, last) from VS2008 <algorithm>,
// written out as a plain cdecl function. The memmove_s call is the inlined copy_backward.
extern "C" void fn_00678950(float* first, float* last)
{
    if (first != last) {
        for (float* next = first; ++next != last; ) {
            float* next1 = next;
            float val = *next;
            if (val < *first) {
                std::copy_backward(first, next, ++next1);
                *first = val;
            } else {
                for (float* first1 = next1; val < *--first1; next1 = first1)
                    *next1 = *first1;
                *next1 = val;
            }
        }
    }
}

// INFERRED: unknown class; a simple getter returning a byte member at offset 0xad.
struct Fn_0047edf0_Class {
    char pad[0xad];
    unsigned char value;
};

extern "C" unsigned char __fastcall fn_0047edf0(Fn_0047edf0_Class* self, int unusedEdx)
{
    return self->value;
}

// 005a3f30: explicit instantiation of the class the body at 005a3f30 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<double>;
